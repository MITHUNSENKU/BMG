; =============================================================================
; physics.inc - Physics Engine for Bare Metal Mario
; Included by kernel.asm - 32-bit protected mode, flat binary
; =============================================================================

GRAVITY         equ 4           ; added to player_vy each frame (1/16 px/frame^2)
MAX_FALL_SPEED  equ 88          ; terminal velocity (1/16 px/frame)
ACCEL           equ 3           ; horizontal acceleration (1/16 px/frame)
MAX_SPEED_X     equ 42          ; max horizontal speed (1/16 px/frame)
FRICTION        equ 2           ; deceleration when no input
JUMP_VELOCITY   equ -96         ; jump vy -> ~72px (4.5 tiles) peak height
STOMP_BOUNCE    equ -64         ; bounce velocity after stomping enemy
CAMERA_LEAD     equ 96          ; player offset from left edge of screen
PLAYER_WIDTH    equ 16
PLAYER_HEIGHT   equ 16
DEATH_Y         equ 212         ; Y coordinate below screen -> pit death
MAX_PLAYER_X    equ (LEVEL_WIDTH * TILE_SIZE - PLAYER_WIDTH)

; =============================================================================
; physics_award_coin - Increment coins, handle 100-coin 1UP, play SFX
; =============================================================================
physics_award_coin:
    push eax
    add dword [score], 100
    inc byte [coins]
    cmp byte [coins], 100
    jb .coin_sfx
    mov byte [coins], 0
    inc byte [lives]
    call sfx_1up
    pop eax
    ret
.coin_sfx:
    call sfx_coin
    pop eax
    ret

; =============================================================================
; physics_collect_coins - Check player hitbox for floating coin tiles (11)
; =============================================================================
physics_collect_coins:
    pushad

    ; Check 4 inner corners: (x+3, y+3), (x+12, y+3), (x+3, y+12), (x+12, y+12)
    mov esi, [player_x]
    mov edi, [player_y]

    ; Point 1: (x+3, y+3)
    lea eax, [esi + 3]
    shr eax, 4
    lea ebx, [edi + 3]
    shr ebx, 4
    call .try_coin

    ; Point 2: (x+12, y+3)
    lea eax, [esi + 12]
    shr eax, 4
    lea ebx, [edi + 3]
    shr ebx, 4
    call .try_coin

    ; Point 3: (x+3, y+12)
    lea eax, [esi + 3]
    shr eax, 4
    lea ebx, [edi + 12]
    shr ebx, 4
    call .try_coin

    ; Point 4: (x+12, y+12)
    lea eax, [esi + 12]
    shr eax, 4
    lea ebx, [edi + 12]
    shr ebx, 4
    call .try_coin

    popad
    ret

.try_coin:
    push eax
    push ebx
    call get_tile
    cmp al, TILE_COIN
    jne .not_coin
    pop ebx
    pop eax
    xor cl, cl                  ; replace coin tile with TILE_SKY (0)
    call set_tile
    call physics_award_coin
    ret
.not_coin:
    pop ebx
    pop eax
    ret

; =============================================================================
; physics_update_player
; =============================================================================
physics_update_player:
    pushad

    ; -----------------------------------------------------------------
    ; 1. APPLY GRAVITY
    ; -----------------------------------------------------------------
    mov eax, [player_vy]
    add eax, GRAVITY
    cmp eax, MAX_FALL_SPEED
    jle .gravity_ok
    mov eax, MAX_FALL_SPEED
.gravity_ok:
    mov [player_vy], eax

    ; -----------------------------------------------------------------
    ; 2. HORIZONTAL INPUT (Arrow keys or A/D)
    ; -----------------------------------------------------------------
    mov al, [key_state + KEY_LEFT]
    or al, [key_state + KEY_A]
    test al, al
    jz .no_left

    mov eax, [player_vx]
    sub eax, ACCEL
    cmp eax, -MAX_SPEED_X
    jge .left_clamp_ok
    mov eax, -MAX_SPEED_X
.left_clamp_ok:
    mov [player_vx], eax
    mov byte [player_dir], 1
    jmp .horiz_done

