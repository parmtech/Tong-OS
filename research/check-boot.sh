#!/usr/bin/env bash
# Run in research/ after building the test kernel.
set -euo pipefail
case "$1" in
  direct) boot=(-kernel iso/boot/tong.elf) ;;
  iso) boot=(-cdrom tong.iso -boot d) ;;
  *) exit 2 ;;
esac
for ram in 32 64 128; do
  log="boot-$1-$ram.log"
  : > "$log"
  rc=0
  timeout 30s qemu-system-i386 -m "$ram" "${boot[@]}" -display none \
    -serial "file:$log" -monitor none -no-reboot \
    -device isa-debug-exit,iobase=0xf4,iosize=0x04 || rc=$?
  cat "$log"
  if [[ $rc -ne 33 ]] || ! diff -u <(printf '%s\n' BOOT_OK MEM_OK COMPUTE_OK SCHED_OK KERNEL_SMOKE_OK) "$log"; then
    echo "::error title=Boot failed::$1 RAM=$ram MiB exit=$rc markers=$(tr '\n' ' ' < "$log")"
    exit 1
  fi
  echo "::notice title=Scheduler verified::$1 RAM=$ram MiB slots=4096 mixed_updates=20000 empty, boundaries, duplicate wake/block, fill, drain and cleanup passed"
done
