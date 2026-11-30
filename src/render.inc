; render.inc - Rendering code (data separated)

; =============================================================================
; render.asm - VGA Mode 13h Rendering Engine
; Bare metal Mario-style platformer rendering routines
; 320x200, 256 colors, linear framebuffer at 0xA0000
; Back buffer at 0x100000 (1MB mark)
; %included from kernel.asm - no ORG or BITS directives
; =============================================================================

; --- Constants ---------------------------------------------------------------

; VGA palette ports

; =============================================================================
; setup_palette - Configure VGA palette with Mario-style colors
; Uses VGA DAC registers: write index to 0x3C8, then R,G,B to 0x3C9
; Each color component is 6-bit (0-63)
; =============================================================================
setup_palette:
    push eax
    push ecx
    push edx
    push esi

    ; Point to our palette data table
    mov esi, palette_data
    xor ecx, ecx               ; start at color index 0

    ; Write starting index to DAC address register
    mov dx, VGA_PAL_INDEX
    mov al, 0
    out dx, al

    mov dx, VGA_PAL_DATA
.palette_loop:
    cmp ecx, PALETTE_ENTRIES
    jge .palette_done

    ; Write R, G, B for this palette entry
    lodsb                       ; R
    out dx, al
    lodsb                       ; G
    out dx, al
    lodsb                       ; B
    out dx, al

    inc ecx
    jmp .palette_loop

.palette_done:
    pop esi
    pop edx
    pop ecx
    pop eax
    ret

; =============================================================================
; render_clear_buffer - Fill back buffer with sky blue color (index 0x3B)
; =============================================================================
render_clear_buffer:
    push eax
    push ecx
    push edi

    mov edi, BACK_BUFFER
    mov al, SKY_BLUE_COLOR
    ; Build a dword of 4 copies of the sky color for fast fill
    mov ah, al
    mov ecx, eax
    shl eax, 16
    or eax, ecx                 ; eax = 0x3B3B3B3B
    mov ecx, SCREEN_SIZE / 4    ; 16000 dwords
    rep stosd

    pop edi
    pop ecx
    pop eax
    ret

; =============================================================================
; render_flip_buffer - Copy back buffer to VGA framebuffer
; Uses rep movsd for maximum speed (copies 4 bytes at a time)
; =============================================================================
render_flip_buffer:
    push ecx
    push esi
    push edi

    mov esi, BACK_BUFFER
    mov edi, VGA_FRAMEBUFFER
    mov ecx, SCREEN_SIZE / 4    ; 16000 dwords
    rep movsd

    pop edi
    pop esi
    pop ecx
    ret

; =============================================================================
; render_draw_tile - Draw a 16x16 tile to the back buffer
; Input: eax = tile_id, ebx = screen_x, ecx = screen_y
; Tiles are stored as 256 bytes (16x16) of color indices in tile_graphics
; Color 0 = transparent (skipped)
; Clips tiles partially off-screen
; =============================================================================
render_draw_tile:
    push eax
    push ebx
    push ecx
    push edx
    push esi
    push edi
    push ebp

    ; --- Calculate source address: tile_graphics + tile_id * 256 ---
    mov ebp, eax                ; save tile_id
    shl ebp, 8                  ; tile_id * 256
    add ebp, tile_graphics      ; ebp = pointer to tile pixel data

    ; --- Determine clipping bounds ---
    ; Start row/col in tile, end row/col
    xor edx, edx               ; edx = tile start row (0)

    ; Clip top: if screen_y < 0, skip rows
    test ecx, ecx
    jns .clip_top_done
    neg ecx                     ; ecx = number of rows to skip
    cmp ecx, TILE_SIZE
    jge .tile_done              ; entirely off top
    add edx, ecx               ; start row = skipped rows
    xor ecx, ecx               ; screen_y = 0
.clip_top_done:

    ; Store parameters on stack-frame style using registers
    ; edx = tile_start_row
    ; ecx = screen_y (adjusted)
    ; ebx = screen_x (will be adjusted for left clip)

    ; Check if tile is entirely below screen
    cmp ecx, SCREEN_HEIGHT
    jge .tile_done

    ; Calculate number of rows to draw
    mov eax, TILE_SIZE
    sub eax, edx               ; eax = rows remaining in tile
    ; Clip bottom: ensure screen_y + rows <= SCREEN_HEIGHT
    push ecx                   ; save screen_y
    add ecx, eax               ; ecx = screen_y + rows
    cmp ecx, SCREEN_HEIGHT
    jle .clip_bottom_done
    sub ecx, SCREEN_HEIGHT     ; ecx = overflow
    sub eax, ecx               ; reduce rows to draw