.no_left:
    mov al, [key_state + KEY_RIGHT]
    or al, [key_state + KEY_D]
    test al, al
    jz .no_right

    mov eax, [player_vx]
    add eax, ACCEL
    cmp eax, MAX_SPEED_X
    jle .right_clamp_ok
    mov eax, MAX_SPEED_X
.right_clamp_ok:
    mov [player_vx], eax
    mov byte [player_dir], 0
    jmp .horiz_done

.no_right:
    mov eax, [player_vx]
    test eax, eax
    jz .horiz_done
    jg .friction_pos
    add eax, FRICTION
    jg .friction_zero
    mov [player_vx], eax
    jmp .horiz_done
.friction_pos:
    sub eax, FRICTION
    jl .friction_zero
    mov [player_vx], eax
    jmp .horiz_done
.friction_zero:
    mov dword [player_vx], 0
    mov dword [player_sub_x], 0

.horiz_done:

    ; -----------------------------------------------------------------
    ; 3. JUMP (SPACE, UP, or W)
    ; -----------------------------------------------------------------
    mov al, [key_state + KEY_SPACE]
    or al, [key_state + KEY_UP]
    or al, [key_state + KEY_W]
    test al, al
    jz .no_jump
    cmp byte [player_on_ground], 0
    je .no_jump

    mov dword [player_vy], JUMP_VELOCITY
    mov dword [player_sub_y], 0
    mov byte [player_on_ground], 0
    call sfx_jump

.no_jump:

    ; -----------------------------------------------------------------
    ; 4. UPDATE HORIZONTAL POSITION (exact sub-pixel) + COLLISION
    ; -----------------------------------------------------------------
    mov eax, [player_sub_x]
    add eax, [player_vx]
    mov edx, eax
    sar edx, 4                  ; edx = exact floor(delta / 16)
    and eax, 15
    mov [player_sub_x], eax

    test edx, edx
    jz .no_horiz_move

    mov ebx, [player_x]
    add ebx, edx
    mov [player_x], ebx

    test edx, edx
    jg .check_right_collision
    jl .check_left_collision
    jmp .no_horiz_move

.check_right_collision:
    mov esi, [player_x]
    add esi, 15
    mov edi, [player_y]
    mov eax, esi
    shr eax, 4

    ; Check top-right (y+2), mid-right (y+8), bot-right (y+14)
    lea ebx, [edi + 2]
    shr ebx, 4
    call get_tile
    call physics_check_tile_solid
    jc .resolve_right

    mov eax, esi
    shr eax, 4
    lea ebx, [edi + 8]
    shr ebx, 4
    call get_tile
    call physics_check_tile_solid
    jc .resolve_right

    mov eax, esi
    shr eax, 4
    lea ebx, [edi + 14]
    shr ebx, 4
    call get_tile
    call physics_check_tile_solid
    jc .resolve_right
    jmp .no_horiz_move

.resolve_right:
    mov eax, esi
    shr eax, 4
    shl eax, 4
    sub eax, PLAYER_WIDTH
    mov [player_x], eax
    mov dword [player_vx], 0
    mov dword [player_sub_x], 0
    jmp .no_horiz_move

.check_left_collision:
    mov esi, [player_x]
    mov edi, [player_y]
    mov eax, esi
    shr eax, 4

    lea ebx, [edi + 2]
    shr ebx, 4
    call get_tile
    call physics_check_tile_solid
    jc .resolve_left

    mov eax, esi
    shr eax, 4
    lea ebx, [edi + 8]
    shr ebx, 4
    call get_tile
    call physics_check_tile_solid
    jc .resolve_left

    mov eax, esi
    shr eax, 4
    lea ebx, [edi + 14]
    shr ebx, 4
    call get_tile
    call physics_check_tile_solid
    jc .resolve_left
    jmp .no_horiz_move

.resolve_left:
    mov eax, esi
    shr eax, 4
    inc eax
    shl eax, 4
    mov [player_x], eax
    mov dword [player_vx], 0
    mov dword [player_sub_x], 0

