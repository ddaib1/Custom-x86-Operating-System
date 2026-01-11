LIBRARY_SRC = $(wildcard library/*/*.c)
DEVICE_SRC = $(wildcard device/*/*.c)
CONSOLE_SRC = $(wildcard console/*.c)
APP_SRC = $(wildcard application/*/*.c)

LIBRARY_OBJ = $(LIBRARY_SRC:.c=.o)
DEVICE_OBJ = $(DEVICE_SRC:.c=.o)
CONSOLE_OBJ = $(CONSOLE_SRC:.c=.o)
APP_OBJ = $(APP_SRC:.c=.o)

O_FILES = kernel.o $(CONSOLE_OBJ) $(DEVICE_OBJ) $(LIBRARY_OBJ) $(APP_OBJ)

all: qemu_launch

qemu_launch: os.bin
	qemu-system-i386 -drive format=raw,file=$<

os.bin: boot.bin kernel.bin
	cat $^ > $@

boot.bin: kernel.bin boot.asm
	FILE_SIZE=$$(stat -L -c %s $<); \
	sed "s/FILE_SIZE/$$FILE_SIZE/" boot.asm > withFileSize.asm
	nasm withFileSize.asm -f bin -o $@
	rm withFileSize.asm

kernel.bin: kernel-entry.o ${O_FILES}
	ld -m elf_i386 -s -o $@ -Ttext 0x1000 $^ --oformat binary

kernel-entry.o: kernel-entry.elf
	nasm $< -f elf -o $@

${O_FILES}:
	gcc -fno-pie -m32 -ffreestanding -Iinclude -c ${@:.o=.c} -o $@

clean:
	$(RM) *.bin *.o
	find . -name \*.o | xargs --no-run-if-empty rm
