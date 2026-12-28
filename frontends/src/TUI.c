// 99% vibe-coded module
#include <inttypes.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ncurses.h>

#include "TUI.h"
#include "exec_history.h"

#define MEMORY_ROW_BYTES 16u
#define MEMORY_ROW_COUNT (MEMORY_SIZE / MEMORY_ROW_BYTES)
#define MEMORY_WINDOW_ROWS 8u
#define CONSOLE_WINDOW_ROWS 12

// Color Pair Identifiers
#define PAIR_LABEL     1
#define PAIR_VALUE     2
#define PAIR_HIGHLIGHT 3
#define PAIR_BLUE      4
#define COLOR_ORANGE   208

typedef enum {
    DISPLAY_KEY_NONE,
    DISPLAY_KEY_STEP_FORWARD,
    DISPLAY_KEY_STEP_BACK,
    DISPLAY_KEY_MEMORY_UP,
    DISPLAY_KEY_MEMORY_DOWN,
    DISPLAY_KEY_MEMORY_STACK,
    DISPLAY_KEY_MEMORY_TEXT,
    DISPLAY_KEY_QUIT
} DisplayKey;

static const char *const abi_names[REGISTERS_NUM] = {
    "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
    "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5",
    "a6", "a7", "s2", "s3", "s4", "s5", "s6", "s7",
    "s8", "s9", "s10", "s11", "t3", "t4", "t5", "t6"
};

// Lifecycle: Terminal Initialization & Restoration -------------------------------------------
static WINDOW *console_window;
static int terminal_active;

static void terminal_restore(void)
{
    if (!terminal_active) return;

    if (console_window != NULL)
    {
        delwin(console_window);
        console_window = NULL;
    }

    endwin();
    terminal_active = 0;
}

static void terminal_signal_handler(int signal_number)
{
    terminal_restore();
    _exit(128 + signal_number);
}

static int terminal_init(void)
{
    if (initscr() == NULL) return 1;

    terminal_active = 1;
    cbreak();              // Disable line buffering
    noecho();              // Don't echo pressed keys to the screen
    keypad(stdscr, TRUE);  // Enable special keys (arrows, function keys)
    curs_set(0);           // Hide the cursor

    if (has_colors())
    {
        start_color();
        use_default_colors();
        if (can_change_color() && COLORS > COLOR_ORANGE)
        {
            init_color(COLOR_ORANGE, 1000, 500, 0);
            init_pair(PAIR_LABEL, COLOR_ORANGE, -1);
        }
        else
        {
            init_pair(PAIR_LABEL, COLOR_YELLOW, -1);
        }
        init_pair(PAIR_VALUE, COLOR_WHITE, -1);
        init_pair(PAIR_HIGHLIGHT, COLOR_GREEN, -1);
        init_pair(PAIR_BLUE, COLOR_BLUE, -1);
    }
    
    atexit(terminal_restore);
    signal(SIGINT, terminal_signal_handler);
    signal(SIGTERM, terminal_signal_handler);
    return 0;
}

// Lifecycle: Input Processing --------------------------------------------------------------
static int read_display_key(DisplayKey *key)
{
    int ch = getch(); // Blocks until a key is pressed

    *key = DISPLAY_KEY_NONE;

    switch (ch)
    {
        case 'q':
        case 'Q':
        case 27: // ESC key
            *key = DISPLAY_KEY_QUIT;
            break;
        case 's':
        case 'S':
            *key = DISPLAY_KEY_MEMORY_STACK;
            break;
        case 't':
        case 'T':
            *key = DISPLAY_KEY_MEMORY_TEXT;
            break;
        case KEY_RIGHT:
            *key = DISPLAY_KEY_STEP_FORWARD;
            break;
        case KEY_LEFT:
            *key = DISPLAY_KEY_STEP_BACK;
            break;
        case KEY_UP:
            *key = DISPLAY_KEY_MEMORY_UP;
            break;
        case KEY_DOWN:
            *key = DISPLAY_KEY_MEMORY_DOWN;
            break;
    }

    return 0;
}

// Lifecycle: Rendering ---------------------------------------------------------------------
static void print_program_counter(const RV_sys *cpu, int highlighted)
{
    int color_pair = highlighted ? PAIR_HIGHLIGHT : PAIR_VALUE;

    attron(COLOR_PAIR(PAIR_LABEL));
    printw("Program Counter (PC)");
    attroff(COLOR_PAIR(PAIR_LABEL));
    
    printw(": ");
    
    attron(COLOR_PAIR(color_pair));
    printw("0x%08" PRIx32 " (%" PRId32 ")", cpu->PC, (uint32_t)cpu->PC);
    attroff(COLOR_PAIR(color_pair));
    
    clrtoeol(); // Clear to end of line to prevent ghost characters
    printw("\n");
    printw("\n");
}

