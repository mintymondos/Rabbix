#!/bin/sh
clear

set -e
PATH="$HOME/opt/cross/bin:$PATH"
CC=${CC:-i686-elf-gcc}
CFLAGS="-std=gnu11 -O2 -Wall -Wextra -ffreestanding -fno-pic -fno-stack-protector -mno-sse -mno-mmx -Wshadow"
mkdir -p build isodir/boot/grub

nasm -f elf32 boot/GRUB/header.asm -o build/header.o
nasm -f elf32 boot/GRUB/main.asm -o build/boot.o

OBJS="build/header.o build/boot.o"
nasm -f elf32 arch/i386/gdtflush.asm -o build/gdt_flush.o
OBJS="$OBJS build/gdt_flush.o"
nasm -f elf32 arch/i386/isr.asm -o build/isr.o
OBJS="$OBJS build/isr.o"
nasm -f elf32 arch/i386/paging.asm -o build/paging.o
OBJS="$OBJS build/paging.o"
for src in drivers/*.c helpers/*.c userspace/*.c arch/i386/*.c mm/*.c filesystem/*.c funstuff/*.c; do
    obj="build/$(echo "$src" | tr / _ | sed 's/\.c$/.o/')"
    $CC $CFLAGS -c "$src" -o "$obj"
    echo "built $src -> $obj"
    OBJS="$OBJS $obj"
done

$CC -T linker.ld -o build/rabbix.bin -ffreestanding -nostdlib $OBJS -lgcc
grub-file --is-x86-multiboot2 build/rabbix.bin && echo "multiboot2 OK"

cp build/rabbix.bin isodir/boot/rabbix.bin
cat > isodir/boot/grub/grub.cfg <<'CFG'
set timeout=9
menuentry "Rabbix 0.01" {
    multiboot2 /boot/rabbix.bin
    boot
}
CFG
grub-mkrescue -d /usr/lib/grub/i386-pc --compress=xz --fonts= --locales= --themes= -o build/rabbix.iso isodir
echo "built build/rabbix.iso :D"
qemu-system-i386 -cdrom build/rabbix.iso -serial stdio -audiodev pa,id=snd0 -machine pcspk-audiodev=snd0
