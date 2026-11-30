; game.inc - Game logic code (data in kernel.asm)
; Auto-extracted from game.asm

; =============================================================================
; BARE METAL MARIO - Game Logic (game.asm)
; Main game loop, state machine, title screen, HUD, enemy AI
; Included by kernel.asm - do NOT use ORG or BITS directives
; =============================================================================


; =============================================================================
; game_main - Entry point from kernel
; =============================================================================
game_main:
    cld
    call setup_palette
    call save_original_level
    mov byte [game_state], 0

.main_loop:
    mov eax, [tick_count]
    mov [last_tick], eax
.wait_frame:
    hlt
    mov eax, [tick_count]
    cmp eax, [last_tick]
    je .wait_frame

    movzx eax, byte [game_state]
    cmp eax, 0
    je .do_title
    cmp eax, 1
    je .do_playing
    cmp eax, 2
    je .do_dead
    cmp eax, 3
    je .do_win
    cmp eax, 4
    je .do_gameover
    jmp .main_loop

; ---- TITLE SCREEN ----
.do_title:
    call render_clear_buffer

    ; Decorative clouds & coins on title screen
    mov eax, TILE_CLOUD
    mov ebx, 32
    mov ecx, 20
    call render_draw_tile
    mov eax, TILE_CLOUD
    mov ebx, 48
    mov ecx, 20
    call render_draw_tile
    mov eax, TILE_CLOUD
    mov ebx, 240
    mov ecx, 24
    call render_draw_tile

    ; Title text
    mov esi, str_title
    mov ebx, 96
    mov ecx, 38
    mov dl, 4
    call render_draw_string

    mov esi, str_subtitle
    mov ebx, 72
    mov ecx, 54
    mov dl, 1
    call render_draw_string

    ; Blinking prompt
    mov eax, [tick_count]
    test eax, 32
    jnz .title_no_blink
    mov esi, str_press_enter
    mov ebx, 80
    mov ecx, 82
    mov dl, 14
    call render_draw_string
.title_no_blink:

    ; Controls hint (well above decorative coin/block)
    mov esi, str_controls
    mov ebx, 44
    mov ecx, 102
    mov dl, 1
    call render_draw_string

    ; Decorative bushes, pipe, Mario, and Goomba on ground
    mov eax, TILE_BUSH
    mov ebx, 24
    mov ecx, 168
    call render_draw_tile
    mov eax, TILE_PIPE_TL
    mov ebx, 256
    mov ecx, 168
    call render_draw_tile
    mov eax, TILE_PIPE_TR
    mov ebx, 272
    mov ecx, 168
    call render_draw_tile

    mov eax, 5                      ; Mario idle sprite
    mov ebx, 88
    mov ecx, 168
    xor edx, edx
    call render_draw_sprite

    mov eax, TILE_QUESTION
    mov ebx, 128
    mov ecx, 144
    call render_draw_tile
    mov eax, TILE_COIN
    mov ebx, 128
    mov ecx, 126
    call render_draw_tile

    mov eax, 7                      ; Goomba sprite
    mov ebx, 208
    mov ecx, 168
    xor edx, edx
    call render_draw_sprite

    ; Ground decoration
    xor ebx, ebx
.title_gnd:
    mov eax, 1
    mov ecx, 184
    call render_draw_tile
    add ebx, 16
    cmp ebx, 320
    jl .title_gnd

    call render_flip_buffer

    cmp byte [key_state + KEY_ESC], 1
    je .halt_game

    cmp byte [key_state + KEY_ENTER], 1
    jne .main_loop
    call game_init
    mov byte [game_state], 1
.wait_rel:
    cmp byte [key_state + KEY_ENTER], 0
    jne .wait_rel
    jmp .main_loop

; ---- PLAYING ----
.do_playing:
    call physics_update_player
    call update_player_animation
    call update_enemies
    call physics_check_enemy_collision
    call sound_update

    cmp byte [player_alive], 0
    je .go_dead

    call check_win_condition

    call render_clear_buffer
    call render_level
    call render_enemies
    call render_player
    call render_hud
    call render_flip_buffer

    cmp byte [key_state + KEY_ESC], 1
    je .halt_game
    jmp .main_loop

.go_dead:
    call sfx_die
    mov byte [game_state], 2
    mov dword [death_timer], 0
    jmp .main_loop

; ---- DEAD ----
.do_dead:
    inc dword [death_timer]
    call render_clear_buffer
    call render_level
    call render_enemies

    ; Dead mario animation
    mov ebx, [player_x]
    sub ebx, [camera_x]
    mov ecx, [player_y]
    mov eax, [death_timer]
    cmp eax, 30
    jge .death_fall
    sub ecx, eax
    jmp .draw_dead
