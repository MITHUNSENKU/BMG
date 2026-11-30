; sound.inc - PC speaker sound code

; =============================================================================
; sound.asm - PC Speaker Sound Effects for Bare Metal Mario-style Platformer
; =============================================================================
; %included from kernel.asm — 32-bit protected mode, NASM syntax
; Drives the PC speaker via the 8254 PIT (channel 2) for simple sound effects.
;
; PIT base frequency = 1,193,182 Hz
; Port 0x43 = PIT control word register
; Port 0x42 = PIT channel 2 data port
; Port 0x61 = System control port (bits 0-1 control speaker)
; =============================================================================

; -------------------------------------------------------------------------
; Constants
; -------------------------------------------------------------------------
PIT_FREQUENCY   equ 1193182     ; PIT oscillator frequency in Hz
PIT_CMD_PORT    equ 0x43        ; PIT command register
PIT_CH2_PORT    equ 0x42        ; PIT channel 2 data port
SPEAKER_PORT    equ 0x61        ; speaker gate / enable port

; Sound effect frequencies (Hz)
SFX_JUMP_FREQ   equ 500
SFX_JUMP_DUR    equ 4           ; duration in ticks

SFX_COIN_FREQ1  equ 1000       ; first tone of coin sound
SFX_COIN_FREQ2  equ 1500       ; second tone of coin sound
SFX_COIN_DUR1   equ 2          ; duration of first tone
SFX_COIN_DUR2   equ 3          ; duration of second tone (queued)

SFX_STOMP_FREQ  equ 200
SFX_STOMP_DUR   equ 3

SFX_DIE_FREQ    equ 400
SFX_DIE_DUR     equ 15

SFX_1UP_FREQ    equ 800
SFX_1UP_DUR     equ 8

SFX_BUMP_FREQ   equ 150
SFX_BUMP_DUR    equ 2

; -------------------------------------------------------------------------
; Data Section
; -------------------------------------------------------------------------

; =============================================================================
; play_sound
; =============================================================================
; Plays a tone on the PC speaker.
; Input:  EAX = frequency in Hz (must be > 0)
;         EBX = duration in timer ticks
; Clobbers: EAX, ECX, EDX (caller-save)
; =============================================================================
play_sound:
    push    edx
    push    ecx
    push    ebx
    push    eax

    ; --- Calculate PIT divisor = 1,193,182 / frequency ---
    mov     ecx, eax            ; ecx = frequency
    test    ecx, ecx
    jz      .play_zero          ; avoid divide by zero

    mov     eax, PIT_FREQUENCY
    xor     edx, edx
    div     ecx                 ; eax = divisor = PIT_FREQUENCY / freq
    mov     ecx, eax            ; ecx = divisor

    ; --- Program PIT channel 2: square wave mode ---
    ; Control word: channel 2, lobyte/hibyte, mode 3, binary
    ; = 10110110b = 0xB6
    mov     al, 0xB6
    out     PIT_CMD_PORT, al

    ; Send divisor low byte then high byte to channel 2
    mov     al, cl              ; low byte of divisor
    out     PIT_CH2_PORT, al
    mov     al, ch              ; high byte of divisor
    out     PIT_CH2_PORT, al

    ; --- Enable the PC speaker ---
    ; Read current port 0x61 value, set bits 0 and 1
    in      al, SPEAKER_PORT
    or      al, 0x03            ; bit 0 = gate, bit 1 = speaker data
    out     SPEAKER_PORT, al

    ; --- Record end tick ---
    pop     eax                 ; restore original eax (frequency, not needed)
    mov     eax, [tick_count]
    add     eax, ebx            ; end_tick = tick_count + duration
    mov     [sound_end_tick], eax
    mov     byte [sound_playing], 1
    jmp     .play_done

.play_zero:
    pop     eax
.play_done:
    pop     ebx
    pop     ecx
    pop     edx
    ret


; =============================================================================
; sound_stop
; =============================================================================
; Disables the PC speaker immediately.
; =============================================================================
sound_stop:
    push    eax

    ; Clear bits 0 and 1 of port 0x61 to disable the speaker
    in      al, SPEAKER_PORT
    and     al, 0xFC            ; ~0x03 = 0xFC — clear speaker enable bits
    out     SPEAKER_PORT, al

    mov     byte [sound_playing], 0

    pop     eax
    ret


