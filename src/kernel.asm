; =============================================================================
; BARE METAL MARIO - Kernel (kernel.asm)
; Stage 2: Sets up protected mode, VGA, interrupts, then runs the game
; Loaded at 0x8000 by bootloader. Assembled as flat binary (-f bin).
; =============================================================================

[BITS 16]
[ORG 0x8000]

stage2_start:
    cli

    ; ---- Set VGA Mode 13h (320x200, 256 colors) while in real mode ----
    mov ax, 0x0013
    int 0x10
    cli                             ; Re-disable IF in case BIOS INT 10h enabled it

    ; ---- Enable A20 line (check first, then BIOS, Fast A20, and 8042 KBC) ----
    call check_a20
    test ax, ax
    jnz .a20_done

    mov ax, 0x2401                  ; BIOS A20 gate enable
    int 0x15
    call check_a20
    test ax, ax
    jnz .a20_done

    in al, 0x92                     ; Fast A20 (only if port is implemented)
    cmp al, 0xFF
    je .a20_try_kbc
    or al, 2
    and al, 0xFE                    ; Never set bit 0 (system reset!)
    out 0x92, al
    call check_a20
    test ax, ax
    jnz .a20_done

.a20_try_kbc:
    call a20_wait_input
    mov al, 0xAD                    ; Disable keyboard
    out 0x64, al
    call a20_wait_input
    mov al, 0xD0                    ; Read output port
    out 0x64, al
    call a20_wait_output
    in al, 0x60
    push ax
    call a20_wait_input
    mov al, 0xD1                    ; Write output port
    out 0x64, al
    call a20_wait_input
    pop ax
    or al, 2                        ; Set A20 bit
    out 0x60, al
    call a20_wait_input
    mov al, 0xAE                    ; Re-enable keyboard
    out 0x64, al
    call a20_wait_input

.a20_done:

    ; ---- Load GDT ----
    lgdt [gdt_descriptor]

    ; ---- Enter Protected Mode ----
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    ; Far jump to 32-bit code
    jmp 0x08:pm_entry

; 16-bit helpers for A20 verification & 8042 KBC handshake
check_a20:
    push ds
    push es
    push di
    push si
    xor ax, ax
    mov es, ax
    mov di, 0x0500
    mov ax, 0xFFFF
    mov ds, ax
    mov si, 0x0510
    mov al, [es:di]
    push ax
    mov al, [ds:si]
    push ax
    mov byte [es:di], 0x00
    mov byte [ds:si], 0xFF
    cmp byte [es:di], 0xFF
    pop ax
    mov [ds:si], al
    pop ax
    mov [es:di], al
    mov ax, 0
    je .a20_off
    mov ax, 1
.a20_off:
    pop si
    pop di
    pop es
    pop ds
    ret

a20_wait_input:
    push cx
    mov cx, 0xFFFF
.wi_loop:
    in al, 0x64
    cmp al, 0xFF
    je .wi_done
    test al, 2
    loopnz .wi_loop
.wi_done:
    pop cx
    ret

a20_wait_output:
    push cx
    mov cx, 0xFFFF
.wo_loop:
    in al, 0x64
    cmp al, 0xFF
    je .wo_done
    test al, 1
    loopz .wo_loop
.wo_done:
    pop cx
    ret

; =============================================================================
; GDT (must be reachable before protected mode switch)
; =============================================================================
gdt_start:
    dd 0, 0                         ; Null descriptor
    dw 0xFFFF, 0x0000               ; Code segment (0x08): base=0, limit=4GB
    db 0x00, 10011010b, 11001111b, 0x00
    dw 0xFFFF, 0x0000               ; Data segment (0x10): base=0, limit=4GB
    db 0x00, 10010010b, 11001111b, 0x00
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

; =============================================================================
; 32-bit Protected Mode
; =============================================================================
[BITS 32]