.death_fall:
    sub eax, 30
    add ecx, eax
.draw_dead:
    mov eax, 6
    xor edx, edx
    call render_draw_sprite

    call render_hud
    call render_flip_buffer
    call sound_update

    cmp byte [key_state + KEY_ESC], 1
    je .halt_game

    cmp dword [death_timer], 120
    jl .main_loop

    cmp byte [lives], 0
    je .to_gameover
    dec byte [lives]
    jz .to_gameover
    call game_respawn
    mov byte [game_state], 1
    jmp .main_loop
.to_gameover:
    mov byte [game_state], 4
    jmp .main_loop

; ---- WIN ----
.do_win:
    inc dword [win_timer]

    ; Gently slide Mario down the flagpole to ground level (Y=160)
    mov byte [player_frame], 5
    cmp dword [player_y], 160
    jge .win_on_ground
    add dword [player_y], 2
    cmp dword [player_y], 160
    jle .win_on_ground
    mov dword [player_y], 160
.win_on_ground:

    call render_clear_buffer
    call render_level
    call render_player

    mov esi, str_you_win
    mov ebx, 128
    mov ecx, 70
    mov dl, 14
    call render_draw_string

    mov esi, str_score
    mov ebx, 108
    mov ecx, 100
    mov dl, 1
    call render_draw_string
    mov eax, [score]
    mov ebx, 160
    mov ecx, 100
    mov dl, 1
    call render_draw_number

    call render_hud

    cmp dword [win_timer], 120
    jl .win_no_prompt
    mov eax, [tick_count]
    test eax, 32
    jnz .win_no_prompt
    mov esi, str_press_r
    mov ebx, 72
    mov ecx, 140
    mov dl, 14
    call render_draw_string
.win_no_prompt:

    call render_flip_buffer
    call sound_update

    cmp byte [key_state + KEY_ESC], 1
    je .halt_game

    cmp dword [win_timer], 120
    jl .main_loop

    cmp byte [key_state + KEY_ENTER], 1
    jne .main_loop
    call game_init
    mov byte [game_state], 1
.wait_win_rel:
    cmp byte [key_state + KEY_ENTER], 0
    jne .wait_win_rel
    jmp .main_loop

; ---- GAME OVER ----
.do_gameover:
    call render_clear_buffer

    mov esi, str_game_over
    mov ebx, 124
    mov ecx, 70
    mov dl, 4
    call render_draw_string

    mov esi, str_score
    mov ebx, 108
    mov ecx, 100
    mov dl, 1
    call render_draw_string
    mov eax, [score]
    mov ebx, 160
    mov ecx, 100
    mov dl, 1
    call render_draw_number

    mov eax, [tick_count]
    test eax, 32
    jnz .go_no_blink
    mov esi, str_press_r
    mov ebx, 72
    mov ecx, 140
    mov dl, 14
    call render_draw_string
.go_no_blink:
    call render_flip_buffer
    call sound_update

    cmp byte [key_state + KEY_ESC], 1
    je .halt_game

    cmp byte [key_state + KEY_ENTER], 1
    jne .main_loop
    call game_init
    mov byte [game_state], 1
.wait_go_rel:
    cmp byte [key_state + KEY_ENTER], 0
    jne .wait_go_rel
    jmp .main_loop

.halt_game:
    call sound_stop
    call render_clear_buffer
    mov eax, 0
    mov ebx, 84
    mov ecx, 320
    mov edx, 32
    push dword 22
    call render_fill_rect
    mov esi, str_halted
    mov ebx, 36
    mov ecx, 96
    mov dl, 1
    call render_draw_string
    call render_flip_buffer
    cli
    hlt
    jmp .halt_game

; =============================================================================
; game_init
; =============================================================================
game_init:
    pushad
    call sound_stop
    mov dword [player_x], 48
    mov dword [player_y], 160
    mov dword [player_sub_x], 0
    mov dword [player_sub_y], 0
    mov dword [player_vx], 0
    mov dword [player_vy], 0
    mov byte [player_dir], 0
    mov byte [player_on_ground], 0
    mov byte [player_frame], 5
    mov byte [player_alive], 1
    mov dword [camera_x], 0
    mov dword [score], 0
    mov byte [lives], 3
    mov byte [coins], 0
    mov dword [death_timer], 0
    mov dword [win_timer], 0
    call reload_level
    call spawn_enemies
    popad
    ret

