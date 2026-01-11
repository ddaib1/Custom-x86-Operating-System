
gdt_start_segment:
	dq 0x0		; null segment descriptor

gdt_code_segment:
	dw 0xffff	; limit (bits 0-15)
	dw 0x0000	; base (bits 0-15)
	db 0x00		; base (bits 16-23)
	db 0x9b		; access byte: p=1, dpl=0, s=1, e=1, dc=0, rw=1, a=0
	db 0xcf		; flags: g=1, db=1, l=0, reserved=0
	db 0x00		; base (bits 24-31)

gdt_data_segment:
	dw 0xffff	; limit (bits 0-15)
	dw 0x0000	; base (bits 0-15)
	db 0x00		; base (bits 16-23)
	db 0x93		; access byte: p=1, dpl=0, s=1, e=0, dc=0, rw=1, a=0
	db 0xcf		; flags: g=1, db=1, l=0, reserved=0
	db 0x00		; base (bits 24-31)

gdt_end:

gdt_descriptor:
	dw gdt_end - gdt_start_segment - 1
	dd gdt_start_segment

CODE_SEGMENT_INDEX EQU gdt_code_segment - gdt_start_segment	; 0x08
DATA_SEGMENT_INDEX EQU gdt_data_segment - gdt_start_segment	; 0x10