.no_horiz_move:

    ; -----------------------------------------------------------------
    ; 5. UPDATE VERTICAL POSITION (exact sub-pixel) + COLLISION
    ; -----------------------------------------------------------------
    mov eax, [player_sub_y]
    add eax, [player_vy]
    mov edx, eax
    sar edx, 4                  ; edx = exact vertical pixel delta
    and eax, 15
    mov [player_sub_y], eax

    add [player_y], edx

    cmp dword [player_vy], 0
    jl .check_ceil_collision

    ; Moving down or standing (vy >= 0):
    ; If edx > 0, check bottom pixel (y+15). If edx == 0, probe 1px below feet (y+16).
    mov esi, [player_x]
    mov edi, [player_y]
    test edx, edx
    jg .floor_use_15
    add edi, 16
    jmp .floor_probe
.floor_use_15:
    add edi, 15

.floor_probe:
    mov ebx, edi
    shr ebx, 4
    push ebx                    ; save tile_y

    ; bottom-left (x+2)
    lea eax, [esi + 2]
    shr eax, 4
    call get_tile
    call physics_check_tile_solid
    jc .resolve_floor

    ; bottom-center (x+8)
    lea eax, [esi + 8]
    shr eax, 4
    mov ebx, edi
    shr ebx, 4
    call get_tile
    call physics_check_tile_solid
    jc .resolve_floor

    ; bottom-right (x+13)
    lea eax, [esi + 13]
    shr eax, 4
    mov ebx, edi
    shr ebx, 4
    call get_tile
    call physics_check_tile_solid
    jc .resolve_floor

    pop ebx
    mov byte [player_on_ground], 0
    jmp .no_vert_move

.resolve_floor:
    pop ebx                     ; tile_y of solid floor
    shl ebx, 4
    sub ebx, PLAYER_HEIGHT
    mov [player_y], ebx
    mov dword [player_vy], 0
    mov dword [player_sub_y], 0
    mov byte [player_on_ground], 1
    jmp .no_vert_move

.check_ceil_collision:
    mov byte [player_on_ground], 0
    mov esi, [player_x]
    mov edi, [player_y]
    mov ebx, edi
    shr ebx, 4                  ; tile_y of ceiling

    ; Probe top-center FIRST so hitting center block triggers ? block cleanly,
    ; then top-left, then top-right!
    lea eax, [esi + 8]
    shr eax, 4
    mov ecx, eax                ; ecx = tile_x
    push ecx
    push ebx
    call get_tile
    call physics_check_tile_solid
    jc .resolve_ceil
    pop ebx
    pop ecx

    lea eax, [esi + 2]
    shr eax, 4
    mov ecx, eax
    push ecx
    push ebx
    call get_tile
    call physics_check_tile_solid
    jc .resolve_ceil
    pop ebx
    pop ecx

    lea eax, [esi + 13]
    shr eax, 4
    mov ecx, eax
    push ecx
    push ebx
    call get_tile
    call physics_check_tile_solid
    jc .resolve_ceil
    pop ebx
    pop ecx
    jmp .no_vert_move

.resolve_ceil:
    ; Stack top: [esp]=tile_y, [esp+4]=tile_x, AL=tile_id
    pop ebx                     ; tile_y
    pop eax                     ; tile_x
    push ebx                    ; keep tile_y for alignment

    ; Re-read tile_id cleanly or check? Wait: we still had tile_id in AL before pop?
    ; Pop does not affect AL! Wait: let's check tile at (eax, ebx)
    push eax
    push ebx
    call get_tile
    cmp al, TILE_QUESTION
    pop ebx
    pop eax
    jne .ceil_bump

    ; Question block hit! Replace with TILE_USED_Q (4)
    mov cl, TILE_USED_Q
    call set_tile
    call physics_award_coin
    jmp .ceil_align

.ceil_bump:
    call sfx_bump

.ceil_align:
    pop ebx                     ; tile_y
    inc ebx
    shl ebx, 4
    mov [player_y], ebx
    mov dword [player_vy], 0
    mov dword [player_sub_y], 0

.no_vert_move:

    ; -----------------------------------------------------------------
    ; 6. BOUNDARY CLAMPING, COIN COLLECTION & DEATH CHECK
    ; -----------------------------------------------------------------
    mov eax, [player_x]
    test eax, eax
    jge .x_not_neg
    xor eax, eax
    mov [player_x], eax
    mov dword [player_vx], 0
    mov dword [player_sub_x], 0