.clip_bottom_done:
    pop ecx                    ; restore screen_y
    test eax, eax
    jle .tile_done
    ; eax = number of rows to draw

    ; Now handle horizontal clipping
    ; ebx = screen_x
    xor edi, edi               ; edi = tile start column (0)

    ; Clip left: if screen_x < 0
    test ebx, ebx
    jns .clip_left_done
    neg ebx
    cmp ebx, TILE_SIZE
    jge .tile_done              ; entirely off left
    mov edi, ebx                ; start col = skipped cols
    xor ebx, ebx               ; screen_x = 0
.clip_left_done:

    ; Check if tile is entirely right of screen
    cmp ebx, SCREEN_WIDTH
    jge .tile_done

    ; Calculate number of columns to draw
    push eax                    ; save row count
    mov eax, TILE_SIZE
    sub eax, edi                ; eax = cols remaining in tile
    ; Clip right
    push ebx
    add ebx, eax               ; screen_x + cols
    cmp ebx, SCREEN_WIDTH
    jle .clip_right_done
    sub ebx, SCREEN_WIDTH
    sub eax, ebx
.clip_right_done:
    pop ebx
    ; eax = number of columns to draw
    test eax, eax
    jle .tile_done_pop

    ; --- Now we have all clipping info ---
    ; Stack: [row_count]
    ; eax = col_count
    ; ebx = dest screen_x
    ; ecx = dest screen_y
    ; edx = tile start_row
    ; edi = tile start_col
    ; ebp = tile data pointer

    ; Save col_count and start_col
    push eax                    ; [esp] = col_count
    push edi                    ; [esp] = start_col, [esp+4] = col_count, [esp+8] = row_count

    ; Calculate initial source offset: start_row * 16 + start_col
    mov esi, edx
    shl esi, 4                  ; start_row * 16
    add esi, edi                ; + start_col
    add esi, ebp                ; esi = tile_data + offset

    ; Calculate initial dest offset in back buffer
    mov edi, ecx
    imul edi, SCREEN_WIDTH      ; screen_y * 320
    add edi, ebx                ; + screen_x
    add edi, BACK_BUFFER        ; edi = back_buffer + offset

    ; Load drawing parameters
    mov ebp, [esp]              ; ebp = start_col (for resetting)
    mov edx, [esp + 4]          ; edx = col_count
    mov ecx, [esp + 8]          ; ecx = row_count

.tile_row_loop:
    push ecx                    ; save row counter
    push esi                    ; save row source start
    push edi                    ; save row dest start
    mov ecx, edx                ; col_count

.tile_col_loop:
    mov al, [esi]               ; get pixel from tile
    test al, al                 ; color 0 = transparent
    jz .tile_skip_pixel
    mov [edi], al               ; write pixel to back buffer
.tile_skip_pixel:
    inc esi
    inc edi
    dec ecx
    jnz .tile_col_loop

    pop edi                     ; restore row dest start
    pop esi                     ; restore row source start
    add esi, TILE_SIZE          ; next tile row (16 bytes per row)
    add edi, SCREEN_WIDTH       ; next screen row (320 bytes per row)
    pop ecx                     ; restore row counter
    dec ecx
    jnz .tile_row_loop

    add esp, 12                 ; clean up: start_col, col_count, row_count

    pop ebp
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop eax
    ret

.tile_done_pop:
    add esp, 4                  ; clean row_count
.tile_done:
    pop ebp
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop eax
    ret

; =============================================================================
; render_draw_sprite - Draw a 16x16 sprite with optional horizontal flip
; Input: eax = sprite_id, ebx = screen_x, ecx = screen_y, edx = flip (1=flip)
; Color 0 = transparent, clips to screen bounds
; =============================================================================
render_draw_sprite:
    push eax
    push ebx
    push ecx
    push edx
    push esi
    push edi
    push ebp

    ; Save flip flag
    push edx                    ; [esp] = flip flag

    ; --- Calculate source address: sprite_graphics + sprite_id * 256 ---
    mov ebp, eax
    shl ebp, 8                  ; sprite_id * 256
    add ebp, sprite_graphics    ; ebp = pointer to sprite pixel data

    ; --- Vertical clipping ---
    xor edx, edx               ; edx = tile start row

    ; Clip top
    test ecx, ecx
    jns .spr_clip_top_done
    neg ecx
    cmp ecx, TILE_SIZE
    jge .spr_done               ; entirely off top
    add edx, ecx
    xor ecx, ecx
