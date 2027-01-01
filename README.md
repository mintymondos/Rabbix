
=================
The RABBIX Kernel
=================
The RABBIX Kernel is a 32/64 bit monolithic UNIX like kernel designed to support as much (x86) hardware as possible whilst remaining small & efficent

current (x86) 32bit-flavor version: 0.01
current (x86) 64bit-flavor version: 0.00 (not indev yet, will be when the 32-bit flavor is released)

BUILD INFO:
    to install dependencies and other stuff, run ./build-cross.sh
    then after, build the kernel itself, run ./rub.sh

filesystem drivers
    Rabbix will eventually support the following filesystems 
        - fat12 [WIP]
        - fat16 [WIP]
        - fat32 [WIP]
        - exfat [VERY WIP!!!!!!!]
        - ext2 [WIP]
        - ext3 [WIP]
        - ext4 [WIP]
        - NTFS [who do i look like? microslop? WIP]
        - redsea [WIP] (long live King Terry the Terrible)

    - a note on RedSea
        RedSea will probably never be implemented into the 32 bit flavor of RABBIX.
update: RedSea filesystem support will be added into the 32 bit RABBIX flavor

BOOTLOADER SUPPORT:
currently the only thing that Rabbix 0.01 supports is 32 bit GRUB, however contributers can do whatever and add support for other bootloaders

X86-64 FLAVOR
    right now the version with the most priority is the regular 32 bit x86 kernel, x96-64 support will lag behind in terms of features upon release since the 32 bit version is of the highest priority.
