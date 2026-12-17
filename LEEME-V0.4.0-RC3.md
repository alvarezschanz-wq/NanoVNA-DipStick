# DipStick-F v0.4.0-RC2 — RF Toolbox

16/12/2026 | NanoVNA-F original (v1), STM32F103VE.

Compilación independiente de LU1WBA basada en DipStick. Incorpora estimación de picos y zoom de exp3, validada funcionalmente. Consultar el estado del binario RC3 en VALIDATION.md. La versión no constituye una certificación metrológica.

## Compilar en WSL

Herramientas: GNU ARM Embedded, binutils, newlib, gcc nativo, make y Python 3. Si faltan, en Ubuntu: `sudo apt install build-essential gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi python3`.

Desde la raíz del proyecto:

```bash
sha256sum -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
```

Archivo de salida e identificación de arranque: `NANOVNA_F/build/flash-rc3/update.bin` y `RF Toolbox V0.4.0-RC3`. PC Link informa `version` = `0.3.0` por compatibilidad.

```bash
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0-RC3.elf
stat -c '%s bytes' NANOVNA_F/build/flash-rc3/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0-RC3.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-rc3 && sha256sum -c SHA256SUMS.txt)
```

Referencia de compilación exp3: BIN 163180 B; `_ebss=0x2000e4f0`, `_estack=0x20010000`. Pueden existir diferencias de tamaño entre toolchains. El linker limita FLASH a 163840 B y exige 6144 B de separación mínima de pila. No alterar estas protecciones. Usar solo el BIN preparado y verificado. Conservar copia de un BIN funcional y seguir el procedimiento original de update.bin; no borrar toda la Flash ni modificar el bootloader. No usar update.all para este firmware.

## Operación

- S11: herramientas originales y calibración SOL normal.
- Advanced > Transmission S21: configurar rango, puntos y slot. ISOLATION con ambos puertos terminados separadamente en 50 ohm; THRU con conexión entre puertos. Modelo de tracking/isolation, no corrección completa de 12 términos.
- Advanced > Transmission S21 > Filter Check: análisis AUTO/LPF/HPF/BPF/BRF. La medición RAW no equivale a pérdida de inserción calibrada.
- Advanced > PC Link (USB): NanoVNA Saver por COM. RAW al entrar; calibrar en PC o habilitar explícitamente `cal on` con calibraciones locales válidas y corrección PC deshabilitada. No duplicar correcciones. Hasta 201 puntos por segmento, frecuencias enteras.
- Advanced > TDR Graph: seleccionar coaxial o VF personalizado y MEASURE. VIEW alterna las adquisiciones válidas sin otro barrido. El algoritmo abre inicialmente OVERVIEW o DETAIL; ULTRA sigue experimental y se consulta manualmente (salvo que sea la única vista válida). No se necesita seleccionar frecuencia. PEAK busca el máximo, ZOOM amplía en dos niveles y BACK retorna a vista completa. Ver manual 7.6.

| Vista TDR | SOL | Frecuencias | Resolución nominal | Alcance mostrado |
|---|---|---|---:|---:|
| OVERVIEW | HF, slot 0 | 1.5–31 MHz | 3.354 m | 335.36 m |
| DETAIL | VHF/UHF, slot 1 | 45–475 MHz | 0.230 m | 23.01 m |
| ULTRA | SOL ancha, slot 4 | 45–1300 MHz | 0.07883 m | 7.883 m |

Valores para VF 0.66 y 201 puntos. Ventana Hann; la separación efectiva entre ecos, exactitud y piso de ruido no están certificados. El alcance mostrado es la mitad del período de repetición; puede haber aliasing incluso con el algoritmo AUTO. Verificar ecos entre bandas. No inferir una longitud total de un máximo cuando el extremo está adaptado.

**Slot 4:** TDR ULTRA comparte almacenamiento con This band only; reemplazar una SOL de otro tipo requiere confirmación. No ocupa un nuevo slot ni modifica los slots 0–3. No sobrescribir una calibración que se necesite. Evitar interrupciones de alimentación durante escritura. Una carga de verificación independiente y estándares adecuados para 1.3 GHz son necesarios para evaluar calidad. No conectar transmisores activos ni fuentes de polarización.

## Trazabilidad

`verification/publication-files.sha256` verifica los archivos del repositorio publicado (excepto el propio manifiesto). Los registros nativos de RC1 están en `verification/rc04/`. Consultar [VALIDATION.md](VALIDATION.md) para las pruebas y limitaciones.
