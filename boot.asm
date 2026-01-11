[bits 16]
[org 0x7c00]

; constants
KERNEL_ADDRESS equ 0x1000
NUM_SECTORS equ ((FILE_SIZE-1)/512)+1

; main instructions
start:
	; stack setup
	mov bp, 0x9000
	mov sp, bp
	mov [boot_drive], dl

	; disk read
	mov ah, 0x02		; mode for interrupt
	mov al, NUM_SECTORS	; number of sectors
	mov ch, 0x00		; cylinder
	mov cl, 0x02		; sector
	mov dh, 0x00		; head
	mov dl, [boot_drive]	; drive number

	mov bx, KERNEL_ADDRESS

	; check for disk read error
	int 0x13
	jc .disk_read_error

	; check for sector count error
	cmp al, NUM_SECTORS
	jne .sectors_count_error

	; disk read successful
	mov bx, OK_MSG
	call print_string

	; switch to protected mode
	cli					; turn off interrupts
	
	lgdt [gdt_descriptor]			; load the gdt descriptor
	mov eax, cr0				; move control register contents to 32-bit register
	or eax, 0x1				; flip the first bit
	mov cr0, eax				; move contents back to register
	jmp CODE_SEGMENT_INDEX:begin_32bit_mode	; code index 0x08
	
; error and status reporting
.disk_read_error:
	mov bx, DISK_ERROR_MSG
	call print_string
	jmp .hang

.sectors_count_error:
	mov bx, SECTORS_ERROR_MSG
	call print_string
	jmp .hang

.hang:
	jmp .hang

; print instructions
print_string:
	pusha
	mov ah, 0x0e
.print_string_lp:
	mov al, [bx]
	cmp al, 0
	je .print_string_lp_exit
	int 0x10
	inc bx
	jmp .print_string_lp
.print_string_lp_exit:
	popa
	ret

; data setup
boot_drive db 0
DISK_ERROR_MSG db "Disk read error occurred", 0
SECTORS_ERROR_MSG db "Incorrect number of sectors read into memory", 0
OK_MSG db "Kernel load was successful", 0

%include "gdt.asm"

[bits 32]

; 32-bit mode switch
begin_32bit_mode:
	mov ax, DATA_SEGMENT_INDEX		; data index 0x10
	mov ds, ax
	mov ss, ax
	mov es, ax
	mov fs, ax
	mov gs, ax
	
	mov ebp, 0x90000			; provides a larger stack
	mov esp, ebp

	jmp KERNEL_ADDRESS

times 510-($-$$) db 0
dw 0xAA55