; =============================================================================
; sound_update
; =============================================================================
; Called every frame. Checks if the current sound has expired and stops it.
; Also handles queued multi-tone sounds.
; =============================================================================
sound_update:
    pushad

    ; Is a sound currently playing?
    cmp     byte [sound_playing], 0
    je      .update_done

    ; Check if the sound has expired: tick_count >= sound_end_tick
    mov     eax, [tick_count]
    cmp     eax, [sound_end_tick]
    jl      .update_done        ; not yet — keep playing

    ; Sound expired — stop it
    call    sound_stop

    ; Check if there's a queued sound to play next
    mov     eax, [sound_queue_freq]
    test    eax, eax
    jz      .update_done        ; no queued sound

    ; Play the queued sound
    mov     ebx, [sound_queue_dur]
    ; Clear the queue
    mov     dword [sound_queue_freq], 0
    mov     dword [sound_queue_dur], 0
    call    play_sound

.update_done:
    popad
    ret


; =============================================================================
; sfx_jump — Rising tone for jumping
; =============================================================================
; Plays ~500 Hz for 4 ticks
; =============================================================================
sfx_jump:
    push    eax
    push    ebx
    mov     eax, SFX_JUMP_FREQ
    mov     ebx, SFX_JUMP_DUR
    ; Clear any queued sound
    mov     dword [sound_queue_freq], 0
    mov     dword [sound_queue_dur], 0
    call    play_sound
    pop     ebx
    pop     eax
    ret


; =============================================================================
; sfx_coin — Two-tone coin collection sound
; =============================================================================
; Plays ~1000 Hz for 2 ticks, then queues ~1500 Hz for 3 ticks
; =============================================================================
sfx_coin:
    push    eax
    push    ebx
    ; Play the first tone immediately
    mov     eax, SFX_COIN_FREQ1
    mov     ebx, SFX_COIN_DUR1
    call    play_sound
    ; Queue the second tone
    mov     dword [sound_queue_freq], SFX_COIN_FREQ2
    mov     dword [sound_queue_dur], SFX_COIN_DUR2
    pop     ebx
    pop     eax
    ret


; =============================================================================
; sfx_stomp — Low thud for stomping an enemy
; =============================================================================
; Plays ~200 Hz for 3 ticks
; =============================================================================
sfx_stomp:
    push    eax
    push    ebx
    mov     eax, SFX_STOMP_FREQ
    mov     ebx, SFX_STOMP_DUR
    mov     dword [sound_queue_freq], 0
    mov     dword [sound_queue_dur], 0
    call    play_sound
    pop     ebx
    pop     eax
    ret


; =============================================================================
; sfx_die — Descending death tone
; =============================================================================
; Plays ~400 Hz for 15 ticks (long, somber)
; =============================================================================
sfx_die:
    push    eax
    push    ebx
    mov     eax, SFX_DIE_FREQ
    mov     ebx, SFX_DIE_DUR
    mov     dword [sound_queue_freq], 0
    mov     dword [sound_queue_dur], 0
    call    play_sound
    pop     ebx
    pop     eax
    ret


; =============================================================================
; sfx_1up — Ascending 1-up sound
; =============================================================================
; Plays ~800 Hz for 8 ticks
; =============================================================================
sfx_1up:
    push    eax
    push    ebx
    mov     eax, SFX_1UP_FREQ
    mov     ebx, SFX_1UP_DUR
    mov     dword [sound_queue_freq], 0
    mov     dword [sound_queue_dur], 0
    call    play_sound
    pop     ebx
    pop     eax
    ret


; =============================================================================
; sfx_bump — Short low thud when hitting a ceiling block
; =============================================================================
sfx_bump:
    push    eax
    push    ebx
    mov     eax, SFX_BUMP_FREQ
    mov     ebx, SFX_BUMP_DUR
    mov     dword [sound_queue_freq], 0
    mov     dword [sound_queue_dur], 0
    call    play_sound
    pop     ebx
    pop     eax
    ret