static void print_register_entry(const RV_sys *cpu, uint8_t register_index, int highlighted)
{
    int color_pair = highlighted ? PAIR_HIGHLIGHT : PAIR_VALUE;
    uint32_t value = cpu->reg_x[register_index];

    printw("x%-2u ", register_index);
    
    attron(COLOR_PAIR(PAIR_BLUE));
    printw("%-4s", abi_names[register_index]);
    attroff(COLOR_PAIR(PAIR_BLUE));
    
    printw(": ");
    
    attron(COLOR_PAIR(color_pair));
    printw("0x%08" PRIx32 " |%5" PRId32 "|", value, (int32_t)value);
    attroff(COLOR_PAIR(color_pair));
}

static void print_registers(const RV_sys *cpu,
                            const uint8_t highlighted_registers[REGISTERS_NUM])
{
    attron(COLOR_PAIR(PAIR_LABEL));
    printw("Registers");
    attroff(COLOR_PAIR(PAIR_LABEL));
    printw("\n");

    for (uint8_t left_index = 0; left_index < REGISTERS_NUM / 2; ++left_index)
    {
        uint8_t right_index = left_index + REGISTERS_NUM / 2;
        
        print_register_entry(cpu, left_index, highlighted_registers[left_index]);
        printw("                    ");
        print_register_entry(cpu, right_index, highlighted_registers[right_index]);
        
        clrtoeol();
        printw("\n");
    }

    printw("\n");
}

static void print_memory(const RV_sys *cpu, unsigned int top_row,
                         const uint8_t highlighted_memory[MEMORY_SIZE],
                         unsigned int row_count)
{
    attron(COLOR_PAIR(PAIR_LABEL));
    printw("Memory");
    attroff(COLOR_PAIR(PAIR_LABEL));
    clrtoeol();
    printw("\n");

    for (unsigned int row = 0; row < row_count; ++row)
    {
        unsigned int memory_row = top_row - row;
        unsigned int address = memory_row * MEMORY_ROW_BYTES;

        attron(COLOR_PAIR(PAIR_BLUE));
        printw("0x%04x  ", address);
        attroff(COLOR_PAIR(PAIR_BLUE));

        for (unsigned int group = 0; group < MEMORY_ROW_BYTES; group += 4u)
        {
            for (unsigned int byte = 0; byte < 4u; ++byte)
            {
                unsigned int byte_address = address + group + byte;
                int highlighted = highlighted_memory[byte_address] != 0;

                attron(COLOR_PAIR(highlighted ? PAIR_HIGHLIGHT : PAIR_VALUE));
                printw("%02x", cpu->memory[byte_address]);
                attroff(COLOR_PAIR(highlighted ? PAIR_HIGHLIGHT : PAIR_VALUE));
                if (byte < 3u) printw(" ");
            }
            if (group + 4u < MEMORY_ROW_BYTES) printw("   ");
        }
        clrtoeol();
        printw("\n");
    }

}

static unsigned int memory_top_row_for_address(uint32_t address)
{
    unsigned int address_row = address / MEMORY_ROW_BYTES;
    unsigned int top_row = address_row + MEMORY_WINDOW_ROWS / 2u;

    if (top_row < MEMORY_WINDOW_ROWS - 1u) top_row = MEMORY_WINDOW_ROWS - 1u;
    if (top_row >= MEMORY_ROW_COUNT) top_row = MEMORY_ROW_COUNT - 1u;
    return top_row;
}

static void print_control_legend(void)
{
    attron(COLOR_PAIR(PAIR_LABEL));
    printw("Controls");
    attroff(COLOR_PAIR(PAIR_LABEL));
    printw(": left/right step, up/down scroll, s stack, t text, q quit");
    clrtoeol();
    printw("\n");
}

static void print_status(const char *status)
{
    attron(COLOR_PAIR(PAIR_LABEL));
    printw("Status");
    attroff(COLOR_PAIR(PAIR_LABEL));
    printw(": ");
    attron(COLOR_PAIR(PAIR_VALUE));
    printw("%s", status);
    attroff(COLOR_PAIR(PAIR_VALUE));
    clrtoeol();
    printw("\n");
}

static void clear_change_highlights(uint8_t highlighted_registers[REGISTERS_NUM],
                                    uint8_t highlighted_memory[MEMORY_SIZE],
                                    int *highlighted_pc)
{
    memset(highlighted_registers, 0, REGISTERS_NUM);
    memset(highlighted_memory, 0, MEMORY_SIZE);
    *highlighted_pc = 0;
}

