#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include "cpu.h"
#include "record_states.h"
#include "memory.h"

static void show_state(const RV_sys *cpu, WORD memory_start)
{
    if (memory_start > MEMORY_SIZE - MEMORY_VIEW_SIZE)
    {
        memory_start = MEMORY_SIZE - MEMORY_VIEW_SIZE;
    }
    
    printf("\033[H\033[JPC: 0x%08x (%u)\n\n", cpu->PC, cpu->PC);

    for (size_t index = 0; index < REGISTERS_NUM; index++)
    {
        printf("x%-2zu = 0x%08x%s", index, cpu->reg_x[index], index % 4 == 3 ? "\n" : "    ");
    }
        
    printf("\nMemory (0x%08x - 0x%08x):", memory_start, memory_start + MEMORY_VIEW_SIZE - 1);

    for (size_t index = 0; index < MEMORY_VIEW_SIZE; index++) {
        if (index % 16 == 0) printf("\n0x%08x: ", memory_start + (WORD)index);
        printf("%02x ", cpu->memory[memory_start + index]);
    }
    printf("\n\nUp/Down: memory  Left/Right: previous/next  q: quit\n");
    
    fflush(stdout);
}

int main(void)
{
    RV_sys cpu;
    struct termios original, raw;
    unsigned char key;
    WORD memory_start = 0;
    sys_init(&cpu);
    
    //Initialize Registers and memory according to test
    cpu.reg_x[5] = 10;
    cpu.reg_x[6] = 3;
    cpu.reg_x[7] = -16;
    cpu.reg_x[20] = 256;
    WORD temp = 0xFE80017F;
    write_word(0, 0x100, cpu.memory, temp);
    
    load_program(cpu.memory);
    write_state(&cpu, "state.txt", memory_start);
    if (!isatty(STDIN_FILENO)) { show_state(&cpu, memory_start); return 0; }
    if (tcgetattr(STDIN_FILENO, &original) != 0) return 1;
    raw = original;
    raw.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    show_state(&cpu, memory_start);
    while (read(STDIN_FILENO, &key, 1) == 1 && key != 'q') {
        if (key == '\033') {
            unsigned char sequence[2];
            if (read(STDIN_FILENO, sequence, 2) != 2 || sequence[0] != '[') continue;
            if (sequence[1] == 'C') cpu_step(&cpu);
            else if (sequence[1] == 'D') cpu_prev(&cpu);
            else if (sequence[1] == 'A' && memory_start >= 16) memory_start -= 16;
            else if (sequence[1] == 'B' && memory_start <= MEMORY_SIZE - MEMORY_VIEW_SIZE - 16) memory_start += 16;
            show_state(&cpu, memory_start);
            write_state(&cpu, "state.txt", memory_start);
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
    discard_states(cpu.history);
    return 0;
}