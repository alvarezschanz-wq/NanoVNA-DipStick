# Build and installation — RF Toolbox v0.4.0-RC3

This release targets only the first-generation NanoVNA-F (STM32F103VE). Do not use a root-level H/H4 build or the F V2 build. Preserve the original bootloader, existing calibration areas and a known-good backup image. Do not perform a mass erase, change option bytes or use `update.all`.

## Ubuntu / WSL

```sh
sudo apt update
sudo apt install build-essential gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi python3
```

From the repository root:

```sh
sha256sum -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
```

Output: `NANOVNA_F/build/flash-rc3/update.bin`. The firmware identifies itself on the instrument as `RF Toolbox V0.4.0-RC3`.

```sh
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0-RC3.elf
stat -c '%s bytes' NANOVNA_F/build/flash-rc3/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0-RC3.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-rc3 && sha256sum -c SHA256SUMS.txt)
```

The hardware-tested exp3 reference image was 163180 bytes, with 660 bytes free. Verify the RC3 binary separately. Use default APP_OPT=-Os and GFX_OPT=-Oz as in exp3 (GCC 14.2.1). The original bootloader limit is 163840 bytes (160 KiB); the linker requires at least 6144 bytes between static data and stack top. Toolchain versions can change output size. Never relax these checks to fit a build. The remaining space is reserved for fixes.

Install only the verified `update.bin` using the original NanoVNA-F update-drive procedure documented in [NANOVNA_F/README.md](NANOVNA_F/README.md), if applicable to your hardware; preserve a known-good firmware and use stable power. Consult the original hardware instructions before entering update mode. The downloadable firmware and its checksum will be available from the repository Releases page when published. Use the exact verified image.

## Source integrity

`verification/publication-files.sha256` lists all files in the publication snapshot except itself. The native regression tests validate the F1 target; the inherited upstream CI does not establish compatibility with other targets.