static uint32_t highlight_forward_changes(const RV_sys *cpu,
                                          uint32_t pc_before,
                                          const state_data *delta,
                                          uint8_t highlighted_registers[REGISTERS_NUM],
                                          uint8_t highlighted_memory[MEMORY_SIZE],
                                          int *highlighted_pc)
{
    uint32_t first_changed_address = MEMORY_SIZE;
    uint8_t old_memory[4];

    *highlighted_pc = cpu->PC != pc_before;

    if (delta->rd != 0 && cpu->reg_x[delta->rd] != delta->rd_value)
    {
        highlighted_registers[delta->rd] = 1;
    }

    if (delta->overwritten_size != 0)
    {
        memcpy(old_memory, &delta->mem_data, delta->overwritten_size);
        for (size_t index = 0; index < delta->overwritten_size; ++index)
        {
            uint32_t address = delta->memory_address + (uint32_t)index;
            if (address < MEMORY_SIZE && cpu->memory[address] != old_memory[index])
            {
                highlighted_memory[address] = 1;
                if (first_changed_address == MEMORY_SIZE)
                {
                    first_changed_address = address;
                }
            }
        }
    }

    return first_changed_address;
}

static void print_console(WINDOW *window, const Console *console)
{
    int row = 1;
    int column = 1;
    int max_rows;
    int max_columns;

    getmaxyx(window, max_rows, max_columns);
    werase(window);
    wborder(window, '|', '|', '-', '-', '+', '+', '+', '+');

    wattron(window, COLOR_PAIR(PAIR_LABEL));
    mvwprintw(window, 0, 1, "Console");
    wattroff(window, COLOR_PAIR(PAIR_LABEL));

    for (size_t index = 0; index < console->length && row < max_rows; ++index)
    {
        char character = console->text[index];

        if (character == '\n')
        {
            row++;
            column = 1;
        }
        else if (column < max_columns - 1)
        {
            mvwaddch(window, row, column, character);
            column++;
        }
    }

    wrefresh(window);
}

static void display_render(const RV_sys *cpu,
                           const uint8_t highlighted_registers[REGISTERS_NUM],
                           const uint8_t highlighted_memory[MEMORY_SIZE],
                           int highlighted_pc, const char *status,
                           unsigned int memory_top_row,
                           WINDOW *console_window)
{
    erase();
    move(0, 0); // Move hardware cursor to top-left (0,0)
    
    print_control_legend();
    print_status(status);
    print_program_counter(cpu, highlighted_pc);
    print_registers(cpu, highlighted_registers);

    int available_rows = LINES - getcury(stdscr) - 1;
    int memory_rows = available_rows - 1;
    if (memory_rows > (int)MEMORY_WINDOW_ROWS)
    {
        memory_rows = MEMORY_WINDOW_ROWS;
    }
    if (memory_rows < 0)
    {
        memory_rows = 0;
    }

    int console_rows = available_rows - memory_rows - 1;
    if (console_rows > CONSOLE_WINDOW_ROWS)
    {
        console_rows = CONSOLE_WINDOW_ROWS;
    }
    if (console_rows < 0)
    {
        console_rows = 0;
    }

    if (memory_rows > 0)
    {
        print_memory(cpu, memory_top_row, highlighted_memory,
                 (unsigned int)memory_rows);
    }

    refresh(); // Swap buffers and draw the physical screen first.

    if (console_window != NULL && console_rows > 0)
    {
        wresize(console_window, console_rows, COLS);
        mvwin(console_window, LINES - console_rows, 0);
        print_console(console_window, &cpu->console);
    }
}