; =============================================================================
; game_respawn
; =============================================================================
game_respawn:
    pushad
    call sound_stop
    mov dword [player_x], 48
    mov dword [player_y], 160
    mov dword [player_sub_x], 0
    mov dword [player_sub_y], 0
    mov dword [player_vx], 0
    mov dword [player_vy], 0
    mov byte [player_dir], 0
    mov byte [player_on_ground], 0
    mov byte [player_frame], 5
    mov byte [player_alive], 1
    mov dword [camera_x], 0
    mov dword [death_timer], 0
    call spawn_enemies
    popad
    ret

; =============================================================================
; save_original_level - Save pristine level map once on boot
; =============================================================================
save_original_level:
    pushad
    mov esi, level_data
    mov edi, level_data_original
    mov ecx, LEVEL_WIDTH * LEVEL_HEIGHT
    rep movsb
    popad
    ret

; =============================================================================
; reload_level - Restore pristine level map on restart
; =============================================================================
reload_level:
    pushad
    mov esi, level_data_original
    mov edi, level_data
    mov ecx, LEVEL_WIDTH * LEVEL_HEIGHT
    rep movsb
    popad
    ret

; =============================================================================
; spawn_enemies
; =============================================================================
spawn_enemies:
    pushad
    ; Clear all
    xor eax, eax
    mov edi, enemy_type
    mov ecx, MAX_ENEMIES
    rep stosb
    mov edi, enemy_alive
    mov ecx, MAX_ENEMIES
    rep stosb

    mov esi, enemy_spawn_data
    xor ecx, ecx
.sp_loop:
    cmp ecx, MAX_ENEMIES
    jge .sp_done
    movzx eax, byte [esi + 4]
    test eax, eax
    jz .sp_done

    mov [enemy_type + ecx], al
    mov byte [enemy_alive + ecx], 1
    mov byte [enemy_dir + ecx], 0
    mov byte [enemy_frame + ecx], 0

    movzx eax, word [esi]
    shl eax, 4
    mov [enemy_x + ecx * 4], eax
    movzx eax, word [esi + 2]
    shl eax, 4
    mov [enemy_y + ecx * 4], eax

    add esi, 5
    inc ecx
    jmp .sp_loop
.sp_done:
    popad
    ret

; =============================================================================
; update_enemies - simple patrol AI
; =============================================================================
update_enemies:
    pushad
    xor ecx, ecx
.ue_loop:
    cmp ecx, MAX_ENEMIES
    jge .ue_done
    cmp byte [enemy_alive + ecx], 0
    je .ue_next
    cmp byte [enemy_type + ecx], 0
    je .ue_next

    ; Move every 2nd tick (classic smooth pace)
    test dword [tick_count], 1
    jnz .ue_anim

    cmp byte [enemy_dir + ecx], 0
    jne .ue_left
    inc dword [enemy_x + ecx * 4]
    jmp .ue_wall
.ue_left:
    dec dword [enemy_x + ecx * 4]

.ue_wall:
    ; Check wall ahead
    mov eax, [enemy_x + ecx * 4]
    cmp byte [enemy_dir + ecx], 0
    jne .ue_wl
    add eax, 16
    jmp .ue_wchk
.ue_wl:
    dec eax
.ue_wchk:
    shr eax, 4
    push ecx
    mov ebx, [enemy_y + ecx * 4]
    add ebx, 8
    shr ebx, 4
    call get_tile
    pop ecx
    call physics_check_tile_solid
    jc .ue_reverse

    ; Check ground ahead
    mov eax, [enemy_x + ecx * 4]
    add eax, 8
    cmp byte [enemy_dir + ecx], 0
    jne .ue_el
    add eax, 10
    jmp .ue_echk
.ue_el:
    sub eax, 10
.ue_echk:
    shr eax, 4
    push ecx
    mov ebx, [enemy_y + ecx * 4]
    add ebx, 17
    shr ebx, 4
    call get_tile
    pop ecx
    call physics_check_tile_solid
    jnc .ue_reverse
    jmp .ue_anim

.ue_reverse:
    xor byte [enemy_dir + ecx], 1

.ue_anim:
    mov eax, [tick_count]
    shr eax, 4
    and eax, 1
    mov [enemy_frame + ecx], al

.ue_next:
    inc ecx
    jmp .ue_loop
.ue_done:
    popad
    ret

; =============================================================================
; check_win_condition
; =============================================================================
check_win_condition:
    pushad
    mov eax, [player_x]
    add eax, 8
    shr eax, 4
    cmp eax, 195
    jge .win
    mov ebx, [player_y]
    add ebx, 8
    shr ebx, 4
    call get_tile
    cmp al, 9
    je .win
    cmp al, 10
    je .win
    popad
    ret
