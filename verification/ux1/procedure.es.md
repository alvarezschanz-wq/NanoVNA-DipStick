> Historical procedure for the UX experiment, not instructions for building or publishing RC4. See [current build guide](../../BUILD.md) and [subsequent validation](README.md).

# RF Toolbox — UI Refinement exp1 (V0.4-UX1)

Compilación experimental independiente para el NanoVNA-F original v1 (STM32F103VE), derivada de RC3 publicada. **No es RC4 ni una nueva Release.**

## Alcance

Primera etapa: recuperar Flash sin cambiar la interfaz ni la medición. Se codifican sin pérdida los bitmaps de la fuente grande usando el RLE ya presente. No se eliminan caracteres. El archivo original no se modifica; el Makefile de F1 genera la variante en `build/` con Python estándar. El cambio de identidad distingue el BIN experimental. Se conservan drivers, calibraciones, matemáticas, renderer, USB y linker. Las mejoras de unidades, estados de calibración y menús pertenecen a etapas siguientes, deliberadamente no incluidas aquí.

## Compilar

Desde la raíz, en WSL:

```bash
sha256sum --quiet -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F test-fonts test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-UX1.elf
stat -c '%s bytes' NANOVNA_F/build/flash-ux1/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-UX1.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-ux1 && sha256sum -c SHA256SUMS.txt)
```

Usar las opciones predeterminadas de RC3 y el mismo GCC ARM. Instalar únicamente `NANOVNA_F/build/flash-ux1/update.bin` si verifica correctamente, mediante el procedimiento habitual del bootloader original. Conservar el BIN RC3 conocido. No modificar linker ni bootloader, no usar `update.all` ni borrado completo.

## Pruebas

Ver [registro UX1](README.md). Comparar principalmente arranque, fluidez de menús y pantallas, temas, calibración, y regresiones de las herramientas de RC3. El ahorro de 5144 bytes corresponde a datos de fuente, no a un BIN final medido. Si se observa una regresión de tiempo de renderizado, repetir con el control `make -C NANOVNA_F clean` y `make -C NANOVNA_F prepare-update F1_FONT=../NANOVNA_F_V2/dt_fonts_x15.c` (genera la misma identidad UX1; guardar por separado el BIN y SHA de cada variante). Volver a RC3 si es necesario.

## Rama experimental

No ejecutar los antiguos scripts `import_rc3.py` o `record_rc3_validation.py`: se conservan por trazabilidad de RC3. No publicar UX1 sobre la rama de releases. Si se desea versionar, partir del tag `v0.4.0-RC3` en una rama separada `rf-toolbox-ui-refinement` y aplicar el patch de esta etapa después de revisar el diff. No se requiere rama remota para compilar o probar el ZIP.