.spr_clip_top_done:

    cmp ecx, SCREEN_HEIGHT
    jge .spr_done               ; entirely below screen

    ; Rows to draw
    mov eax, TILE_SIZE
    sub eax, edx
    push ecx
    add ecx, eax
    cmp ecx, SCREEN_HEIGHT
    jle .spr_clip_bot_done
    sub ecx, SCREEN_HEIGHT
    sub eax, ecx
.spr_clip_bot_done:
    pop ecx
    test eax, eax
    jle .spr_done
    ; eax = row count

    ; --- Horizontal clipping ---
    xor edi, edi                ; edi = tile start column
    mov esi, TILE_SIZE          ; esi = number of cols from tile to consider

    ; For flipped sprites, we need to handle clipping differently
    ; but the destination screen clipping is the same

    ; Clip left
    test ebx, ebx
    jns .spr_clip_left_done
    neg ebx
    cmp ebx, TILE_SIZE
    jge .spr_done
    mov edi, ebx                ; start col offset
    sub esi, ebx                ; reduce available cols
    xor ebx, ebx
.spr_clip_left_done:

    cmp ebx, SCREEN_WIDTH
    jge .spr_done

    ; Clip right: ensure screen_x + cols <= SCREEN_WIDTH
    push ebx
    add ebx, esi
    cmp ebx, SCREEN_WIDTH
    jle .spr_clip_right_done
    sub ebx, SCREEN_WIDTH
    sub esi, ebx                ; reduce cols to draw
.spr_clip_right_done:
    pop ebx
    test esi, esi
    jle .spr_done
    ; esi = col_count

    ; --- Setup drawing ---
    ; eax = row_count, esi = col_count
    ; ebx = dest_x, ecx = dest_y
    ; edx = start_row, edi = start_col (left-clip offset)
    ; ebp = sprite data base

    ; Calculate dest in back buffer
    push eax                    ; save row_count
    mov eax, ecx
    imul eax, SCREEN_WIDTH
    add eax, ebx
    add eax, BACK_BUFFER
    mov ecx, eax               ; ecx = dest pointer
    pop eax                     ; restore row_count

    ; Calculate source row start
    ; source = ebp + start_row * 16
    push eax
    mov eax, edx
    shl eax, 4                  ; start_row * 16
    add ebp, eax               ; ebp now points to first row to draw
    pop eax

    ; Check flip flag: [esp] still has it
    mov edx, [esp]              ; flip flag

    ; --- Main sprite drawing loop ---
    ; eax = rows remaining
    ; ecx = dest pointer (back buffer)
    ; ebp = source row pointer
    ; esi = col_count
    ; edi = start_col offset
    ; edx = flip

.spr_row_loop:
    push eax                    ; save row counter
    push ecx                    ; save dest row start
    push ebp                    ; save source row start

    mov eax, esi                ; col counter = col_count

    test edx, edx              ; check flip
    jnz .spr_row_flipped

    ; --- Normal (non-flipped) drawing ---
    ; Source starts at ebp + start_col
    push esi
    mov esi, ebp
    add esi, edi                ; esi = source + start_col
.spr_norm_col:
    mov bl, [esi]
    test bl, bl
    jz .spr_norm_skip
    mov [ecx], bl
.spr_norm_skip:
    inc esi
    inc ecx
    dec eax
    jnz .spr_norm_col
    pop esi
    jmp .spr_row_next

.spr_row_flipped:
    ; --- Flipped drawing ---
    ; When flipped, we read from the right side of the tile
    ; Source col for leftmost dest pixel = (15 - start_col)
    ; and we decrement source for each dest pixel
    push esi
    mov esi, ebp
    add esi, TILE_SIZE - 1      ; point to rightmost pixel in row
    sub esi, edi                ; adjust for left-clip offset
.spr_flip_col:
    mov bl, [esi]
    test bl, bl
    jz .spr_flip_skip
    mov [ecx], bl
.spr_flip_skip:
    dec esi                     ; move left in source
    inc ecx                     ; move right in dest
    dec eax
    jnz .spr_flip_col
    pop esi

.spr_row_next:
    pop ebp                     ; restore source row start
    pop ecx                     ; restore dest row start
    pop eax                     ; restore row counter

    add ebp, TILE_SIZE          ; next source row
    add ecx, SCREEN_WIDTH       ; next dest row
    dec eax
    jnz .spr_row_loop

