# Build and installation — RF Toolbox v0.4.0

This firmware targets only the first-generation NanoVNA-F (STM32F103VE). Do not use a root-level H/H4 build or the F V2 build. Preserve the original bootloader, existing calibration areas and a known-good backup image. Do not perform a mass erase, change option bytes or use `update.all`.

## Ubuntu / WSL

```sh
sudo apt update
sudo apt install build-essential gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi python3
```

From the repository root:

```sh
sha256sum -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F test-fonts test-tdr test-filter test-s21 test-usb test-navigation test-rf-restart test-battery
make -C NANOVNA_F prepare-update
```

Output: `NANOVNA_F/build/flash-v0.4.0/update.bin`. The firmware identifies itself on the instrument as `RF Toolbox V0.4.0`.

```sh
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0.elf
stat -c '%s bytes' NANOVNA_F/build/flash-v0.4.0/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-v0.4.0 && sha256sum -c SHA256SUMS.txt)
```

v0.4.0 merges the hardware-tested RC5 PC Link exit recovery and BAT4 battery support, with no additional measurement features. R01 passed the maintainer's physical integration tests. R02 changes only About to omit promotional QR codes and passed its focused physical checks; see [the integrated image record](verification/v040/README.md) for exact size, hash and acceptance status. Use xPack ARM GCC 14.2.1 (20241119) and the default APP_OPT=-Os and GFX_OPT=-Oz for reproducing the stable image. The stock bootloader limit remains 163840 bytes (160 KiB); the linker requires at least 6144 bytes between static data and stack top. Never relax either check to fit a build. The remaining space is reserved for fixes.

Install only the verified `update.bin` using the original NanoVNA-F update-drive procedure documented in [NANOVNA_F/README.md](NANOVNA_F/README.md), if applicable to your hardware; preserve a known-good RC5 or BAT4 image and stable power. Consult the hardware instructions before entering update mode. The final R02 physical release gate passed by maintainer report on 2026-12-30. Distribute exactly the tested binary from the release, without rebuilding.

## Source integrity

`verification/publication-files.sha256` lists all files in the publication snapshot except itself. The native regression tests validate the F1 target; the inherited upstream CI does not establish compatibility with other targets.
