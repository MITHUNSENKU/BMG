; levelmap.inc - Level tile map data and enemy spawns


level_data:

; ----------------------------- ROW  0 (top) ---------------------------------
; Mostly sky; a few clouds for decoration
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 10-14
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 15-19
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 20-24
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 25-29
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 30-34
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 35-39
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 40-44
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 45-49
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 50-54
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 55-59
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 60-64
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 65-69
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 75-79
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 80-84
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 85-89
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 90-94
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 95-99
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;100-104
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;105-109
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;110-114
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;115-119
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;120-124
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;125-129
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;130-134
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;135-139
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;140-144
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;145-149
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;155-159
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;165-169
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;170-174
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;175-179
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;180-184
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;185-189
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;190-194
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;195-199

; ----------------------------- ROW  1 ----------------------------------------
; Clouds scattered decoratively
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_CLOUD,TILE_CLOUD     ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 10-14
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 15-19
    db TILE_CLOUD,TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY       ; 20-24
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 25-29
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 30-34
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 35-39
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 40-44
    db TILE_SKY,  TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY       ; 45-49
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 50-54
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 55-59
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 60-64
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 65-69
    db TILE_SKY,  TILE_CLOUD,TILE_CLOUD,TILE_CLOUD,TILE_SKY       ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 75-79
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 80-84
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 85-89
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 90-94
    db TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY,  TILE_SKY       ; 95-99
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;100-104
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;105-109
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;110-114
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;115-119
    db TILE_CLOUD,TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY       ;120-124
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;125-129
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;130-134
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;135-139
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;140-144
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;145-149
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;155-159
    db TILE_SKY,  TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY       ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;165-169
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;170-174
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;175-179
    db TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY,  TILE_SKY       ;180-184
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;185-189
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;190-194
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;195-199

; ----------------------------- ROW  2 ----------------------------------------
; More clouds at a different offset
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 10-14
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 15-19
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 20-24
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 25-29
    db TILE_SKY,  TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY       ; 30-34
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 35-39
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 40-44
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 45-49
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 50-54
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 55-59
    db TILE_CLOUD,TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY       ; 60-64
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 65-69
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 75-79
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 80-84
    db TILE_SKY,  TILE_SKY,  TILE_CLOUD,TILE_CLOUD,TILE_SKY       ; 85-89
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 90-94
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 95-99
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;100-104
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;105-109
    db TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY,  TILE_SKY       ;110-114
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;115-119
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;120-124
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;125-129
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;130-134
    db TILE_SKY,  TILE_SKY,  TILE_CLOUD,TILE_CLOUD,TILE_CLOUD     ;135-139
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;140-144
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;145-149
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;155-159
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;165-169
    db TILE_CLOUD,TILE_CLOUD,TILE_CLOUD,TILE_SKY,  TILE_SKY       ;170-174
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;175-179
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;180-184
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;185-189
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;190-194
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;195-199

; ----------------------------- ROW  3 ----------------------------------------
; Flag at top of flagpole (col 195), rest is sky
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    times 185 db TILE_SKY                                           ; 10-194
    db TILE_FLAG, TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;195-199

; ----------------------------- ROW  4 ----------------------------------------
; Flagpole continues; rest sky
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    times 185 db TILE_SKY                                           ; 10-194
    db TILE_FLAGPOLE, TILE_SKY, TILE_SKY, TILE_SKY, TILE_SKY      ;195-199

; ----------------------------- ROW  5 ----------------------------------------
; Floating coins + flagpole
; Coins above start area (cols 4-6), coins above gap1 (cols 32-34),
; coin arc above gap2 (cols 74-78 - top of arc), elevated coins (cols 56-59)
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_COIN      ;  0- 4
    db TILE_COIN, TILE_COIN, TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 10-14
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 15-19
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 20-24
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 25-29
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 30-34
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 35-39
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 40-44
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 45-49
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 50-54
    db TILE_SKY,  TILE_COIN, TILE_COIN, TILE_COIN, TILE_COIN      ; 55-59
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 60-64
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 65-69
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 70-74
    db TILE_COIN, TILE_COIN, TILE_COIN, TILE_SKY,  TILE_SKY       ; 75-79
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 80-84
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 85-89
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 90-94
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 95-99
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;100-104
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;105-109
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;110-114
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;115-119
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;120-124
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;125-129
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;130-134
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;135-139
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;140-144
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;145-149
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;155-159
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;165-169
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;170-174
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;175-179
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;180-184
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;185-189
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;190-194
    db TILE_FLAGPOLE, TILE_SKY, TILE_SKY, TILE_SKY, TILE_SKY      ;195-199