.x_not_neg:
    cmp eax, MAX_PLAYER_X
    jle .x_not_over
    mov eax, MAX_PLAYER_X
    mov [player_x], eax
    mov dword [player_vx], 0
    mov dword [player_sub_x], 0
.x_not_over:

    mov eax, [player_y]
    test eax, eax
    jge .y_not_neg
    xor eax, eax
    mov [player_y], eax
    mov dword [player_vy], 0
    mov dword [player_sub_y], 0
.y_not_neg:

    ; Collect any floating coins overlapping Mario
    call physics_collect_coins

    ; Check if fell into pit
    cmp dword [player_y], DEATH_Y
    jl .not_dead
    mov byte [player_alive], 0
.not_dead:

    ; -----------------------------------------------------------------
    ; 7. CAMERA SCROLLING
    ; -----------------------------------------------------------------
    mov eax, [player_x]
    sub eax, CAMERA_LEAD
    test eax, eax
    jge .cam_not_neg
    xor eax, eax
.cam_not_neg:
    mov ecx, (LEVEL_WIDTH * TILE_SIZE - 320)
    cmp eax, ecx
    jle .cam_not_over
    mov eax, ecx
.cam_not_over:
    mov [camera_x], eax

    popad
    ret

; =============================================================================
; physics_check_tile_solid
; Input: AL = tile_id -> CF=1 if solid
; =============================================================================
physics_check_tile_solid:
    cmp al, 1
    je .solid
    cmp al, 2
    je .solid
    cmp al, 3
    je .solid
    cmp al, 4
    je .solid
    cmp al, 5
    je .solid
    cmp al, 6
    je .solid
    cmp al, 7
    je .solid
    cmp al, 8
    je .solid
    cmp al, 14
    je .solid
    cmp al, 15
    je .solid
    clc
    ret
.solid:
    stc
    ret

; =============================================================================
; physics_check_enemy_collision
; Uses parallel arrays: enemy_x[], enemy_y[], enemy_alive[]
; =============================================================================
physics_check_enemy_collision:
    pushad

    cmp byte [player_alive], 0
    je .enemy_check_done

    xor ecx, ecx                ; enemy index 0..MAX_ENEMIES-1

.enemy_loop:
    cmp ecx, MAX_ENEMIES
    jge .enemy_check_done

    cmp byte [enemy_alive + ecx], 0
    je .next_enemy
    cmp byte [enemy_type + ecx], 0
    je .next_enemy

    mov eax, [enemy_x + ecx * 4]
    mov ebx, [enemy_y + ecx * 4]

    ; Slightly inset hitbox (2px) for fair gameplay:
    ; X overlap: player_x + 13 >= enemy_x + 2  (player_x + 11 >= enemy_x)
    ;        AND enemy_x + 13 >= player_x + 2  (enemy_x + 11 >= player_x)
    mov edx, [player_x]
    lea edi, [edx + 11]
    cmp edi, eax
    jl .next_enemy

    lea edi, [eax + 11]
    cmp edi, edx
    jl .next_enemy

    ; Y overlap: player_y + 15 >= enemy_y + 2 (player_y + 13 >= enemy_y)
    ;        AND enemy_y + 15 >= player_y + 2 (enemy_y + 13 >= player_y)
    mov edx, [player_y]
    lea edi, [edx + 13]
    cmp edi, ebx
    jl .next_enemy

    lea edi, [ebx + 13]
    cmp edi, edx
    jl .next_enemy

    ; --- Collision detected! Stomp if falling & Mario is above enemy midpoint ---
    cmp dword [player_vy], 0
    jle .side_collision

    mov edx, [player_y]
    add edx, 6
    cmp edx, ebx
    jg .side_collision

    ; STOMP!
    mov byte [enemy_alive + ecx], 0
    mov dword [player_vy], STOMP_BOUNCE
    mov dword [player_sub_y], 0
    mov byte [player_on_ground], 0
    add dword [score], 200
    call sfx_stomp
    jmp .next_enemy

.side_collision:
    mov byte [player_alive], 0
    jmp .enemy_check_done

.next_enemy:
    inc ecx
    jmp .enemy_loop

.enemy_check_done:
    popad
    ret
