-include make.config

CC   = i686-elf-gcc
LD   = i686-elf-ld
OBJC = objcopy
ASM  = nasm
QEMU = qemu-system-x86_64

EFI_INC = /usr/include/efi
EFI_LIB = /usr/lib
LIBS    = -lefi -lgnuefi


CFLAGS  = -ffreestanding -m32 -O2 -Wall -Wextra
CEFLAGS = -I$(EFI_INC) -I$(EFI_INC)/x86_64 \
	  -ffreestanding -fno-stack-protector -fno-stack-check \
	  -fshort-wchar  -mno-red-zone -maccumulate-outgoing-args \
	  -Wall -Wextra
LEFLAGS = -nostdlib -znocombreloc -T $(EFI_LIB)/elf_x86_64_efi.lds \
	  -shared  -Bsymbolic -L$(EFI_LIB) $(EFI_LIB)/crt0-efi-x86_64.o
LDFLAGS = -T src/linker.ld


asm_compile     = src/boot/starter.asm src/boot/boot.asm
asm_destination = src/boot/starter.bin src/boot/boot.bin
compile_special = src/kernel/kernel.c src/kernel/entry.asm
special_dest    = src/kernel/kernel.o src/kernel/entry.o
special_final   = src/kernel/kernel.exec src/kernel/entry.o

cfiles_compile  = src/kernel/libraries/string.c src/kernel/libraries/math.c src/kernel/libraries/stdmem.c src/kernel/libraries/hwreg.c src/drivers/vga.c src/drivers/i8042.c src/drivers/ps2kbd.c src/drivers/ps2mauz.c src/init/init.c 
cfiles_dest     = src/kernel/libraries/string.o src/kernel/libraries/math.o src/kernel/libraries/stdmem.o src/kernel/libraries/hwreg.o src/drivers/vga.o src/drivers/i8042.o src/drivers/ps2kbd.o src/drivers/ps2mauz.o src/init/init.o 

os_dest         = build/os.img


all: $(asm_destination) $(special_dest) $(cfiles_dest) $(special_final) run

%.bin: %.asm
	$(ASM) -f bin $< -o $@
%.o:   %.asm
	$(ASM) -f elf32 $< -o $@
%.o:   %.c
	$(CC) $(CFLAGS) -c $< -o $@
%.exec: %.o
	$(LD) $(LDFLAGS) -o $@ --oformat binary src/kernel/entry.o $^ $(cfiles_dest)
%.bin: %.o
	$(LD) $(LDFLAGS) -o $@ --oformat binary $^
run:
	cat $(asm_destination) src/kernel/kernel.exec > $(os_dest)
	dd if=/dev/null of=$(os_dest) bs=1 count=0 seek=1474560
ifeq ($(USE_COMPAT),n)
	$(QEMU) -drive file=$(os_dest),format=raw -monitor stdio
endif
clean:
	rm -rf src/boot/*.bin
	rm -rf src/kernel/kernel.exec
	rm -rf src/**/*.o
	rm -rf src/**/**/*.o
	rm -rf build/*.img