; ----------------------------- ROW  6 ----------------------------------------
; Coin arc parts (cols 73,74 and 78,79 = sides of arc for gap2), flagpole
; Coins over gap1 at row6 (cols 32-34)
; Elevated brick platform (cols 100-108) with coins above it at row5 done
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 10-14
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 15-19
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 20-24
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 25-29
    db TILE_SKY,  TILE_SKY,  TILE_COIN, TILE_COIN, TILE_COIN      ; 30-34
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 35-39
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 40-44
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 45-49
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 50-54
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 55-59
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 60-64
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 65-69
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_COIN, TILE_COIN      ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_COIN, TILE_COIN      ; 75-79
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 80-84
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 85-89
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 90-94
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 95-99
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;100-104
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;105-109
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;110-114
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;115-119
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;120-124
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;125-129
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;130-134
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;135-139
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;140-144
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;145-149
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;155-159
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;165-169
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;170-174
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;175-179
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;180-184
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;185-189
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;190-194
    db TILE_FLAGPOLE, TILE_SKY, TILE_SKY, TILE_SKY, TILE_SKY      ;195-199

; ----------------------------- ROW  7 ----------------------------------------
; Question blocks and brick blocks row
; Q-block at col 8 (start area), bricks+Q at cols 20-24, bricks at cols 40-44
; Q-block cluster at cols 93-97, elevated brick pathway cols 100-108
; Flagpole continues
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_QUESTION,TILE_SKY    ;  5- 9
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 10-14
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 15-19
    db TILE_BRICK,TILE_QUESTION,TILE_BRICK,TILE_QUESTION,TILE_BRICK; 20-24
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 25-29
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 30-34
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 35-39
    db TILE_BRICK,TILE_BRICK,TILE_BRICK,TILE_QUESTION,TILE_BRICK   ; 40-44
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 45-49
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 50-54
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 55-59
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 60-64
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 65-69
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 75-79
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 80-84
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 85-89
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_QUESTION,TILE_BRICK  ; 90-94
    db TILE_QUESTION,TILE_BRICK,TILE_QUESTION,TILE_SKY,TILE_SKY   ; 95-99
    db TILE_BRICK,TILE_BRICK,TILE_BRICK,TILE_BRICK,TILE_BRICK     ;100-104
    db TILE_BRICK,TILE_BRICK,TILE_BRICK,TILE_BRICK,TILE_SKY       ;105-109
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;110-114
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;115-119
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;120-124
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;125-129
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;130-134
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;135-139
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;140-144
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;145-149
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;155-159
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;165-169
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;170-174
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;175-179
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;180-184
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;185-189
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;190-194
    db TILE_FLAGPOLE, TILE_SKY, TILE_SKY, TILE_SKY, TILE_SKY      ;195-199

