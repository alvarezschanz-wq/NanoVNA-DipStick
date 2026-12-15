# DipStick-F v0.4-RF-Toolbox-alpha3b — perfiles TDR

Base exacta: alpha3a, validada físicamente por Leonardo. BIN de referencia 160668 B; límite 163840 B; margen 3172 B. _ebss=0x2000de98, _estack=0x20010000: 8552 B libres para pila, 2408 B por encima del mínimo de 6144 B. No se altera el motor matemático, RF, USB, calibraciones, linker, ni estrategia de optimización de alpha3a. No se agrega otro buffer de adquisición ni de resultados. No hay BIN precompilado; compilación ARM y prueba física pendientes.

## Uso

Advanced > TDR Graph > Profile. Ciclo STANDARD (predeterminado), HIGH RES, LONG RANGE. Selección en RAM, no persiste al apagar. Seleccionar previamente la calibración SOL real correspondiente desde las herramientas existentes; no se cargan slots ni se recalibra automáticamente. VF de Cable Check. En HIGH RES y LONG RANGE se emplean exactamente los extremos y número de puntos del SOL activo, sin interpolación de coeficientes. Exigen grilla uniforme en Hz, mínimo 3 puntos y span >=1 MHz. En HIGH RES se acepta SOL dentro de 45–475 MHz que alcanza por encima de 269 MHz y comienza por debajo de 270 MHz; LONG RANGE exige SOL dentro de 1,5–31 MHz. Los presets originales de 201 puntos cumplen. STANDARD conserva el barrido de alpha3a de 201 puntos limitado a 269 MHz, ajustando stop a paso entero; también acepta HF. Si no coincide, aparece NO RANGE; no se realiza adquisición. No hay concatenación de calibraciones.

Scan TDR toma una captura, aplica Hann, calcula la misma DFT de alpha3a y restaura el barrido anterior. El marcador se sitúa inicialmente en el máximo global (incluido 0 m); no es clasificación de fallas, y una carga puede tener un máximo residual. Se mantiene desplazamiento manual. No hay detector de múltiples picos, interpolación de pico ni ventanas seleccionables todavía. En HIGH RES, comprobar carga de 50 ohm antes de medir: el cambio de régimen a 270 MHz puede producir artefactos. Para VF 0,66 y 201 puntos: STANDARD 45–269 MHz resolución nominal 0,4417 m y rango 44,17 m; HIGH RES 45–475 MHz 0,2301 m y 23,01 m; LONG RANGE 1,5–31 MHz 3,3536 m y 335,36 m. Hann ensancha el impulso; paso de marcador no equivale a resolución. El medio período no elimina alias de cables más largos. Nunca conectar un transmisor activo ni tensión al puerto.

## Compilación WSL

```sh
make -C NANOVNA_F clean
make -C NANOVNA_F test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha3b.elf
stat -c '%s bytes' NANOVNA_F/build/flash-alpha3b/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha3b.elf | grep -E ' (_ebss|_estack)$'
```
Solo si todas las pruebas y enlace terminan correctamente, cargar `NANOVNA_F/build/flash-alpha3b/update.bin`. Identificación V0.4-RFa3b. No ampliar linker ni modificar bootloader. Conservar BIN alpha3a validado. TDR=0 conserva configuración anterior alpha2d, no alpha3a. Ante regresión, volver a alpha3a.

## Verificación

Ver `verification/alpha3b/`: tests nativos con UBSan, navegación real simulada, captura sintética de cable de 10 m en STANDARD y HIGH, 100 m en LONG, grilla exacta 101/201, rechazo de grilla no uniforme, restauración de barrido, ausencia de escritura Flash, regreso a PC Link, regresiones Filter Check/S21/USB y navegación TDR=0. No sustituye ensayo físico de régimen armónico. Compilador GNU ARM no disponible en el entorno de desarrollo; consumo exacto nuevo pendiente. Ensayar carga, coaxial conocido abierto/corto en ambos perfiles VHF, luego repetir Filter Check, S21 y NanoVNA Saver (incluyendo CW). No agregar nuevas funciones hasta validar esta revisión.
