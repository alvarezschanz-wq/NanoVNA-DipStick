> Historical procedure for the UX experiment, not instructions for building or publishing RC4. See [current build guide](../../BUILD.md) and [subsequent validation](README.md).

# RF Toolbox — UI Refinement exp3 (V0.4-UX3)

Experimental para NanoVNA-F original F1. Base UX2 validada por LU1WBA: BIN 159.440 bytes, 4.400 libres, pila disponible 6.920 bytes. RC3 sigue publicada e intacta. No utilizar los scripts de publicación RC3 en esta copia.

## Qué cambia

- Main Menu → **RF Toolbox** (antes Advanced). Orden: Smith Chart, R + jX Chart, Coax Test, TDR Analyzer, Transmission S21, PC Link (USB). Filter Check sigue dentro de S21. Menú principal de nueve entradas, mismo número de niveles.
- **Settings → Units → CHANGE**: alterna Metric / Imperial. Se conserva la preferencia existente (incluida la de instalaciones previas). La bandera se guarda una vez por cambio explícito. No se necesita recalibrar. No se cambia la referencia RF de 50/75 ohm ni las unidades de bandas o frecuencias.
- Cable Check: unidad principal seleccionada y equivalencia secundaria existente; botones COAX, TABLE, MEASURE, MENU. Tabla: dB/100 m o dB/100 ft. Coax Test: longitud real y STEP en la unidad seleccionada; resultado AGAIN / USE VF si procede / BACK. Se eliminan los conmutadores M/FT locales.
- Coax Test conserva la longitud física internamente en pasos exactos de 10 micrómetros (solo representación numérica, no exactitud). El máximo de edición es 999,9 m en ambos sistemas, aproximadamente 3280,5 ft. Una conversión puede mostrar decimales adicionales; no cambia el VF ni redondea la longitud almacenada. El estado de longitud introducida es volátil como antes. Unidades siguen persistentes.
- TDR: distancia, resolución nominal y extremos de eje completos y de zoom se muestran en m o ft. Las curvas, posiciones internas, ventanas y adquisiciones siguen en SI, sin modificación matemática ni nueva adquisición por conversión de presentación.
- Identidad UX3 y ayuda PC Link actualizada. El motor USB no cambia. Las mejoras UX1 y UX2 se conservan.

Los manuales ilustrados RC3 incluidos son el antecedente publicado. Esta guía experimental prevalece para las nuevas etiquetas y unidades; las capturas nuevas están en verification/ux3/preview.png. No se modifica la documentación histórica de RC3 en GitHub.

## Compilar y comprobar

```bash
sha256sum --quiet -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-UX3.elf
stat -c '%s bytes' NANOVNA_F/build/flash-ux3/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-UX3.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-ux3 && sha256sum -c SHA256SUMS.txt)
```

Solo instalar el update.bin comprobado por el verificador, <=163840 bytes y reserva de pila >=6144 bytes. Mantener RC3/UX2 para retorno. No modificar bootloader ni linker.

## Pruebas físicas

1. Inicio/About UX3; nuevo menú RF Toolbox, orden, acceso a cada herramienta, Filter Check dentro de S21. BACK/MENU a la derecha; salida PC Link mediante pulsación física central.
2. Settings → Units: alternar Metric/Imperial, apagar y encender, confirmar persistencia y que no se pierdan calibraciones, tema, región ni VF.
3. Cable Check y TABLE con mismo cable: comprobar longitud principal y pérdidas por 100 m/ft. No hay selector local.
4. Coax Test: introducir 50.0 ft; salir sin alterar la longitud, cambiar a Metric en Settings y volver (15.24 m); alternar varias veces. STEP, +/-, NEXT, AGAIN y USE VF según corresponda. Confirmar VF sin cambio atribuible a la conversión. No se guarda longitud al apagar.
5. TDR: mismo cable y VF, medir en ambos sistemas; comparar PEAK, OVERVIEW/DETAIL/ULTRA y ZOOM 1/2, resolución, eje horizontal, escala vertical, BACK/SCAN. Comparar físicamente m y ft (1 m = 3.28084 ft), no la exactitud milimétrica. No se requiere recalibrar. La interfaz exige salir a Settings para cambiar unidades, por lo que volver a abrir TDR sigue su ciclo normal de captura.
6. Cinco temas: textos completos, navegación táctil y jog, sin recortes. Comprobar regresiones S11, estados NO CAL/STARTER si disponibles naturalmente, cancelación SOL, S21 magnitud/fase, Filter Check, USB y persistencia de calibraciones.

Ver registro y logs en verification/ux3. Pruebas nativas aprobadas. ARM GCC y hardware UX3 pendientes.