; ----------------------------- ROW  8 ----------------------------------------
; Pipe tops, staircase begins, flagpole
; Pipe1 top at cols 14-15 (3 tall, so top row = row8, body rows 9-10, ground 11-12)
; Pipe2 top at cols 54-55 (4 tall, top = row8, body 9-10, ground 11-12... but that's
;   only 3 body rows + ground. Let's make it start at row 7 for 4-tall? No, we already
;   used row7. Let's just have pipe2 be 4 tiles tall: top at row8, body 9,10 above ground)
; Pipe3 top at cols 112-113
; Staircase starts at col 125: 1-high at col 125
; Descending stairs: col 180 = 8-high ... col 187 = 1-high
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_PIPE_TL   ; 10-14
    db TILE_PIPE_TR,TILE_SKY, TILE_SKY,  TILE_SKY,  TILE_SKY      ; 15-19
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 20-24
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 25-29
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 30-34
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 35-39
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 40-44
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 45-49
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_PIPE_TL   ; 50-54
    db TILE_PIPE_TR,TILE_SKY, TILE_SKY,  TILE_SKY,  TILE_SKY      ; 55-59
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 60-64
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 65-69
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 75-79
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 80-84
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 85-89
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 90-94
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 95-99
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;100-104
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;105-109
    db TILE_SKY,  TILE_SKY,  TILE_PIPE_TL,TILE_PIPE_TR,TILE_SKY   ;110-114
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;115-119
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;120-124
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;125-129
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;130-134
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;135-139
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;140-144
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;145-149
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;155-159
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;165-169
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;170-174
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;175-179
    db TILE_HARD, TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;180-184
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;185-189
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;190-194
    db TILE_FLAGPOLE, TILE_SKY, TILE_SKY, TILE_SKY, TILE_SKY      ;195-199

; ----------------------------- ROW  9 ----------------------------------------
; Pipe bodies, ascending staircase, descending staircase, flagpole
; Pipe1 body at 14-15, Pipe2 body at 54-55, Pipe3 body at 112-113
; Ascending stair: col 125=4high(row9..12 = 4 rows), 126=4, 127..128=3high(row10..12)
; Actually let's build a proper staircase:
;   col 125: starts at row10 (height 1 above ground at row 11)
;   col 126-127: row 10
;   col 128-129: row 9  (height 2)
;   col 130-131: row 9
;   col 132-133: row 8  (height 3) -- already in row 8... we'll handle differently.
; Simpler: ascending staircase at rows 8-10 built up.
; Let me just fill in the staircase at rows 9,10 for the ascending part.
; Ascending: col 128 starts at row10, col 130 at row9, col 132 at row8 (done above)
; Let me keep it simpler: build from bottom up in rows 10, 9, 8
; Descending stairs at col 180+

    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_PIPE_BL   ; 10-14
    db TILE_PIPE_BR,TILE_SKY, TILE_SKY,  TILE_SKY,  TILE_SKY      ; 15-19
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 20-24
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 25-29
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 30-34
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 35-39
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 40-44
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 45-49
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_PIPE_BL   ; 50-54
    db TILE_PIPE_BR,TILE_SKY, TILE_SKY,  TILE_SKY,  TILE_SKY      ; 55-59
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 60-64
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 65-69
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 75-79
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 80-84
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 85-89
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 90-94
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 95-99
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;100-104
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;105-109
    db TILE_SKY,  TILE_SKY,  TILE_PIPE_BL,TILE_PIPE_BR,TILE_SKY   ;110-114
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;115-119
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;120-124
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;125-129
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_SKY,  TILE_SKY       ;130-134
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;135-139
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;140-144
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;145-149
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;155-159
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;165-169
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;170-174
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;175-179
    db TILE_HARD, TILE_HARD, TILE_SKY,  TILE_SKY,  TILE_SKY       ;180-184
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;185-189
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;190-194
    db TILE_FLAGPOLE, TILE_SKY, TILE_SKY, TILE_SKY, TILE_SKY      ;195-199

; ----------------------------- ROW 10 ----------------------------------------
; More pipe bodies, staircase blocks, descending blocks
; Ascending staircase: col 125=1 block high here (row10 only), 126-127=row10,
;   128-129=row10 (they extend to row9 too), 130-132=row10 (extend to 9 and some to 8)
; Let me define the ascending staircase properly:
;   Height 1 (row10 only): cols 125-126
;   Height 2 (row9-10): cols 127-128
;   Height 3 (row8-10): cols 129-130 (row8 above)
;   Height 4 (row7-10): cols 131-132 (rows 7,8,9,10)
;   Height 5 (row6-10): cols 133-134
;   Top platform: cols 135-145 at row6 level
; Actually let me not over-complicate. The ascending part:

    db TILE_SKY,  TILE_BUSH, TILE_BUSH, TILE_SKY,  TILE_SKY       ;  0- 4
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;  5- 9
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_PIPE_BL   ; 10-14
    db TILE_PIPE_BR,TILE_SKY, TILE_SKY,  TILE_SKY,  TILE_SKY      ; 15-19
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 20-24
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_BUSH, TILE_BUSH      ; 25-29
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 30-34
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 35-39
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 40-44
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_BUSH, TILE_BUSH      ; 45-49
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_PIPE_BL   ; 50-54
    db TILE_PIPE_BR,TILE_SKY, TILE_SKY,  TILE_SKY,  TILE_SKY      ; 55-59
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 60-64
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 65-69
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 75-79
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 80-84
    db TILE_BUSH, TILE_BUSH, TILE_SKY,  TILE_SKY,  TILE_SKY       ; 85-89
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 90-94
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ; 95-99
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;100-104
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;105-109
    db TILE_SKY,  TILE_SKY,  TILE_PIPE_BL,TILE_PIPE_BR,TILE_SKY   ;110-114
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;115-119
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;120-124
    ; Ascending staircase: height 1
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD       ;125-129
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD       ;130-134
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD       ;135-139
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD       ;140-144
    db TILE_HARD, TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;145-149
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;155-159
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;165-169
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;170-174
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;175-179
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_SKY,  TILE_SKY       ;180-184
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;185-189
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY       ;190-194
    db TILE_FLAGPOLE, TILE_SKY, TILE_SKY, TILE_SKY, TILE_SKY      ;195-199

; ----------------------------- ROW 11 (ground row 1) -------------------------
; Ground with gaps, pipes on ground, bushes, staircase, flagpole base
; Gap 1: cols 32-34 (3 wide)
; Gap 2: cols 74-77 (4 wide)
; Gap 3: cols 155-157 (3 wide)
; Gap 4: cols 165-168 (4 wide)
; Bushes on ground: cols 2-3, 28-29, 48-49, 85-86
; Flagpole base at 195

    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;  0- 4
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;  5- 9
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 10-14
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 15-19
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 20-24
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 25-29
    db TILE_GROUND,TILE_GROUND,TILE_SKY,  TILE_SKY,  TILE_SKY     ; 30-34
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 35-39
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 40-44
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 45-49
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 50-54
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 55-59
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 60-64
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 65-69
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_SKY   ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_GROUND,TILE_GROUND   ; 75-79
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 80-84
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 85-89
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 90-94
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ; 95-99
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;100-104
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;105-109
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;110-114
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;115-119
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;120-124
    ; Staircase area continues on ground
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD       ;125-129
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD       ;130-134
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD       ;135-139
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD       ;140-144
    db TILE_HARD, TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;145-149
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_GROUND,TILE_GROUND   ;155-159
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_GROUND    ;165-169
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;170-174
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;175-179
    ; Descending staircase
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD, TILE_HARD       ;180-184
    db TILE_HARD, TILE_HARD, TILE_HARD, TILE_GROUND,TILE_GROUND   ;185-189
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;190-194
    db TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND,TILE_GROUND ;195-199

; ----------------------------- ROW 12 (ground row 2 / bottom) ----------------
; Solid dirt everywhere except gaps (same gap positions as row 11)

    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;  0- 4
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;  5- 9
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 10-14
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 15-19
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 20-24
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 25-29
    db TILE_DIRT, TILE_DIRT, TILE_SKY,  TILE_SKY,  TILE_SKY   ; 30-34
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 35-39
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 40-44
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 45-49
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 50-54
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 55-59
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 60-64
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 65-69
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_SKY   ; 70-74
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_DIRT, TILE_DIRT  ; 75-79
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 80-84
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 85-89
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 90-94
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ; 95-99
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;100-104
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;105-109
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;110-114
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;115-119
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;120-124
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;125-129
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;130-134
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;135-139
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;140-144
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;145-149
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;150-154
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_DIRT, TILE_DIRT  ;155-159
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;160-164
    db TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_SKY,  TILE_DIRT  ;165-169
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;170-174
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;175-179
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;180-184
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;185-189
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;190-194
    db TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT, TILE_DIRT  ;195-199


; =============================================================================
; ENEMY SPAWN DATA
; =============================================================================
; Each record: x_tile (word), y_tile (word), type (byte)
;   Type 1 = Goomba (walks on ground)
;   Type 2 = Koopa  (walks on platforms)
;   Terminated by type=0 sentinel
; =============================================================================

NUM_ENEMY_SPAWNS equ 12

enemy_spawn_data:
    ; --- Starting / early area Goombas ---
    dw  10, 10                  ; x=10,  y=10 (on ground)
    db  1                       ; Goomba

    dw  18, 10                  ; x=18,  y=10
    db  1                       ; Goomba

    ; --- After first gap, Goomba pair ---
    dw  38, 10                  ; x=38,  y=10
    db  1                       ; Goomba

    dw  42, 10                  ; x=42,  y=10
    db  1                       ; Goomba

    ; --- Koopa on elevated brick platform (row 7, cols 100-108) ---
    dw  103, 6                  ; x=103, y=6 (on top of brick row at row7)
    db  2                       ; Koopa

    ; --- Goomba between pipes ---
    dw  60, 10                  ; x=60,  y=10
    db  1                       ; Goomba

    ; --- After second gap ---
    dw  82, 10                  ; x=82,  y=10
    db  1                       ; Goomba

    ; --- Near question block cluster ---
    dw  92, 10                  ; x=92,  y=10
    db  1                       ; Goomba

    ; --- On staircase platform ---
    dw  135, 9                  ; x=135, y=9 (on hard block stair)
    db  2                       ; Koopa

    ; --- Final challenges area ---
    dw  150, 10                 ; x=150, y=10
    db  1                       ; Goomba

    dw  160, 10                 ; x=160, y=10
    db  1                       ; Goomba

    ; --- Near flag ---
    dw  190, 10                 ; x=190, y=10
    db  1                       ; Goomba

    ; --- Sentinel (terminator) ---
    dw  0, 0
    db  0

; Backup copy buffer for level reset on restart (populated at startup)
level_data_original:
    times (LEVEL_WIDTH * LEVEL_HEIGHT) db 0
