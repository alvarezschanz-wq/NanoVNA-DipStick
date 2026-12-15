# DipStick-F V0.4-RF-Toolbox-alpha3a — TDR Graph

Base: NanoVNA-DipStick-F-V0.4-RF-Toolbox-alpha2d-COMPLETO.zip, validada por el usuario en NanoVNA-F v1. Esta versión es experimental. No se modifican drivers RF/USB, tiempos, DMA, algoritmo de S11/S21, almacenamiento ni linker. Se mantienen -O2 en main y pc_rf, -Os en la interfaz, como alpha2d. No hay BIN precompilado: falta enlace ARM y verificación física.

## Construcción WSL

```sh
make -C NANOVNA_F clean
make -C NANOVNA_F test-tdr
make -C NANOVNA_F test-filter
make -C NANOVNA_F test-s21
make -C NANOVNA_F test-usb
make -C NANOVNA_F test-navigation
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha3a.elf
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha3a.elf | grep -E ' (_ebss|_estack)$'
stat -c '%s bytes' NANOVNA_F/build/flash-alpha3a/update.bin
```

Solo si todo finaliza bien, instalar `NANOVNA_F/build/flash-alpha3a/update.bin` con el procedimiento habitual. Arranque y About: `V0.4-RFa3a`. El validador comprueba vectores, tamaño real <=163840 bytes y cadenas de TDR/Filter Check. No modificar bootloader ni áreas reservadas. Si no entra en 160 KiB, no forzar el enlace. `make -C NANOVNA_F clean` seguido de `make -C NANOVNA_F prepare-update TDR=0` construye la configuración anterior alpha2d, con su propia ruta de staging; conservar siempre el BIN alpha2d ya validado para volver atrás.

## Uso (primera etapa)

1. Calibrar SOL en PORT 1 con los estándares correspondientes, preferentemente el preset VHF/UHF (45–475 MHz) o HF ALL (1.5–31 MHz). Elegir una banda de la calibración para que quede activa. Se exige SOL real completo (ED, ES, ER, APPLY); no se admiten STARTER, RAW ni spans <1 MHz. Los presets pueden interpolarse sobre la nueva grilla, como el barrido S11 original.
2. En Cable Check seleccionar el coaxial o introducir el VF personalizado. TDR lee ese VF y siempre muestra metros. No modifica la configuración del cable.
3. Advanced > TDR Graph > TDR Setup. Las filas Start, Stop, Cable VF y Range son informativas. La única acción es Scan TDR. El rango se deriva de la calibración activa: en esta etapa el límite superior es 269 MHz para no cruzar el comienzo del régimen armónico (270 MHz). Si la calibración queda enteramente por encima, elegir otra. No se selecciona un rango independiente aún.
4. Conectar el coaxial pasivo al PORT 1, desconectado de transmisores, fuentes de polarización o señales externas. Seleccionar Scan TDR. Se hace una captura de 201 puntos y se calcula una DFT inversa directa. La pantalla permanece estática hasta SCAN (o tecla central). Marcador por teclas izquierda/derecha o tocando la gráfica. BACK vuelve a Setup y otra vez a Advanced. El barrido original se restaura inmediatamente después de la adquisición. Si falla RF o hay datos no finitos, se invalida la captura.
5. No modificar conexiones ni VF entre pruebas comparativas. Empezar con carga 50 ohm, cable de 5–10 m abierto y cortocircuitado. Comparar contra Cable Check y NanoVNA Saver. Volver a S11, S21, Filter Check y PC Link sin reiniciar. Repetir prueba CW de referencia RC1/alpha2d mediante dipstick_rf_compare.py si está disponible.

## Matemática y limitaciones

DFT inversa de S11 complejo con Hann y normalización por suma de pesos (ganancia coherente). Se elimina la frecuencia inicial de la fase de la DFT porque solo se grafica magnitud. Grilla estrictamente uniforme en Hz: paso entero floor(span/200), stop ajustado dentro del rango. t=k/(400*delta_f), d=c*VF*t/2. 201 bins de visualización de 0 hasta c*VF/(4*delta_f) (medio período, conservador). Resolución nominal c*VF/(2*B); Hann ensancha lóbulos, por lo que la separación efectiva de dos reflexiones es peor. El paso de marcador no equivale a resolución física. No hay detección automática de picos en esta etapa, ni zoom, ni ventana seleccionable, ni perfil de impedancia. El módulo matemático limita el piso numérico a -160 dB; la gráfica corta a -80 dB (no es especificación de sensibilidad). Magnitud de impulso no distingue abierto de corto, no mide impedancia local ni retorno convencional. El límite de medio período no garantiza ausencia de alias: cables más largos pueden generar picos aparentes. Usar Cable Check o longitud aproximada para elegir una calibración de menor span si es necesario. Las reflexiones instrumentales y cambios de régimen dentro de la banda pueden generar artefactos; verificar carga de 50 ohm y coaxial de longitud conocida. La exactitud depende de calibración, VF real, dispersión, pérdida y SNR.

## Recursos y verificación

Nueva tabla de resultados 201 float (804 B), estado y pequeños textos; ningún buffer RF complejo nuevo. 201 x 201 iteraciones de DFT. El tiempo de cálculo debe medirse en hardware. Presupuesto alpha2d informado por usuario: text=152776 data=140 bss=55928; margen Flash estimado 10924 B, SRAM adicional después de pila mínima 3324 B. Alpha3a no tiene aún tamaño ARM confirmado. Registros de pruebas nativas, capturas del motor gráfico y comparación de archivos en verification/alpha3a. La navegación simula RF y no sustituye validación física ni metrológica.