.win:
    add dword [score], 5000
    call sfx_1up
    mov byte [game_state], 3
    mov dword [win_timer], 0
    popad
    ret

; =============================================================================
; update_player_animation
; =============================================================================
update_player_animation:
    pushad
    cmp byte [player_on_ground], 0
    je .upa_jump

    mov eax, [player_vx]
    cmp eax, -2
    jl .upa_run
    cmp eax, 2
    jg .upa_run

    ; Idle
    mov byte [player_frame], 5
    mov dword [player_anim_tick], 0
    jmp .upa_done

.upa_run:
    inc dword [player_anim_tick]
    mov eax, [player_anim_tick]
    shr eax, 3
    and eax, 3
    mov [player_frame], al
    jmp .upa_done

.upa_jump:
    mov byte [player_frame], 4

.upa_done:
    popad
    ret

; =============================================================================
; render_level - draw visible tiles
; =============================================================================
render_level:
    pushad

    mov eax, [camera_x]
    shr eax, 4
    mov esi, eax                    ; start tile X

    xor edi, edi                    ; column counter
.rl_col:
    cmp edi, 21
    jge .rl_done

    xor ebp, ebp                   ; row counter
.rl_row:
    cmp ebp, LEVEL_HEIGHT
    jge .rl_ncol

    ; get tile
    lea eax, [esi + edi]
    mov ebx, ebp
    push esi
    push edi
    push ebp
    call get_tile
    test al, al
    jz .rl_skip

    movzx eax, al
    ; screen X
    pop ebp
    pop edi
    pop esi
    push esi
    push edi
    push ebp

    lea ebx, [esi + edi]
    shl ebx, 4
    sub ebx, [camera_x]

    mov ecx, ebp
    shl ecx, 4

    call render_draw_tile

.rl_skip:
    pop ebp
    pop edi
    pop esi
    inc ebp
    jmp .rl_row

.rl_ncol:
    inc edi
    jmp .rl_col

.rl_done:
    popad
    ret

; =============================================================================
; render_player
; =============================================================================
render_player:
    pushad
    cmp byte [player_alive], 0
    je .rp_done

    mov ebx, [player_x]
    sub ebx, [camera_x]
    cmp ebx, -16
    jl .rp_done
    cmp ebx, 320
    jg .rp_done

    mov ecx, [player_y]
    movzx eax, byte [player_frame]
    movzx edx, byte [player_dir]
    call render_draw_sprite

.rp_done:
    popad
    ret

; =============================================================================
; render_enemies
; =============================================================================
render_enemies:
    pushad
    xor ecx, ecx
.re_loop:
    cmp ecx, MAX_ENEMIES
    jge .re_done
    cmp byte [enemy_alive + ecx], 0
    je .re_next
    cmp byte [enemy_type + ecx], 0
    je .re_next

    mov ebx, [enemy_x + ecx * 4]
    sub ebx, [camera_x]
    cmp ebx, -16
    jl .re_next
    cmp ebx, 320
    jg .re_next

    ; Determine sprite
    movzx eax, byte [enemy_type + ecx]
    cmp eax, 1
    je .re_goomba
    cmp eax, 2
    je .re_koopa
    jmp .re_next

.re_goomba:
    movzx eax, byte [enemy_frame + ecx]
    add eax, 7
    jmp .re_draw
.re_koopa:
    movzx eax, byte [enemy_frame + ecx]
    add eax, 9

.re_draw:
    push ecx
    push eax
    mov ebx, [enemy_x + ecx * 4]
    sub ebx, [camera_x]
    movzx edx, byte [enemy_dir + ecx]
    mov ecx, [ecx * 4 + enemy_y]
    pop eax
    call render_draw_sprite
    pop ecx

.re_next:
    inc ecx
    jmp .re_loop
.re_done:
    popad
    ret

; =============================================================================
; render_hud
; =============================================================================
render_hud:
    pushad

    mov esi, str_score
    mov ebx, 4
    mov ecx, 2
    mov dl, 1
    call render_draw_string
    mov eax, [score]
    mov ebx, 52
    mov ecx, 2
    mov dl, 1
    call render_draw_number

    mov esi, str_lives_txt
    mov ebx, 130
    mov ecx, 2
    mov dl, 1
    call render_draw_string
    movzx eax, byte [lives]
    mov ebx, 178
    mov ecx, 2
    mov dl, 1
    call render_draw_number

    mov esi, str_coins_txt
    mov ebx, 230
    mov ecx, 2
    mov dl, 14
    call render_draw_string
    movzx eax, byte [coins]
    mov ebx, 278
    mov ecx, 2
    mov dl, 14
    call render_draw_number

    popad
    ret
