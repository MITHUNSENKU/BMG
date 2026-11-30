# Bare Metal Mario

A complete Super Mario Bros-style platformer that runs directly on x86 hardware — **no operating system or hard drive needed!** Designed to boot straight from a USB pendrive or floppy/disk image as a standalone tile OS.

## Features

- **True bare metal** — boots directly via BIOS from a USB pendrive (USB-HDD or USB-FDD) or disk image, with no OS or HDD required
- **VGA Mode 13h graphics** — 320x200 resolution, 256-color custom palette, retro 16x16 pixel art
- **Full platformer gameplay:**
  - 200-tile side-scrolling level with pipes, gaps, stairs, bricks, coins, and question blocks
  - Sub-pixel movement physics, gravity, acceleration, and tile collision
  - Goomba and Koopa patrol enemies (stomp from above for points)
  - Question blocks (bump from below for coins) and 100-coin 1-UPs
  - Flagpole goal and win celebration screen
  - Score, lives, coin counter HUD, and clean respawn/restart flow
- **PC Speaker sound effects** — jump, two-tone coin, stomp, block bump, 1-UP, and death sounds
- **60 FPS hardware-timed loop** — PIT Channel 0 IRQ0 timing + IRQ1 PS/2 keyboard input
- **Double-buffered rendering** — offscreen buffer at `0x100000` copied cleanly to VGA `0xA0000`

## Controls

| Key | Action |
|-----|--------|
| `←` / `→` or `A` / `D` | Move left / right |
| `Space` / `↑` / `W` | Jump |
| `Enter` | Start game / Restart after Win or Game Over |
| `ESC` | Halt game cleanly (stops sound) |

## Building & Running

### Requirements
- **NASM** assembler (`nasm.exe` in PATH or `%LOCALAPPDATA%\bin\NASM\`)
- **QEMU** x86 emulator (`qemu-system-i386.exe` in PATH or `%LOCALAPPDATA%\bin\qemu\`) for PC testing

### Build & Test in QEMU
```batch
build.bat        # Assembles boot.bin + kernel.bin into build\baremetal_mario.img
run.bat          # Boots build\baremetal_mario.img in QEMU with PC speaker audio
```

## Booting from a USB Pendrive (No HDD Needed)

See the full step-by-step USB installation, BIOS/CSM setup, troubleshooting, and drive-restore guide in [README_USB.md](README_USB.md).

Quick summary:

1. Write [build/baremetal_mario.img](build/baremetal_mario.img) to a USB pendrive using **Rufus (DD Image mode)**, **Win32DiskImager**, or `dd` (do not copy-paste it as a file).
2. Boot from the pendrive on an x86 PC with **Legacy / CSM Boot** enabled in BIOS (no HDD/SSD needed).

## Architecture

```
src/
├── boot.asm       → Stage 1 bootloader (512 bytes: hybrid BPB+MBR, LBA/CHS loader -> 0x8000)
├── kernel.asm     → Stage 2: VGA 13h, A20 gate, GDT, 32-bit PM, PIC, IDT, 60Hz PIT, game data
├── game.inc       → Main loop, title/play/dead/win/gameover/halt states, enemy AI, HUD
├── render.inc     → Back buffer at 0x100000, palette setup, clipped tiles/sprites, 8x8 font
├── physics.inc    → Sub-pixel movement, gravity, 4-direction tile collision, coins, enemy stomp
├── sound.inc      → PIT Channel 2 PC speaker synthesizer + queued SFX
├── level.inc      → Bounds-checked tile getters/setters
├── sprites.inc    → 16 tiles + 11 Mario/Goomba/Koopa 16x16 sprites
├── palette.inc    → 64-entry custom VGA DAC palette
├── font.inc       → 8x8 bitmap ASCII font (ASCII 32–127)
└── levelmap.inc   → 200x13 level layout, 12 enemy spawns, backup buffer for restart
```

## Memory Map

| Address | Purpose |
|---------|---------|
| `0x07C00` | Stage 1 Bootloader (512 bytes) |
| `0x08000` | Stage 2 Kernel + Game Code & Data (~21.8 KB loaded) |
| `0x90000` | Protected Mode Stack |
| `0xA0000` | VGA Mode 13h Linear Framebuffer (320×200×1 byte) |
| `0x100000` | Double-Buffer Back Buffer (64 KB) |

## License

This project is open source under the [MIT License](LICENSE).
