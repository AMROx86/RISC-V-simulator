#!/bin/sh
set -eu

usage() {
    echo "Usage: $0 assembly-file" >&2
    echo "Creates out/<assembly-file>.bin" >&2
    exit 2
}

if [ "$#" -ne 1 ]; then
    usage
fi

input=$1
if [ ! -f "$input" ]; then
    echo "Assembly source not found: $input" >&2
    exit 1
fi

prefix=${RISCV_PREFIX:-riscv64-unknown-elf-}
arch=${RISCV_ARCH:-rv32im}
abi=${RISCV_ABI:-ilp32}
assembler=${RISCV_AS:-${prefix}as}
linker=${RISCV_LD:-${prefix}ld}
objcopy=${RISCV_OBJCOPY:-${prefix}objcopy}
script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
linker_script=$script_dir/riscv-flat.ld
input_name=$(basename -- "$input")
input_stem=${input_name%.*}
output="out/$input_stem.bin"

for tool in "$assembler" "$linker" "$objcopy"; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "Required RISC-V tool not found: $tool" >&2
        echo "Install a RISC-V GNU binutils toolchain or set RISCV_PREFIX/RISCV_AS/RISCV_LD/RISCV_OBJCOPY." >&2
        exit 1
    fi
done

mkdir -p out
temp_dir=$(mktemp -d)
trap 'rm -rf "$temp_dir"' EXIT HUP INT TERM

object=$temp_dir/program.o
elf=$temp_dir/program.elf

"$assembler" -march="$arch" -mabi="$abi" -o "$object" "$input"
"$linker" -m elf32lriscv -T "$linker_script" -o "$elf" "$object"
"$objcopy" -O binary "$elf" "$output"

printf '%s\n' "$output"