.spr_done:
    add esp, 4                  ; clean flip flag from stack
    pop ebp
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop eax
    ret

; =============================================================================
; render_draw_char - Draw an 8x8 bitmap character
; Input: al = ASCII character, ebx = x, ecx = y, dl = color
; Uses font_data bitmap font (8 bytes per char, 1 bit per pixel per row)
; =============================================================================
render_draw_char:
    push eax
    push ebx
    push ecx
    push edx
    push esi
    push edi

    ; --- Bounds check: skip if entirely off-screen ---
    cmp ebx, SCREEN_WIDTH
    jge .char_done
    cmp ecx, SCREEN_HEIGHT
    jge .char_done
    ; Check if entirely off left/top (char is 8 pixels)
    mov edi, ebx
    add edi, CHAR_WIDTH
    cmp edi, 0
    jle .char_done
    mov edi, ecx
    add edi, CHAR_HEIGHT
    cmp edi, 0
    jle .char_done

    ; --- Calculate font data pointer ---
    ; font_data starts at ASCII 32 (space)
    movzx eax, al
    sub eax, 32                 ; offset from space character
    js .char_done               ; character below space, skip
    cmp eax, 96                 ; we have 96 chars (32-127 range)
    jge .char_done

    ; Each character is 8 bytes
    shl eax, 3                  ; * 8
    lea esi, [font_data + eax]  ; esi = pointer to 8 bytes of bitmap

    ; --- Calculate back buffer destination ---
    mov eax, ecx
    imul eax, SCREEN_WIDTH      ; y * 320
    add eax, ebx                ; + x
    add eax, BACK_BUFFER
    mov edi, eax                ; edi = dest pointer

    ; dl = color (already set)
    mov ecx, CHAR_HEIGHT        ; 8 rows

.char_row:
    ; Check if this row is on screen (y-wise)
    ; Calculate current screen Y
    mov eax, edi
    sub eax, BACK_BUFFER
    push edx
    xor edx, edx
    push ecx
    mov ecx, SCREEN_WIDTH
    div ecx                     ; eax = screen_y of this row
    pop ecx
    pop edx

    cmp eax, SCREEN_HEIGHT
    jge .char_next_row
    test eax, eax
    js .char_next_row

    mov al, [esi]               ; get bitmap byte for this row
    push ebx                    ; save original x
    push ecx                    ; save row counter
    mov ecx, 8                  ; 8 pixels per row
    push edi                    ; save row start

.char_col:
    ; Check horizontal bounds
    ; Current screen X = original ebx + (8 - ecx)
    mov ah, 8
    sub ah, cl
    movzx eax, ah               ; eax is not needed, reuse
    add eax, [esp + 8]          ; add original x (saved ebx)
    cmp eax, 0
    jl .char_skip_col
    cmp eax, SCREEN_WIDTH
    jge .char_skip_col

    ; Check if bit is set (MSB first)
    mov al, [esi]               ; reload bitmap byte
    mov ah, cl
    dec ah                      ; bit position (7 down to 0)
    push ecx
    mov cl, ah
    shr al, cl                  ; shift bit to position 0
    pop ecx
    test al, 1
    jz .char_skip_col
    mov [edi], dl               ; write pixel with color
.char_skip_col:
    inc edi
    dec ecx
    jnz .char_col

    pop edi                     ; restore row start
    pop ecx                     ; restore row counter
    pop ebx                     ; restore original x
    jmp .char_advance_row

.char_next_row:
.char_advance_row:
    inc esi                     ; next font byte
    add edi, SCREEN_WIDTH       ; next screen row
    dec ecx
    jnz .char_row

.char_done:
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop eax
    ret

; =============================================================================
; render_draw_string - Draw a null-terminated string
; Input: esi = string pointer, ebx = x, ecx = y, dl = color
; Characters are 8 pixels wide
; =============================================================================
render_draw_string:
    push eax
    push ebx
    push esi

.str_loop:
    mov al, [esi]               ; get next character
    test al, al                 ; null terminator?
    jz .str_done

    ; Draw this character
    push ebx
    push ecx
    push edx
    push esi
    call render_draw_char
    pop esi
    pop edx
    pop ecx
    pop ebx

    add ebx, CHAR_WIDTH         ; advance x by 8 pixels
    inc esi                     ; next character
    jmp .str_loop

.str_done:
    pop esi
    pop ebx
    pop eax
    ret

