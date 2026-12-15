# DipStick-F v0.4 RF Toolbox alpha3d — TDR Auto Range

Base exacta: alpha3c. Alpha3b fue validada físicamente para TDR/S21/Filter/USB;
la recuperación de SOL de alpha3c sólo fue validada en simulación hasta ahora.

## Uso
Advanced > TDR Graph. COAX abre el selector original de Cable Check;
CUSTOM permite introducir VF de 0.30 a 0.99. La elección comparte y guarda
la configuración original de cable (no modifica SOL). MEASURE realiza una
captura HF (1.5–31 MHz) y VHF/UHF (45–475 MHz) si están disponibles las SOL
usuario guardadas de los slots 0 y 1. No importa cuál esté activa. Cada
captura usa su grilla uniforme exacta, incluidos los puntos de calibración.
No se utiliza el rango STANDARD de 269 MHz. Si una banda falta o falla,
se muestra sólo la disponible, con advertencia; si ambas faltan/fallan,
se vuelve a la pantalla de inicio. VIEW o pulsación central alternan las
curvas guardadas; < > / jog / toque mueven el marcador; SCAN repite la
adquisición. BACK vuelve a elegir coaxial. No se guarda nada al medir.

Con ambas curvas, se inicia en DETAIL si el máximo HF y VHF supera -45 dB,
la posición HF está al menos a una resolución nominal del origen, ambos
máximos concuerdan dentro de 2 resoluciones HF y el máximo HF queda a más
de 2 resoluciones HF del límite de DETAIL. Además no debe existir energía
HF significativa cerca o más allá del límite DETAIL (umbral máximo entre
-45 dB y pico HF -25 dB, margen de una resolución HF). Si no, OVERVIEW.
Heurística de visualización, NO prueba de ausencia de aliasing, detector
certificado de falla, ni estimador automático de longitud. Una reflexión
remota débil puede estar plegada; compare ambas vistas. Una carga adaptada
puede ocultar el extremo. Hann y magnitud de impulso siguen sin distinguir
open/short. Conecte sólo cables pasivos, nunca a transmisores activos.

## Compilación WSL
Desde raíz:
```
make -C NANOVNA_F clean
make -C NANOVNA_F test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
```
Instalar únicamente NANOVNA_F/build/flash-alpha3d/update.bin si la
verificación termina bien. Identificación V0.4-RFa3d. Límite obligatorio
163840 bytes. No modificar bootloader ni mapa de calibraciones.
```
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha3d.elf
stat -c '%s bytes' NANOVNA_F/build/flash-alpha3d/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha3d.elf | grep -E ' (_ebss|_estack)$'
```

## Validación
Pruebas nativas UBSan y sintaxis C en verification/alpha3d. La navegación
real simulada incluye selector y teclado, ambos rangos, slots guardados,
falla de una/ambas adquisiciones, restauración de current_props, marcadores,
5 temas, cambio de vista sin barridos, retorno PC Link. No se añade un buffer
RF complejo. Se agrega una tabla de 201 float (804 B) y pequeño estado para
la segunda curva. No se cambia RF/USB ni estrategia de optimización. El
nuevo tamaño definitivo ARM y funcionamiento físico quedan pendientes.
No hay verificación de pérdida real de registros Flash: observar los
estados HF/VHF antes y después de apagar, sin recalibrar inmediatamente.
Comparar con alpha3b usando carga 50 ohm, cable 10 m y cable largo, ambas
vistas y retorno a Filter Check/S21/NanoVNA Saver. Adaptive Span queda
fuera de alcance: la resolución de cada vista depende de su banda SOL.
