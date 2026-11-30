; palette.inc - VGA palette data

palette_data:
    ; Index 0: transparent / black
    db 0, 0, 0
    ; Index 1: white
    db 63, 63, 63
    ; Index 2: skin tone light (peach)
    db 63, 52, 40
    ; Index 3: skin tone dark (shadow peach)
    db 55, 42, 30
    ; Index 4: mario red (bright)
    db 60, 8, 8
    ; Index 5: mario red (dark/shadow)
    db 44, 4, 4
    ; Index 6: mario brown (hair - light)
    db 40, 22, 8
    ; Index 7: mario brown (hair/shoes - dark)
    db 28, 14, 4
    ; Index 8: overalls blue (bright)
    db 16, 20, 56
    ; Index 9: overalls blue (dark)
    db 10, 14, 40
    ; Index 10: green (bright - pipes, bushes)
    db 8, 52, 8
    ; Index 11: green (dark)
    db 4, 36, 4
    ; Index 12: brown (ground/bricks - light)
    db 48, 28, 12
    ; Index 13: brown (ground/bricks - dark)
    db 36, 20, 8
    ; Index 14: yellow (bright - coins, ? blocks)
    db 63, 60, 8
    ; Index 15: yellow (dark)
    db 56, 48, 4
    ; Index 16: orange (? block detail - bright)
    db 60, 40, 8
    ; Index 17: orange (dark)
    db 48, 28, 4
    ; Index 18: sky blue (light)
    db 24, 40, 63
    ; Index 19: sky blue (medium)
    db 20, 36, 58
    ; Index 20: sky blue (dark)
    db 16, 30, 50
    ; Index 21: dark brown outline
    db 16, 8, 0
    ; Index 22: near-black outline
    db 8, 4, 0
    ; Index 23: gray (stone block - light)
    db 44, 44, 44
    ; Index 24: gray (stone block - dark)
    db 32, 32, 32
    ; Index 25: cloud white
    db 60, 60, 63
    ; Index 26: dark green (pipe outline)
    db 0, 24, 0
    ; Index 27: light green (pipe highlight)
    db 16, 60, 16
    ; Index 28: brick mortar tan
    db 56, 44, 28
    ; Index 29: dark gray
    db 20, 20, 20
    ; Index 30: coin shine (bright yellow-white)
    db 63, 63, 40
    ; Index 31: underground blue-black
    db 4, 4, 16
    ; Indices 32-47: gradient blues for sky/water
    db 28, 44, 63              ; 32
    db 26, 42, 62              ; 33
    db 24, 40, 60              ; 34
    db 22, 38, 58              ; 35
    db 20, 36, 56              ; 36
    db 18, 34, 54              ; 37
    db 16, 32, 52              ; 38
    db 14, 30, 50              ; 39
    db 12, 28, 48              ; 40
    db 10, 26, 46              ; 41
    db 8, 24, 44               ; 42
    db 6, 22, 42               ; 43
    db 4, 20, 40               ; 44
    db 2, 18, 38               ; 45
    db 0, 16, 36               ; 46
    db 0, 14, 32               ; 47
    ; Indices 48-55: gradient browns for terrain
    db 56, 36, 16              ; 48
    db 52, 32, 14              ; 49
    db 48, 28, 12              ; 50
    db 44, 24, 10              ; 51
    db 40, 20, 8               ; 52
    db 36, 16, 6               ; 53
    db 32, 12, 4               ; 54
    db 28, 8, 2                ; 55
    ; Indices 56-58: red gradient (enemies)
    db 63, 16, 16              ; 56
    db 52, 8, 8                ; 57
    db 40, 0, 0                ; 58
    ; Index 59 (0x3B): main sky blue (the clear color)
    db 24, 40, 63
    ; Indices 60-63: extra utility colors
    db 48, 48, 0               ; 60 dark yellow
    db 32, 48, 32              ; 61 light green
    db 48, 32, 48              ; 62 purple (special)
    db 16, 16, 16              ; 63 very dark gray

PALETTE_ENTRIES equ 64