; =============================================================================
; render_draw_number - Draw an unsigned integer as decimal string
; Input: eax = number, ebx = x, ecx = y, dl = color
; =============================================================================
render_draw_number:
    push eax
    push ebx
    push ecx
    push edx
    push esi
    push ebp

    ; Convert number to string in a local buffer (on stack)
    ; We'll push digits in reverse, then draw them
    mov ebp, esp                ; save stack pointer
    sub esp, 16                 ; reserve 16 bytes for digit buffer

    mov esi, ebp                ; esi will track end of string
    mov byte [esi - 1], 0       ; null terminator
    dec esi

    ; Handle zero specially
    test eax, eax
    jnz .num_convert_loop
    dec esi
    mov byte [esi], '0'
    jmp .num_draw

.num_convert_loop:
    test eax, eax
    jz .num_draw
    push edx                    ; save color
    xor edx, edx
    push ebx
    mov ebx, 10
    div ebx                     ; eax = quotient, edx = remainder
    pop ebx
    add dl, '0'                 ; convert to ASCII
    dec esi
    mov [esi], dl
    pop edx                     ; restore color
    jmp .num_convert_loop

.num_draw:
    ; esi points to the string to draw
    push edx                    ; save color
    push esi                    ; save string pointer
    ; Call render_draw_string(esi=string, ebx=x, ecx=y, dl=color)
    pop esi
    pop edx
    call render_draw_string

    mov esp, ebp                ; restore stack

    pop ebp
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop eax
    ret

; =============================================================================
; render_fill_rect - Fill a solid rectangle in the back buffer
; Input: eax = x, ebx = y, ecx = width, edx = height
;        color is passed on stack: [esp+4] after return address
;        (caller pushes color byte, then calls render_fill_rect)
; =============================================================================
render_fill_rect:
    push ebp
    mov ebp, esp
    push eax
    push ebx
    push ecx
    push edx
    push esi
    push edi

    ; Get color from stack (pushed by caller before call)
    ; [ebp] = saved ebp, [ebp+4] = return addr, [ebp+8] = color
    movzx esi, byte [ebp + 8]  ; esi = color

    ; --- Clip rectangle to screen ---
    ; eax = x, ebx = y, ecx = width, edx = height

    ; Clip left
    test eax, eax
    jns .rect_clip_left_done
    add ecx, eax                ; reduce width by negative x
    xor eax, eax                ; x = 0
.rect_clip_left_done:

    ; Clip top
    test ebx, ebx
    jns .rect_clip_top_done
    add edx, ebx                ; reduce height by negative y
    xor ebx, ebx                ; y = 0
.rect_clip_top_done:

    ; Check if anything to draw
    test ecx, ecx
    jle .rect_done
    test edx, edx
    jle .rect_done

    ; Clip right
    push eax
    add eax, ecx
    cmp eax, SCREEN_WIDTH
    jle .rect_clip_right_done
    sub eax, SCREEN_WIDTH
    sub ecx, eax
.rect_clip_right_done:
    pop eax

    ; Clip bottom
    push ebx
    add ebx, edx
    cmp ebx, SCREEN_HEIGHT
    jle .rect_clip_bot_done
    sub ebx, SCREEN_HEIGHT
    sub edx, ebx
.rect_clip_bot_done:
    pop ebx

    ; Final check
    test ecx, ecx
    jle .rect_done
    test edx, edx
    jle .rect_done

    ; --- Calculate dest pointer ---
    push edx                    ; save height
    mov edi, ebx
    imul edi, SCREEN_WIDTH
    add edi, eax
    add edi, BACK_BUFFER        ; edi = dest start

    ; Prepare fill value
    mov eax, esi                ; color in al
    pop edx                     ; height (row count)

    ; ecx = width
.rect_row:
    push edi                    ; save row start
    push ecx                    ; save width

    ; Use rep stosb for the row
    rep stosb

    pop ecx                     ; restore width
    pop edi                     ; restore row start
    add edi, SCREEN_WIDTH       ; next row
    dec edx
    jnz .rect_row

.rect_done:
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop eax
    pop ebp
    ret 4                       ; clean color parameter from stack


; =============================================================================
; DATA SECTION - Palette, Font, and Graphics Data
; =============================================================================

; --- Mario-style VGA Palette -------------------------------------------------
; Format: R, G, B (6-bit values, 0-63 each)
; We define 64 palette entries covering all needed game colors


; =============================================================================
; Bitmap Font Data - 8x8 pixel characters
; Covers ASCII 32 (space) through ASCII 127
; 8 bytes per character, MSB is leftmost pixel
; =============================================================================
