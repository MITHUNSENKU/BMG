# How to Put Bare Metal Mario on a USB Pendrive (No OS / No HDD Needed)

This guide explains how to write `build\baremetal_mario.img` directly onto a USB pendrive and boot it on a real x86 PC without any operating system or hard drive installed.

> ⚠️ **Important:**
> - **Do NOT just copy-paste** `baremetal_mario.img` onto your USB drive as a normal file. A PC's BIOS executes raw boot sectors starting at **Sector 0**, so the image must be flashed in **raw / DD mode**.
> - **All existing files on the USB pendrive will be erased.** Back up any important data from the pendrive first, and double-check that you select the USB drive (never your system hard drive).

---

## Before You Start

1. Download or locate [`build\baremetal_mario.img`](build/baremetal_mario.img) (`1,474,560` bytes / 1.44 MB — included in the repository, or rebuild it from source with `build.bat`).
2. Have any USB pendrive ready (any size works — the game only writes to the first 1.44 MB).

---

## Step 1: Write the Image to Your USB Pendrive

### Option A — Windows (Recommended): Rufus

1. Download **Rufus** from https://rufus.ie/ (the Portable version requires no installation).
2. Plug in your USB pendrive.
3. Open **Rufus**:
   - **Device:** Choose your USB pendrive (check its name and capacity carefully).
   - **Boot selection:** Click **SELECT** and pick `build\baremetal_mario.img`.
   - If Rufus pops up a prompt asking between modes, select **Write in DD Image mode**.
4. Click **START**, confirm the warning that all data on the USB drive will be erased (`OK`), and wait a couple of seconds until Rufus says **READY**.
5. Safely eject your USB pendrive.

> **Note:** After writing, Windows Explorer may say *"You need to format the disk before you can use it"* — **click Cancel!** That happens simply because Bare Metal Mario uses a raw game disk image rather than a standard Windows NTFS/exFAT partition.

---

### Option B — Windows Alternative: Win32 Disk Imager

1. Download **Win32 Disk Imager**.
2. In the **Image File** box, browse to `build\` (switch the file type filter to `*.*`) and select `baremetal_mario.img`.
3. Under **Device**, select your USB drive letter.
4. Click **Write** and confirm.

---

### Option C — Linux / macOS: `dd`

#### On Linux:
1. List your drives and identify your USB device (for example `/dev/sdb`, **not** a numbered partition like `/dev/sdb1`):
   ```bash
   lsblk
   ```
2. Unmount any auto-mounted partitions on that USB device and write the raw image:
   ```bash
   sudo umount /dev/sdX*
   sudo dd if=build/baremetal_mario.img of=/dev/sdX bs=512 conv=fsync status=progress
   sync
   ```
   *(Replace `/dev/sdX` with your actual USB drive device name.)*

#### On macOS:
1. List disks to find your USB drive (for example `/dev/disk2`):
   ```bash
   diskutil list
   ```
2. Unmount, write using `/dev/rdiskN` (raw disk), and eject:
   ```bash
   diskutil unmountDisk /dev/diskN
   sudo dd if=build/baremetal_mario.img of=/dev/rdiskN bs=512
   diskutil eject /dev/diskN
   ```
   *(Replace `diskN` with your actual USB disk number.)*

---

## Step 2: Boot Your PC from the USB Pendrive

1. Plug the USB pendrive into the target x86 PC (works even with **no internal HDD/SSD** attached).
2. Power on or restart the PC and immediately press your computer's **Boot Menu** or **BIOS Setup** key repeatedly:
   - Common **One-Time Boot Menu** keys: `F12` (Dell, Lenovo, Acer, Gigabyte), `F9` (HP), `F8` (ASUS), `F11` (MSI)
   - Common **BIOS Setup** keys: `DEL` or `F2`
3. Select your **USB pendrive** from the Boot Menu.
   - If you see two entries (e.g., `UEFI: SanDisk ...` and `SanDisk ...`), choose the **non-UEFI** entry!

### Required BIOS Setting (for UEFI PCs)

Bare Metal Mario boots using **16-bit Legacy BIOS** (`INT 13h` / `INT 10h` / VGA Mode 13h), not pure UEFI. If your USB drive does not appear or goes straight back to Windows:

1. Enter **BIOS Setup** (`DEL` / `F2`).
2. Look under **Boot** or **Security** settings:
   - Enable **Legacy Boot** / **CSM (Compatibility Support Module)**.
   - If Secure Boot blocks CSM/Legacy mode, disable **Secure Boot** temporarily.
   - Enable **Legacy USB Support** if present.
3. Save and exit (`F10`), then select the Legacy USB pendrive in the Boot Menu.

When booting starts, you will briefly see:
```text
BareMetal Mario..... OK
```
followed immediately by the **Bare Metal Mario** title screen!

---

## Controls

| Key | Action |
|-----|--------|
| `←` / `→` or `A` / `D` | Move left / right |
| `Space` / `↑` or `W` | Jump |
| `Enter` | Start game / Restart after Win or Game Over |
| `ESC` | Halt cleanly (`GAME HALTED - SAFE TO POWER OFF`) |

---

## Troubleshooting

| Issue | Cause & Fix |
|-------|-------------|
| **PC skips USB and boots Windows** | Pure UEFI mode is active without Legacy/CSM, or `UEFI:` entry was picked. Enable **CSM / Legacy Boot** in BIOS and pick the non-UEFI USB entry. |
| **USB does not appear in Boot Menu** | Try a **USB 2.0** port (rear motherboard ports on desktops), make sure **Legacy USB Support** is enabled in BIOS, or re-flash using **Rufus DD mode**. |
| **Stuck on `BareMetal Mario ERR`** | BIOS disk read failed. Re-write `baremetal_mario.img` with Rufus in **DD Image** mode or try a different USB port/stick. |
| **Graphics work, but no sound** | Sound uses the classic motherboard **PC speaker (`0x61` / PIT ch2)**; many modern laptops omit physical PC speakers, while desktop piezo buzzers and QEMU play audio normally. |
| **Need to reboot / exit** | Press `ESC` to halt safely, then power off or press Reset (`Ctrl+Alt+Del` or power button). |

---

## Step 3: How to Restore Your Pendrive to Normal Storage Later

After you're done playing and want to use the USB pendrive for normal files again:

### Easiest & Safest Way (Rufus on Windows)
1. Plug in the USB pendrive and open **Rufus**.
2. Select your USB drive under **Device**.
3. Set **Boot selection** to **Non bootable**.
4. Choose **exFAT** or **FAT32** under **File system**, then click **START**.

### Command Prompt Way (`diskpart` on Windows)
> ⚠️ Double-check the disk number and size in `list disk` before running `clean`!

```batch
diskpart
list disk
select disk X        (replace X with your USB drive number)
clean
create partition primary
format fs=exfat quick
assign
exit
```
