# DipStick-F v0.4-RF-Toolbox-alpha2b — diagnóstico de acceso al menú

Base: ZIP alpha2-COMPLETO (derivado de RC1). No se elimina ningún archivo. Esta revisión sustituye las instrucciones de compilación/carga de LEEME-UNIVERSAL.md; la metodología de filtros no cambia. El operador informó enlace ARM correcto pero ausencia de ambas opciones de Filter Check en el equipo. **La causa física no se ha reproducido:** el código alpha2 original contiene las opciones en S21 Setup, no una entrada independiente en Advanced. El nuevo ensayo de navegación con dt_ui.c real confirmó que la ruta original funciona en simulación. No se atribuye el problema al usuario ni al bootloader sin evidencia.

## Cambios mínimos

- Nueva fila 06 Filter Check / RF Toolbox en Advanced. Abre S21 Setup y selecciona Filter type. Se conservan Transmission S21, PC Link y la entrada Filter Check dentro de S21 Setup. Elegir tipo, rango, puntos, slot; abrir Filter Check. Los modos AUTO, LPF, HPF, BPF, BRF y las páginas existentes no cambian.
- Arranque: texto **RF Toolbox V0.4-RFa2b** durante la pantalla de señal. About (Settings) muestra V0.4-RFa2b. USB version/info permanecen tal como RC1 por compatibilidad con Saver; no usar esos comandos como identificador de esta revisión.
- Guard de grilla con comprobación de n, rango y conversión explícita de tipos: corrige -Wsign-compare informado. No cambia los parámetros válidos.
- Nuevo test-navigation: compila el dt_ui.c real y ejecuta su dispatcher de eventos, toque, jog y dibujo. Los dispositivos, RF y almacenamiento de esta prueba son simulados; la prueba de almacenamiento real en RAM emulada se mantiene en test-s21. Prueba también la ruta original, botones de resultados, modo S21 y entrada a PC Link. El modal USB y RF físico no se ejecutan en este simulador.
- prepare-update: genera un único update.bin a partir del ELF alpha2b, compara con el BIN compilado y verifica cuatro cadenas identificadoras. SHA256SUMS.txt registra su huella. No escribe en el instrumento. No prueba que el bootloader haya programado el contenido.

## Compilación y carga inequívoca

Descomprimir en una carpeta nueva. Conservar el BIN RC1 validado. En WSL desde raíz:

```sh
set -e
make -C NANOVNA_F clean
make -C NANOVNA_F test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha2b.elf
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha2b.elf | grep -E ' (_ebss|_estack)$'
```

La imagen a cargar es exclusivamente `NANOVNA_F/build/flash-alpha2b/update.bin`. `SHA256SUMS.txt` en esa carpeta. No usar el objetivo `make` a secas (hardware check), no usar update.all, no borrar Flash. Copiar mediante procedimiento de actualización previamente validado, esperar fin de copia, apagar/encender. No recalibrar por el fallo de menú. Verificar primero el texto de arranque y About. Si no aparece el identificador, no modificar código RF: verificar el archivo copiado/bootloader. Si aparece el identificador pero no la entrada 06, documentar fotos de About, Advanced y S21 Setup. La simulación no confirma el contenido de la Flash física. Si falla, volver al BIN RC1 conocido.

## Verificaciones

`verification/alpha2b/native-tests.log`: pruebas nativas pasaron. `baseline_navigation.log`: ensayo de alpha2 original con dt_ui real y fixture de navegación; las dos filas aparecen y el toque abre la gráfica. `syntax.log`: sintaxis integrada con -Werror=sign-compare (GCC anfitrión). `comparison.txt`: archivos críticos idénticos a RC1, algoritmo y páginas de filtros idénticos a alpha2. Las dos PNG se obtuvieron durante la prueba real del dispatcher. No se dispone de GNU ARM GCC aquí; no se ha ejecutado prepare-update con un ELF ARM ni se ha generado el binario. Se requiere enlace en WSL. Los límites 176 KiB Flash y 6 KiB de pila se mantienen. El enlace de alpha2 informado: text 174312, data 140, bss 55928, aproximadamente 5772 B libres de Flash, 9468 B de RAM hasta el final antes de alineación, 3324 B sobre la pila mínima. No son cifras de alpha2b. Pendientes: tamaño/enlace, carga y navegación física, estabilidad S11/S21/USB y validación metrológica de filtros. No avanzar con otras herramientas hasta confirmar esta revisión.
