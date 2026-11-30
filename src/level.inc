; level.inc - Level access functions

; =============================================================================
; level.asm - Level Data for Mario-style Platformer
; =============================================================================
; %included from kernel.asm - 32-bit protected mode NASM code
; Defines the tile map, tile constants, helper functions, and enemy spawns.
; =============================================================================

; --- Tile ID Constants ---

; --- Level Dimensions ---
; TILE_SIZE is defined in render.asm

; =============================================================================
; get_tile - Read a tile from the level map
; Input:  eax = tile_x, ebx = tile_y
; Output: al  = tile ID (0 / SKY if out of bounds)
; Clobbers: edx (preserved below), flags
; =============================================================================
get_tile:
    push edx

    ; --- Bounds check ---
    cmp eax, LEVEL_WIDTH
    jae .out_of_bounds
    cmp ebx, LEVEL_HEIGHT
    jae .out_of_bounds

    ; --- Compute offset = tile_y * LEVEL_WIDTH + tile_x ---
    push eax                    ; save tile_x
    mov edx, ebx               ; edx = tile_y
    imul edx, LEVEL_WIDTH       ; edx = tile_y * LEVEL_WIDTH
    add edx, eax               ; edx = tile_y * LEVEL_WIDTH + tile_x
    ; (pop tile_x off stack but we no longer need it)
    pop eax

    movzx eax, byte [level_data + edx]
    pop edx
    ret

.out_of_bounds:
    xor eax, eax               ; return 0 (sky)
    pop edx
    ret

; =============================================================================
; set_tile - Write a tile into the level map
; Input:  eax = tile_x, ebx = tile_y, cl = new tile ID
; Clobbers: edx (preserved below), flags
; =============================================================================
set_tile:
    push edx

    ; --- Bounds check ---
    cmp eax, LEVEL_WIDTH
    jae .set_oob
    cmp ebx, LEVEL_HEIGHT
    jae .set_oob

    ; --- Compute offset = tile_y * LEVEL_WIDTH + tile_x ---
    mov edx, ebx
    imul edx, LEVEL_WIDTH
    add edx, eax
    mov [level_data + edx], cl

.set_oob:
    pop edx
    ret


; =============================================================================
; LEVEL DATA  (200 columns x 13 rows, stored row-major)
; =============================================================================
;
; Layout overview (column ranges are approximate):
;   0-9     Starting area: flat ground, coins, 1 question block
;  10-29    First pipe (3 tall), bricks + question blocks above
;  30-49    First gap (3 wide), coins across, raised platforms
;  50-69    Tall pipe (4 tall), brick platform with coins
;  70-89    Second gap (4 wide), coins in arc
;  90-119   Question-block cluster, pipe, elevated brick pathway
; 120-149   Staircase section (ascending hard blocks)
; 150-169   Final challenges: gaps, enemies
; 170-199   Descending stairs, flag pole at column 195
; =============================================================================

