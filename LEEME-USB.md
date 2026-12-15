# DipStick-F V0.3-USB-alpha2 — PC Link con adquisición remota

Base: V0.3-USB-alpha1b (enumeración y 10.000 pings validados por Leonardo en su NanoVNA-F). Esta edición es experimental: el control remoto aún no se ha probado en el instrumento. El firmware conserva S11/S21 autónomos y el mapa Flash. No hay modificación del reloj, GPIO USB PC10, registros de enumeración, DMA RF, Si5351, AIC3204, drivers de pantalla ni formatos de calibración.

## Compilación (WSL)

```sh
make -C NANOVNA_F clean
make -C NANOVNA_F test-s21
make -C NANOVNA_F test-usb
make -C NANOVNA_F dipstick
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.3-USB-alpha2.elf
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.3-USB-alpha2.elf | grep -E ' (_ebss|_estack)$'
```

El archivo esperado es `NANOVNA_F/build/NanoVNA-F_DipStick-V0.3-USB-alpha2.bin`. Conservar el binario de alpha1b. El linker original exige 6 KiB mínimos para pila y 176 KiB Flash de aplicación. No se ha realizado un enlace ARM en el entorno de desarrollo. `USB=0` mantiene la opción S21 alpha4.

## PC Link

Advanced > PC Link (USB). Con el cable conectado se enumera el puerto COM. El bucle local queda suspendido. Cada `scan` realiza un barrido de reflexión y luego uno de transmisión sobre exactamente la misma grilla de frecuencias. Se atiende USB entre puntos, se reutiliza `measured[0]`/`measured[1]` y no se usa `spi_buffer` para USB. Solo se publican datos si ambos barridos finalizaron correctamente. Al salir se invalida el dato local S21, puesto que el búfer ha sido reutilizado; el siguiente barrido local lo repuebla. Las configuraciones locales no se modifican. Para salir, desconectar USB y pulsar el botón central. No se escribe en Flash en PC Link.

## Protocolo

ASCII, comandos CR o LF, prompt `ch> `. `version` devuelve `0.3.0` (versión numérica del proyecto para seleccionar el protocolo scan clásico; `info` incluye la revisión completa alpha2). Los comandos `help` y `info` anuncian solamente lo disponible; no se ofrece captura de pantalla ni ajuste de ancho de banda. Identificación mediante NanoVNA-F y VID/PID existentes. Referencias de interoperabilidad: https://github.com/NanoVNA-Saver/nanovna-saver/blob/main/src/NanoVNASaver/Hardware/NanoVNA.py y VNA.py, Hardware.py, SweepWorker.py.

- `scan 1000000 30000000 101`: adquirir los dos canales; devuelve prompt al terminar.
- `sweep 1000000 30000000 101`: equivalente a scan, para clientes antiguos. `sweep` sin argumentos muestra inicio, fin, puntos.
- `frequencies`: una frecuencia entera en Hz por línea (grilla incluso antes de medir).
- `data 0` / `data 1`: real e imaginario por línea, en notación científica, siete cifras significativas. Requiere barrido completo. No se envían valores antiguos si un scan fue rechazado o falló.
- `scan ... 7` o `scan ... 0b111`: extensión experimental de máscara: bit 0 frecuencia, bit 1 S11, bit 2 S21. Máscara 1 solo configura y entrega grilla (no mide); máscaras con datos adquieren ambos canales. Máscara 0 equivale al scan clásico.
- `pause` / `resume`: reconocidos, sin iniciar barrido autónomo. PC Link siempre funciona a demanda.
- `cal`: consulta estado; `cal off` (RAW) / `cal on` (corrección del instrumento, no modifica ninguna calibración). Selección de modo invalida el último barrido.
- `help`, `version`, `info`, `ping`. No se ofrecen comandos de calibración de escritura, save, recall, captura ni ancho de banda.

Rango 50 kHz a 1300 MHz. 2 a 201 puntos con frecuencias estrictamente crecientes. El protocolo clásico admite 11/51/101 puntos utilizados por Saver, sin limitar el modo local. La compatibilidad con versiones concretas de Saver queda pendiente de validación. El cliente puede ofrecer frecuencias superiores al máximo real; no superar 1300 MHz. No se simulan resultados RF.

## Calibración y pruebas

PC Link arranca RAW cada vez que se entra o hay reset USB. RAW permite realizar la calibración en Saver sin duplicar correcciones. `cal on` usa la calibración SOL completa de S11 activa en RAM (no una calibración de arranque STARTER) y el slot de S21 que se seleccionó en el Setup local. Ambas deben cubrir el rango; se rechaza la interpolación S21 que cruza una frontera armónica y todo barrido fallido se invalida. No se mezcla RAW y corregido. El modelo S21 es ISOLATION/THRU, no calibración completa 12 términos. Usar cal on únicamente con la calibración de PC desactivada. Cerrar y volver a abrir PC Link antes de Saver para asegurar RAW; cerrar el COM solamente no garantiza reset del modo de calibración. Si se requiere medir 0 dB en THRU, primero calibrar ambos canales en el mismo rango local o calibrar en Saver.

Desde PowerShell, cerrar PuTTY y NanoVNA Saver antes de ejecutar scripts (un solo propietario del COM):

```powershell
py tools/pc/test_usb.py --list
py tools/pc/test_usb.py COM10 --count 10000
py tools/pc/test_rf.py COM10 --points 101 --count 10 --csv sweep.csv
py tools/pc/test_rf.py COM10 --points 201 --count 10
```

La prueba RF verifica vectores de frecuencia, número de muestras, finitud de valores, respuestas completas y tiempo. RAW no implica 0 dB para THRU. Con SOL y S21 correctamente calibrados sobre 1–30 MHz, conectar THRU y usar (tolerancia orientativa, no una certificación metrológica):

```powershell
py tools/pc/test_rf.py COM10 --corrected --expected-db 0 --tolerance-db 1 --count 10
```

Luego probar NanoVNA Saver: entrar de nuevo a PC Link, elegir COM10, Connect, rango 1–30 MHz, 101 puntos, un segmento; calibrar desde Saver (RAW). Probar ambos canales, luego varios segmentos y mediciones repetidas. Si falla, conservar salida de test_rf.py, versión de Saver y log. Comprobar S11 y S21 autónomos tras salir. No recalibrar ante una falla de comunicación sin diagnóstico.

## Validación disponible

`verification/usb_alpha2_tests.log`, `verification/s21_usb_alpha2_tests.log`, `verification/usb_alpha2_comparison.txt`. Pruebas nativas UBSan: regresión S21, control EP0, parser, flujos de hasta 201 puntos, error RF simulado, reset, correcciones y conservación de propiedades/Flash. Sintaxis del código integrado con GCC nativo. No hay prueba física de USB+RF, tiempo de barrido real, uso máximo de pila, enlace completo ARM ni compatibilidad real con NanoVNA Saver. Los logs previos son antecedentes, no pruebas de alpha2.
