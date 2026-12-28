#!/bin/sh
set -eu

usage() {
    echo "Usage: $0 assembly-file" >&2
    exit 2
}

if [ "$#" -ne 1 ]; then
    usage
fi

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
simulator=${SIMULATOR:-$script_dir/../bin/riscv}

if [ ! -x "$simulator" ]; then
    echo "Simulator is not executable: $simulator" >&2
    echo "Build it with: make" >&2
    exit 1
fi

binary=$("$script_dir/assemble.sh" "$1")
exec "$simulator" "$binary"