// Main Event Loop --------------------------------------------------------------------------
int TUI_run(RV_sys *cpu)
{
    if (cpu == NULL || terminal_init() != 0)
    {
        terminal_restore();
        return 1;
    }

    DisplayKey key;
    uint8_t highlighted_registers[REGISTERS_NUM] = {0};
    uint8_t highlighted_memory[MEMORY_SIZE] = {0};
    int highlighted_pc = 0;
    int error_blocked = 0;
    char status[96] = "Running";
    unsigned int memory_top_row = MEMORY_WINDOW_ROWS - 1u;
    int running = 1;
    console_window = newwin(CONSOLE_WINDOW_ROWS, COLS, 0, 0);

    display_render(cpu, highlighted_registers, highlighted_memory,
                   highlighted_pc, status, memory_top_row, console_window);

    while (running)
    {
        if (read_display_key(&key) != 0) break;

        switch (key)
        {
            case DISPLAY_KEY_STEP_FORWARD:
                if (error_blocked || cpu->is_halted) continue;

                {
                    uint32_t pc_before = cpu->PC;
                    uint32_t instruction = 0;
                    if (pc_before <= MEMORY_SIZE - sizeof instruction)
                    {
                        instruction = (uint32_t)cpu->memory[pc_before]
                            | (uint32_t)cpu->memory[pc_before + 1u] << 8
                            | (uint32_t)cpu->memory[pc_before + 2u] << 16
                            | (uint32_t)cpu->memory[pc_before + 3u] << 24;
                    }

                    clear_change_highlights(highlighted_registers,
                                            highlighted_memory,
                                            &highlighted_pc);
                    step_result result = cpu_step(cpu);

                    if (result == STEP_ILLEGAL)
                    {
                        snprintf(status, sizeof status,
                                 "Illegal instruction at 0x%08" PRIx32
                                 " (instruction 0x%08" PRIx32 ")",
                                 pc_before, instruction);
                        error_blocked = 1;
                    }
                    else if (result == STEP_BAD_ADDRESS)
                    {
                        snprintf(status, sizeof status,
                                 "Invalid memory address at PC 0x%08" PRIx32,
                                 pc_before);
                        error_blocked = 1;
                    }
                    else if (result == STEP_OK && cpu->history != NULL)
                    {
                        state_data delta = cpu->history->saved;
                        uint32_t first_changed_address = highlight_forward_changes(
                            cpu, pc_before, &delta,
                            highlighted_registers, highlighted_memory,
                            &highlighted_pc);
                        if (first_changed_address != MEMORY_SIZE)
                        {
                            memory_top_row = memory_top_row_for_address(first_changed_address);
                        }
                        snprintf(status, sizeof status, "%s",
                                 cpu->is_halted ? "Program finished" : "Running");
                    }
                    else
                    {
                        snprintf(status, sizeof status, "%s",
                                 cpu->is_halted ? "Program finished" : "Running");
                    }
                }
                break;
            case DISPLAY_KEY_STEP_BACK:
                {
                    clear_change_highlights(highlighted_registers,
                                            highlighted_memory,
                                            &highlighted_pc);
                    if (cpu->history != NULL)
                    {
                        state_data delta = cpu->history->saved;
                        uint32_t pc_before = cpu->PC;
                        uint32_t register_before = 0;
                        uint8_t memory_before[4] = {0};

                        if (delta.rd != 0)
                        {
                            register_before = cpu->reg_x[delta.rd];
                        }
                        if (delta.overwritten_size != 0)
                        {
                            for (size_t index = 0;
                                 index < delta.overwritten_size && index < 4u;
                                 ++index)
                            {
                                memory_before[index] =
                                    cpu->memory[delta.memory_address + (uint32_t)index];
                            }
                        }

                        cpu_prev(cpu);
                        highlighted_pc = cpu->PC != pc_before;

                        if (delta.rd != 0
                            && register_before != cpu->reg_x[delta.rd])
                        {
                            highlighted_registers[delta.rd] = 1;
                        }

                        uint32_t first_changed_address = MEMORY_SIZE;
                        if (delta.overwritten_size != 0)
                        {
                            for (size_t index = 0;
                                 index < delta.overwritten_size && index < 4u;
                                 ++index)
                            {
                                uint32_t address =
                                    delta.memory_address + (uint32_t)index;
                                if (memory_before[index] != cpu->memory[address])
                                {
                                    highlighted_memory[address] = 1;
                                    if (first_changed_address == MEMORY_SIZE)
                                    {
                                        first_changed_address = address;
                                    }
                                }
                            }
                        }
                        if (first_changed_address != MEMORY_SIZE)
                        {
                            memory_top_row = memory_top_row_for_address(first_changed_address);
                        }
                    }
                    else
                    {
                        cpu_prev(cpu);
                    }

                    error_blocked = 0;
                    snprintf(status, sizeof status, "%s",
                             cpu->is_halted ? "Program finished" : "Running");
                }
                break;
            case DISPLAY_KEY_MEMORY_UP:
                if (memory_top_row + 1u < MEMORY_ROW_COUNT) memory_top_row++;
                break;
            case DISPLAY_KEY_MEMORY_DOWN:
                if (memory_top_row > MEMORY_WINDOW_ROWS - 1u) memory_top_row--;
                break;
            case DISPLAY_KEY_MEMORY_STACK:
                memory_top_row = MEMORY_ROW_COUNT - 1u;
                break;
            case DISPLAY_KEY_MEMORY_TEXT:
                memory_top_row = MEMORY_WINDOW_ROWS - 1u;
                break;
            case DISPLAY_KEY_QUIT:
                running = 0;
                continue;
            default:
                continue;
        }

        display_render(cpu, highlighted_registers, highlighted_memory,
                   highlighted_pc, status, memory_top_row, console_window);
    }

    terminal_restore();
    return 0;
}