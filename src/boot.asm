; =============================================================================
; BARE METAL MARIO - Stage 1 Bootloader (512 bytes)
; Boots from USB Pendrive (USB-HDD / USB-FDD) or Floppy/QEMU, no HDD needed.
; Loads kernel (Stage 2 + Game) to 0x8000, then jumps to 0x0000:0x8000.
; =============================================================================

[BITS 16]
[ORG 0x7C00]

KERNEL_SECTORS  equ 80            ; Load 40KB (80 * 512 bytes) -> 0x8000..0x12000
KERNEL_SEG      equ 0x0800        ; Physical 0x8000

; ---- Entry + Minimal BPB (keeps strict USB-FDD BIOSes happy) ----
    jmp short start
    nop

    db 'MARIOOS '                 ; OEM Name (8 bytes)
    dw 512                        ; Bytes per sector
    db 1                          ; Sectors per cluster
    dw 1                          ; Reserved sectors
    db 2                          ; FAT count
    dw 224                        ; Root entries
    dw 2880                       ; Total sectors (1.44MB)
    db 0xF0                       ; Media descriptor
    dw 9                          ; Sectors per FAT
bpb_spt:
    dw 18                         ; Sectors per track
bpb_heads:
    dw 2                          ; Number of heads
    dd 0                          ; Hidden sectors
    dd 0                          ; Large sectors
    db 0                          ; Drive number
    db 0                          ; Reserved
    db 0x29                       ; Boot signature
    dd 0x12345678                 ; Volume ID
    db 'MARIO      '              ; Volume label (11 bytes)
    db 'RAW     '                 ; FS type (8 bytes)

; ---- Stage 1 Boot Code ----
start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    sti

    mov [boot_drive], dl          ; Save BIOS boot drive (0x00=FDD, 0x80+=USB-HDD)

    ; Set 80x25 text mode for boot status
    mov ax, 0x0003
    int 0x10

    mov si, msg_load
    call print16

    ; Reset disk controller
    xor ah, ah
    mov dl, [boot_drive]
    int 0x13

    ; Check if EDD LBA Extensions (INT 13h AH=41h/42h) are supported
    ; Works reliably on USB pendrives in USB-HDD mode
    mov byte [use_lba], 0
    cmp byte [boot_drive], 0x80
    jb .query_chs                 ; Floppy/USB-FDD: use CHS

    mov ah, 0x41
    mov bx, 0x55AA
    mov dl, [boot_drive]
    int 0x13
    jc .query_chs
    cmp bx, 0xAA55
    jne .query_chs
    test cx, 1
    jz .query_chs
    mov byte [use_lba], 1
    jmp .load_start

.query_chs:
    ; Query BIOS drive geometry (INT 13h AH=08h)
    xor di, di
    mov es, di
    mov ah, 0x08
    mov dl, [boot_drive]
    int 0x13
    jc .load_start                ; Keep default 18 spt, 2 heads

    and cl, 0x3F                  ; Max sector number (1..63)
    jz .load_start
    xor ch, ch
    mov [bpb_spt], cx
    movzx ax, dh
    inc ax                        ; Heads = max_head + 1
    mov [bpb_heads], ax

.load_start:
    mov si, 1                     ; Start at LBA 1 (right after boot sector)
    mov di, KERNEL_SECTORS        ; Sectors remaining
    mov ax, KERNEL_SEG
    mov [dap_seg], ax

.load_loop:
    test di, di
    jz .load_done

    mov byte [retry_cnt], 3

.retry_sector:
    cmp byte [use_lba], 1
    je .read_lba

    ; ---- CHS Read (1 sector at a time, avoids track/DMA crossings) ----
    mov ax, si
    xor dx, dx
    div word [bpb_spt]            ; AX = track, DX = sector - 1
    inc dl
    mov cl, dl                    ; CL = sector (1-based)
    xor dx, dx
    div word [bpb_heads]          ; AX = cylinder, DX = head
    mov ch, al                    ; CH = low 8 bits of cylinder
    shl ah, 6
    or cl, ah                     ; High 2 bits of cylinder in CL[7:6]
    mov dh, dl                    ; DH = head

    mov ax, [dap_seg]
    mov es, ax
    xor bx, bx
    mov ax, 0x0201                ; AH=02 read, AL=1 sector
    mov dl, [boot_drive]
    int 0x13
    jnc .sector_ok
    jmp .read_retry

.read_lba:
    ; ---- EDD LBA Read (1 sector via DAP) ----
    mov word [dap_lba], si
    xor ax, ax
    mov ds, ax
    mov si, dap_packet
    mov ah, 0x42
    mov dl, [boot_drive]
    int 0x13
    mov si, [dap_lba]             ; Restore SI = current LBA
    jnc .sector_ok

.read_retry:
    xor ah, ah
    mov dl, [boot_drive]
    int 0x13
    dec byte [retry_cnt]
    jnz .retry_sector
    jmp .disk_error

.sector_ok:
    ; Advance destination by 512 bytes (32 paragraphs)
    add word [dap_seg], 32
    inc si
    dec di

    ; Print progress dot every 8 sectors
    test si, 7
    jnz .load_loop
    mov ax, 0x0E2E
    mov bx, 0x0007
    int 0x10
    jmp .load_loop

.load_done:
    mov si, msg_ok
    call print16
    jmp 0x0000:0x8000             ; Jump to kernel!

.disk_error:
    mov si, msg_err
    call print16
    cli
    hlt
    jmp $

print16:
    lodsb
    test al, al
    jz .p_done
    mov ah, 0x0E
    mov bx, 0x0007
    int 0x10
    jmp print16
.p_done:
    ret

; ---- Bootloader Data ----
boot_drive: db 0
use_lba:    db 0
retry_cnt:  db 0
msg_load:   db 'BareMetal Mario', 0
msg_ok:     db ' OK', 0
msg_err:    db ' ERR', 0

align 4
dap_packet:
    db 16                         ; Packet size
    db 0                          ; Reserved
    dw 1                          ; Number of sectors
    dw 0                          ; Buffer offset (0)
dap_seg:
    dw KERNEL_SEG                 ; Buffer segment
dap_lba:
    dd 1                          ; LBA low 32 bits
    dd 0                          ; LBA high 32 bits

; ---- Pad to MBR Partition Table at offset 446 (0x1BE) ----
times 446 - ($ - $$) db 0

; Partition 1 (Active bootable entry for USB-HDD BIOS compatibility)
    db 0x80                       ; Active/bootable flag
    db 0x00, 0x02, 0x00           ; Start CHS
    db 0x0C                       ; Partition type (FAT32 LBA / raw)
    db 0x01, 0x12, 0x4F           ; End CHS
    dd 1                          ; Start LBA
    dd 2879                       ; Total sectors (1.44MB image)

; Partitions 2-4 (empty)
    times 48 db 0

; Boot Signature
dw 0xAA55