pm_entry:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000

    ; ---- PIT Timer ~60Hz ----
    mov al, 0x36
    out 0x43, al
    mov ax, 19886
    out 0x40, al
    mov al, ah
    out 0x40, al

    ; ---- Setup IDT & PIC ----
    call setup_idt
    call remap_pic

    ; Drain any stale byte in PS/2 keyboard buffer before enabling IRQ1
    mov ecx, 64
.drain_kb:
    in al, 0x64
    cmp al, 0xFF
    je .drain_done
    test al, 1
    jz .drain_done
    in al, 0x60
    dec ecx
    jnz .drain_kb
.drain_done:
    sti

    ; ---- Jump to game ----
    jmp game_main

; =============================================================================
; PIC Remapping (Master IRQ0-7 -> INT 0x20-0x27, Slave IRQ8-15 -> 0x28-0x2F)
; =============================================================================
remap_pic:
    mov al, 0x11
    out 0x20, al
    out 0xA0, al
    mov al, 0x20
    out 0x21, al
    mov al, 0x28
    out 0xA1, al
    mov al, 4
    out 0x21, al
    mov al, 2
    out 0xA1, al
    mov al, 0x01
    out 0x21, al
    out 0xA1, al
    mov al, 0xFC                    ; Unmask IRQ0 (timer) and IRQ1 (keyboard)
    out 0x21, al
    mov al, 0xFF                    ; Mask all slave IRQs
    out 0xA1, al
    ret

; =============================================================================
; Helper to install an IDT entry: ecx = vector, eax = handler address
; =============================================================================
set_idt_entry:
    push ebx
    mov ebx, ecx
    shl ebx, 3                      ; vector * 8
    mov word [idt_start + ebx], ax
    mov word [idt_start + ebx + 2], 0x08
    mov byte [idt_start + ebx + 4], 0
    mov byte [idt_start + ebx + 5], 0x8E
    shr eax, 16
    mov word [idt_start + ebx + 6], ax
    pop ebx
    ret

; =============================================================================
; IDT Setup (populates all 256 vectors safely so spurious IRQs cannot crash)
; =============================================================================
setup_idt:
    xor ecx, ecx
.fill_default:
    mov eax, default_int_handler
    cmp ecx, 0x20
    jl .set_entry
    cmp ecx, 0x28
    jl .use_master_irq
    cmp ecx, 0x30
    jl .use_slave_irq
    jmp .set_entry
.use_master_irq:
    mov eax, default_irq_master
    jmp .set_entry
.use_slave_irq:
    mov eax, default_irq_slave
.set_entry:
    call set_idt_entry
    inc ecx
    cmp ecx, 256
    jl .fill_default

    ; Install Timer (INT 0x20) and Keyboard (INT 0x21)
    mov ecx, 0x20
    mov eax, timer_handler
    call set_idt_entry

    mov ecx, 0x21
    mov eax, keyboard_handler
    call set_idt_entry

    lidt [idt_descriptor]
    ret

idt_descriptor:
    dw 256 * 8 - 1
    dd idt_start

; =============================================================================
; Interrupt Handlers
; =============================================================================
default_int_handler:
    iret

default_irq_master:
    push eax
    mov al, 0x20
    out 0x20, al
    pop eax
    iret

default_irq_slave:
    push eax
    mov al, 0x20
    out 0xA0, al
    out 0x20, al
    pop eax
    iret

timer_handler:
    pushad
    inc dword [tick_count]
    mov al, 0x20
    out 0x20, al
    popad
    iret

keyboard_handler:
    pushad
    in al, 0x60
    test al, 0x80
    jnz .key_release
    mov [last_scancode], al
    movzx ebx, al
    mov byte [key_state + ebx], 1
    jmp .kb_done
.key_release:
    and al, 0x7F
    movzx ebx, al
    mov byte [key_state + ebx], 0
.kb_done:
    mov al, 0x20
    out 0x20, al
    popad
    iret

; =============================================================================
; Constants / Scancodes
; =============================================================================
KEY_ESC     equ 0x01
KEY_ENTER   equ 0x1C
KEY_W       equ 0x11
KEY_A       equ 0x1E
KEY_D       equ 0x20
KEY_SPACE   equ 0x39
KEY_UP      equ 0x48
KEY_LEFT    equ 0x4B
KEY_RIGHT   equ 0x4D
KEY_DOWN    equ 0x50

