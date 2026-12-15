# DipStick-F v0.3.0-RC1 — congelación de USB-alpha2

14/12/2026. El código fuente y los archivos de construcción son idénticos a USB-alpha2, incluidos el nombre del .bin y la identificación USB. RC1 es una etiqueta de distribución/documentación, no un firmware recompilado ni una versión metrológicamente certificada. Se conserva la licencia original y los avisos de autoría.

## Compilar e instalar

En WSL Ubuntu: `sudo apt install build-essential gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi unzip`.
Desde la raíz: `make -C NANOVNA_F clean`, `make -C NANOVNA_F test-s21 test-usb`, `make -C NANOVNA_F dipstick`.
Salida: `NANOVNA_F/build/NanoVNA-F_DipStick-V0.3-USB-alpha2.bin`. Guardar el binario funcional existente antes de actualizar. No se incluye un binario nuevo. Para el bootloader original, copiar el binario renombrado `update.bin` siguiendo el procedimiento ya validado en el instrumento. No borrar la Flash completa, ni modificar el bootloader ni usar update.all para este firmware.

Verificar `arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.3-USB-alpha2.elf` y `arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.3-USB-alpha2.elf | grep -E ' (_ebss|_estack)$'`. El linker mantiene una separación de 6144 B como mínimo. No disponemos de la medición de memoria de USB-alpha2; las cifras de USB-alpha1 no deben asignarse a RC1.

## Uso

Advanced > Transmission S21: configurar rango, puntos y slot. ISOLATION con 50 ohm en ambos puertos sin conectarlos entre sí; THRU con el cable entre puertos. Live chart permite magnitud/fase y marcadores. S11 utiliza sus herramientas originales. Para PC: Advanced > PC Link (USB), conectar cable, seleccionar COM en NanoVNA Saver. El modo arranca RAW; calibrar en PC o activar explícitamente cal on desde una terminal y desactivar la calibración en PC. No aplicar doble corrección. Para regresar a la interfaz local, desconectar Saver y USB, pulsar tecla física central. No conectar fuentes RF activas sin respetar límites de entrada del instrumento.

## Documentación técnica y protocolo

LEEME-S21.md y LEEME-USB.md conservan la descripción histórica y las instrucciones. Sus estados de validación antiguos se sustituyen por este documento y VALIDACION-RC1.md. Los drivers RF, USB, el reloj, los formatos y direcciones Flash no cambian. `version` devuelve 0.3.0; `info` identifica USB-alpha2. Comandos: help/version/info/ping/sweep/scan/frequencies/data 0/data 1/pause/resume/cal. Consulte LEEME-USB.md para sintaxis y limitaciones. No hay escritura Flash desde PC. El modelo S21 es corrección ISOLATION/THRU, no calibración de 12 términos.

Flash: 0x08000000 bootloader (64 KiB), 0x08010000 aplicación (176 KiB), 0x0803C000 configuración (2 KiB), 0x0803C800 resultados (2 KiB), slots de 8 KiB desde 0x0803D000, 0x0803F000, 0x08041000, 0x08043000, 0x08045000. Fin de la región 0x08047000. SRAM 64 KiB. No ampliar regiones ni reducir reserva de pila.

## Trazabilidad

`verification/rc1_original_SHA256SUMS.txt` contiene los hashes de todos los archivos originales de USB-alpha2 (sin build). `sha256sum -c verification/rc1_original_SHA256SUMS.txt` permite comprobar el código congelado. Los informes nuevos y las capturas no modifican código. `verification/rc1_native_tests.log` corresponde a una nueva ejecución de las pruebas nativas.
