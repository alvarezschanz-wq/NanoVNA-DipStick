# Build and installation — RF Toolbox V0.4-BAT4 (experimental)

> Multiplatform development: see [MP1 regression builds](doc/rf-toolbox/MP1.md). This original BAT4 release guide and its checksum manifest describe the frozen BAT4 tag; the development branch is **not** a release. Do not install H4 baseline images.

This experimental source snapshot based on the locally tested BAT3 (derived from the published RC4) targets only the first-generation NanoVNA-F (STM32F103VE). Do not use a root-level H/H4 build or the F V2 build. Preserve the original bootloader, existing calibration areas and a known-good backup image. Do not perform a mass erase, change option bytes or use `update.all`.

## Ubuntu / WSL

```sh
sudo apt update
sudo apt install build-essential gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi python3
```

From the repository root:

```sh
sha256sum -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F test-battery test-fonts test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
```

Output: `NANOVNA_F/build/flash-bat4/update.bin`. The firmware identifies itself on the instrument as `RF Toolbox V0.4-BAT4`.

```sh
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-BAT4.elf
stat -c '%s bytes' NANOVNA_F/build/flash-bat4/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-BAT4.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-bat4 && sha256sum -c SHA256SUMS.txt)
```

The hardware-tested RC4 reference had a 159608-byte BIN, 4232 bytes of Flash headroom and 6912 bytes of static stack space (see verification/rc04/final-image.md). The exact maintainer-tested BAT4 image is 160916 bytes (2924 bytes free); static stack reservation 6848 bytes. See [BAT4 image record](verification/bat4/final-image.md). HW3.1 compatibility and additional physical regressions remain pending. Use default APP_OPT=-Os and GFX_OPT=-Oz and the same GCC 14.2.1 toolchain when possible. The original bootloader limit is 163840 bytes (160 KiB); the linker requires at least 6144 bytes between static data and stack top. Never relax these checks to fit a build.

Follow [BAT4-TEST.md](BAT4-TEST.md) for the experimental test procedure and [LEEME-BAT4.md](LEEME-BAT4.md) for Spanish notes. Preserve the known-good RC4 rollback image, use stable power, and use only the verified BAT4 update.bin for experimental tests. Do not use BAT4 as a general release until the external compatibility test and physical regressions pass.

## Source integrity

`verification/publication-files.sha256` lists all files in the BAT4 source snapshot except itself (excluding generated build output). The native regression tests validate the F1 target; the inherited upstream CI does not establish compatibility with other targets.