SCREEN_WIDTH    equ 320
SCREEN_HEIGHT   equ 200
SCREEN_SIZE     equ SCREEN_WIDTH * SCREEN_HEIGHT
VGA_FRAMEBUFFER equ 0xA0000
BACK_BUFFER     equ 0x100000
TILE_BYTES      equ 16 * 16
CHAR_WIDTH      equ 8
CHAR_HEIGHT     equ 8
SKY_BLUE_COLOR  equ 0x3B
VGA_PAL_INDEX   equ 0x3C8
VGA_PAL_DATA    equ 0x3C9

; Tile/Level constants
TILE_SKY        equ 0
TILE_GROUND     equ 1
TILE_BRICK      equ 2
TILE_QUESTION   equ 3
TILE_USED_Q     equ 4
TILE_PIPE_TL    equ 5
TILE_PIPE_TR    equ 6
TILE_PIPE_BL    equ 7
TILE_PIPE_BR    equ 8
TILE_FLAGPOLE   equ 9
TILE_FLAG       equ 10
TILE_COIN       equ 11
TILE_CLOUD      equ 12
TILE_BUSH       equ 13
TILE_HARD       equ 14
TILE_DIRT       equ 15
TILE_SIZE       equ 16
LEVEL_WIDTH     equ 200
LEVEL_HEIGHT    equ 13
MAX_ENEMIES     equ 16

; =============================================================================
; INCLUDED CODE FILES
; =============================================================================

%include "game.inc"
%include "render.inc"
%include "physics.inc"
%include "sound.inc"
%include "level.inc"

; =============================================================================
; ALL DATA - placed after all code
; =============================================================================
all_data_start:

; Kernel variables
tick_count:     dd 0
last_scancode:  db 0
key_state:      times 128 db 0

; Game variables
player_x:        dd 48
player_y:        dd 160
player_sub_x:    dd 0
player_sub_y:    dd 0
player_vx:       dd 0
player_vy:       dd 0
player_dir:      db 0
player_on_ground: db 0
player_frame:    db 5
player_alive:    db 1
player_anim_tick: dd 0
camera_x:        dd 0
score:           dd 0
lives:           db 3
coins:           db 0
game_state:      db 0
death_timer:     dd 0
win_timer:       dd 0
last_tick:       dd 0

; Enemy data
enemy_x:         times MAX_ENEMIES dd 0
enemy_y:         times MAX_ENEMIES dd 0
enemy_type:      times MAX_ENEMIES db 0
enemy_dir:       times MAX_ENEMIES db 0
enemy_alive:     times MAX_ENEMIES db 0
enemy_frame:     times MAX_ENEMIES db 0

; Sound variables
sound_playing:   db 0
sound_end_tick:  dd 0
sound_queue_freq: dd 0
sound_queue_dur: dd 0

; Physics temp
phys_temp:       dd 0

; Strings
str_title:       db 'BARE METAL MARIO', 0
str_subtitle:    db 'X86 STANDALONE TILE OS', 0
str_press_enter: db 'PRESS ENTER TO START', 0
str_controls:    db 'ARROWS/AD:MOVE  SPACE/UP:JUMP', 0
str_score:       db 'SCORE-', 0
str_lives_txt:   db 'LIVES-', 0
str_coins_txt:   db 'COINS-', 0
str_game_over:   db 'GAME OVER', 0
str_you_win:     db 'YOU WIN!', 0
str_press_r:     db 'PRESS ENTER TO RESTART', 0
str_halted:      db 'GAME HALTED - SAFE TO POWER OFF', 0

; Include graphics data, palette, font, level data
%include "sprites.inc"
%include "palette.inc"
%include "font.inc"
%include "levelmap.inc"

; IDT (2KB, zeroed) - at the very end
idt_start:    times (256 * 8) db 0
