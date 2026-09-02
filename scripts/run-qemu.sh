#!/usr/bin/env sh

set -eu
exec qemu-system-riscv64 -machine virt -bios none \
  -kernel build/kernel.elf -nographic -monitor none -serial stdio
