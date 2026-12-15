# Build and installation — RF Toolbox v0.4.0-RC1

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

Output: `NANOVNA_F/build/flash-alpha3e/update.bin`. The release intentionally retains the internal `RF Toolbox V0.4-RFa3e` identification and the existing PC Link protocol identifiers. If a working alpha3e is already installed, there is no functional update to install.

```sh
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha3e.elf
stat -c '%s bytes' NANOVNA_F/build/flash-alpha3e/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha3e.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-alpha3e && sha256sum -c SHA256SUMS.txt)
```

The tested alpha3e image was 162344 bytes. The original bootloader limit is 163840 bytes (160 KiB); the linker requires at least 6144 bytes between static data and stack top. Toolchain versions can change output size. Never relax these checks to fit a build. The remaining space is reserved for fixes.

Install only the verified `update.bin` using the original NanoVNA-F update-drive procedure documented in [NANOVNA_F/README.md](NANOVNA_F/README.md), if applicable to your hardware; preserve a known-good firmware and use stable power. Consult the original hardware instructions before entering update mode. No prebuilt RC binary is included in this source package; a future Release asset should be the exact locally compiled, tested image with its checksum.

## Source integrity

`verification/publication-files.sha256` lists every file of the publication snapshot except itself. The historical `verification/rc04/alpha3e-files.sha256` describes the pre-publication alpha3e snapshot: its two expected differences are the root README and `.gitignore`. The original versions are preserved as `README-UPSTREAM.md` and `doc/rf-toolbox/upstream.gitignore`. All firmware sources, linker scripts, Makefiles, test programs and calibration logic are byte-identical to RC1. Historical notes may describe superseded builds; this guide and the RC validation record take precedence. The inherited CI is not a validation of the F1 release; it is retained unchanged.
