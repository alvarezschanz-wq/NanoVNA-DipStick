> Historical procedure for the UX experiment, not instructions for building or publishing RC4. See [current build guide](../../BUILD.md) and [subsequent validation](README.md).

# RF Toolbox — UI Refinement exp2 (V0.4-UX2)

Experimental para NanoVNA-F original F1. Base UX1 validada: BIN 157.996 bytes, 5.844 libres, pila disponible 6.928 bytes. RC3 continúa publicada e intacta.

## Compilar y verificar

```bash
sha256sum --quiet -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-UX2.elf
stat -c '%s bytes' NANOVNA_F/build/flash-ux2/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-UX2.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-ux2 && sha256sum -c SHA256SUMS.txt)
```

Instalar solo el `update.bin` verificado con el bootloader original. No modificar el linker ni el bootloader. Conservar UX1 y RC3 para retorno. No ejecutar los scripts de publicación RC3 en esta copia.

## Pruebas físicas

- Identificación UX2, navegación y cinco temas.
- SOL: comenzar calibración de otro rango, medir OPEN sin completar el proceso, pulsar BACK. Confirmar recuperación de grilla, SOL previa y mediciones. No completar una SOL innecesariamente para comprobar cancelación.
- Calibrate: seleccionar rango con SOL y rango sin ella; comprobar estado de fila y cabecera. Confirmación ULTRA/This band conservada. No sobrescribir a propósito.
- Tune: frecuencia cubierta, frecuencia sin SOL (si existe una de forma natural), volver a frecuencia cubierta. Confirmar NO CAL sin GOOD/OK/HIGH, y CAL OK normal. No borrar calibraciones para forzar casos de prueba. STARTER solo si existe.
- Antenna Check: mediciones calibradas y navegación normales. Verificar regresiones S21, PC Link, Filter Check, TDR y persistencia tras apagar.

Ver [registro UX2](README.md) y logs. Compilación ARM y pruebas físicas UX2 pendientes. Unidades globales y reorganización de menús reservadas para UX3.
