# RC5 F1 — PC Link exit recovery

**Status: F1 hardware acceptance reported by LU1WBA, 2026-12-27. Ready for pre-release publication.**

Maintainer report: “Todo validado. Parece funcionar correctamente la RC5!”
This confirms functional acceptance of the supplied candidate; no new
individual numerical measurements or independently certified accuracy
were supplied. The publication binary and firmware source are unchanged
from the tested candidate; only documentation is finalized.

Base: v0.4.0-RC4 tag and rf-toolbox branch at
`1f1ccd2c96ab7e30c9fa7a875a80a8f32fa4f283`. The 1,517 tracked files were
matched by Git blob SHA-1 against the published GitHub tree. DipDesk
RF Toolbox 0.6.0-RC1 has already passed maintainer hardware checks
on F1 in PC Link, including retained PC calibration; a post-USB local
S21 failure was reported, cleared by resetting F1. Its exact physical
cause has not been established. RC5 targets isolation of volatile
session/RF state; it is not a claim that calibration was corrupted.

## Changes

- F1 CDC stop detaches the original USB device and discards the entire
  software session (partial command, scan, stream, control request,
  and correction flag). New connection remains RAW. No new protocol
  command or change to PC Link 0.3.0 identity.
- The remote adapter shares the local measurement arrays. Invalidate
  both arrays, the pending isolation reference, live S21 state and
  plot notifications; retain the S21 slot, grid, marker, mode and local
  SOL settings. No write or erase of the calibration area.
- At the exit boundary, stop SPI2/I2S and DMA1 channel 4, clear only
  its flags, reset SPI2, and rerun the established RF initialization
  (Si5351, AIC3204, I2S and DMA). Reset the PLL/gain/path shadows and
  restore the current local start frequency and S11 input path. The
  next S21 measurement explicitly selects its receiver path. This
  occurs once per exit, not per sweep; no MCU reboot.
- If RF startup or route/settling reports failure, display a diagnostic
  on the PC Link row of the RF Toolbox menu. Do not claim calibrated
  samples from the remote session. Device startup reset is still a
  fallback if recovery actually fails.
- No changes to the Flash layout, calibration algorithms, link
  script, bootloader, F2/F3/H4 targets or other branches.
  No DipDesk changes.

## Exact hardware-tested binary

- Compiler: xPack GNU Arm Embedded GCC 14.2.1 20241119.
- Default application -Os, graphics -Oz; no linker-limit relaxation.
- `update.bin` 158796 bytes; 5044 bytes free below the 160 KiB limit.
- SHA256: `47ac14577eae92082c144d3d44bd11da8f4d76932015ebdcba968a58b8d475a2`.
- ELF text/data/bss: 158652/144/58480 bytes.
- `_ebss=0x2000e500`, `_estack=0x20010000`: 6912 bytes available,
  768 above the 6144 byte linker minimum. Stack high-water not measured.
- RC4 rebuilt with this same toolchain: 158208 bytes. This differs
  from the earlier published RC4 build because toolchain distributions
  can produce different code sizes. The local delta is +588 bytes.
- ARM build, no compiler warnings in final build, reset vector,
  exact RC5 identity and feature markers, ELF/BIN equality, checksum: PASS.
- Native font, USB, S21, Filter Check, TDR, menu/navigation: PASS.
  Added tests: partial scan/stream/command shutdown, RAW on reentry,
  repeated local/remote ownership with byte-identical Flash/SOL,
  fresh calibrated S21, and real Si5351/AIC3204 register writers
  with mocked I2C verifying cache invalidation in HF/VHF/UHF.
  Actual USB, codec, DMA timing and RF accuracy are not emulated.

## Pruebas físicas (LU1WBA)

Solo NanoVNA-F original STM32F103VE. Verificar el SHA256 antes de usar
el `update.bin` en el procedimiento habitual del bootloader original.
No usar update.all ni borrado masivo. Conservar RC4 de respaldo; si
es BAT4 u otra variante, no asumir que esta RC5 incorpora esos cambios.
Confirmar ABOUT = RF Toolbox V0.4.0-RC5.

1. Antes de conectar PC: verificar S11, S21 y Filter Check CW con las
   calibraciones internas existentes. Anotar rango, slot, pérdida y ancho.
2. Entrar a PC Link y salir con botón central sin medir. Repetir S21.
3. Con DipDesk RC1, medir el CW en 4.431–4.433 MHz, desconectar en la
   aplicación, quitar USB, pulsar botón central. Esperar retorno al menú.
   Medir el mismo filtro desde S21 y Filter Check; no recalibrar.
4. Repetir tres veces, incluyendo un barrido amplio de HF a VHF/UHF;
   comprobar la recuperación sin reset del equipo y sin modificar slots.
5. Interrumpir un barrido (desconectar USB durante caso largo), salir
   con botón central, verificar datos locales nuevos y reentrada RAW.
   Repetir con NanoVNA Saver, usando corrección exclusivamente en PC.
6. Regresión autónoma: S11, Cable/Coax, TDR del RG-58 de 1 m, SOL y
   calibración S21 si se dispone de un slot de prueba (no sobrescribir
   calibraciones valiosas); apagado y encendido para verificar persistencia.
7. En caso de fallo capturar ABOUT, la pantalla de error (incluido
   RF restart failed), range/slot, aplicación, si afecta RAW y CAL, y
   si S11 sigue operativo. No borrar/recalibrar para ocultar el fallo.

Validación física comunicada por LU1WBA el 27/12/2026. Publicar
v0.4.0-RC5 como pre-release utilizando exactamente este binario;
después publicar DipDesk RF Toolbox RC1 sin modificar sus binarios
validados. No se afirma validación de otras revisiones de hardware.
