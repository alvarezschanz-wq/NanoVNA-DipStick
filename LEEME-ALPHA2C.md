# DipStick-F v0.4-RF-Toolbox-alpha2c — límite real de actualización F1

**Esta nota sustituye las instrucciones y el presupuesto de Flash de las revisiones anteriores.** Base: alpha2b completo. No cambia los algoritmos, el menú ni las pantallas de Filter Check, excepto la identificación de versión. No modifica RF, USB, calibraciones ni bootloader.

## Causa probable de la ausencia de Filter Check

El bootloader publicado del NanoVNA-F v1 define FLASH_APP_SIZE = 0x28000 (163840 B, 160 KiB), con inicio de aplicación 0x08010000. En `update_fw()` si el archivo es mayor que FLASH_APP_SIZE, se cierra y se salta a RUN_APP sin programar ni eliminar update.bin. En caso de éxito el código elimina update.bin. Referencias:
- https://github.com/flyoob/NanoVNA-F_Boot/blob/master/Inc/main.h
- https://github.com/flyoob/NanoVNA-F_Boot/blob/master/Src/main.c

Nuestro linker anterior permitía 176 KiB. Alpha2b informó text=174480, data=140, bss=55928. text+data=174620 B, unos 10780 B por encima del límite del bootloader. Confirmar longitud efectiva mediante `stat -c %s` del archivo. Esto explica que se genere un BIN correcto pero se ejecute la versión anterior. No se ha leído el bootloader instalado en el instrumento, por lo que la causa física aún debe confirmarse.

## Cambios

- Linker específico `NANOVNA_F/link_dipstick_f1.ld`: 160 KiB, 0x08010000..0x08037FFF. Se deja sin uso el tramo 0x08038000..0x0803BFFF. No se mueve ningún slot/configuración a otra dirección. Pila mínima 6 KiB; SRAM 64 KiB. El linker de F V2 no se modifica.
- Optimización `-Os` para dipstick.c (aplicación, interfaz y matemáticas), dt_screens.c y dt_gfx.c; -O2 para rf_f1.c, si5351_f.c, aic3204_f.c, hw.c, startup.c, usb_cdc.c y fuentes. Sin LTO, sin fast-math. Se modifica el código máquina de las unidades optimizadas, por lo que se requiere regresión física de la aplicación. No se modifican los archivos de los drivers.
- Verificación del tamaño real del BIN, MSP y vector de reset mediante check_f1_image.py. El archivo de actualización se crea solo si pasan los controles, y también se verifican las marcas de versión. La comprobación no demuestra programación física.
- Warning de golden.h: almacenamiento de nombre 64 B en vez de 48 B (solo simulador de PC). Fechas del ZIP normalizadas para evitar archivos con fecha futura. Si Windows/WSL todavía presentan diferencia horaria, comprobar `date`, corregir el reloj y ejecutar `find . -type f -exec touch {} +` desde la raíz de la nueva copia antes de compilar.
- Identificación de arranque/About V0.4-RFa2c; identificación USB inalterada.

## Compilar y cargar

Desde la raíz de una carpeta nueva, WSL, GCC ARM y Python 3 instalados:

```
make -C NANOVNA_F clean
make -C NANOVNA_F test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
stat -c '%s bytes' NANOVNA_F/build/flash-alpha2c/update.bin
```

Si alguna prueba o enlace falla, no cargar nada. Si no cabe en 160 KiB, enviar salida completa del linker y el MAP; no ampliar la región, no eliminar calibraciones, no truncar el BIN. No está garantizado que la optimización baste: no se dispone de GNU Arm GCC ni de newlib ARM aquí y no pudo instalarse por falta de acceso de red. No se entrega binario ARM. Los tests nativos no demuestran que quepa ni que se ejecute sobre el STM32.

Solo usar el archivo `NANOVNA_F/build/flash-alpha2c/update.bin` generado y validado, con tamaño <= 163840 B. Conservar RC1. Si quedó un update.bin rechazado en el disco virtual, retirar únicamente ese archivo antes de copiar el nuevo; no borrar otros archivos, no usar update.all ni modificar bootloader. Apagar/encender según el procedimiento conocido, observar la programación y comprobar el texto V0.4-RFa2c y About antes de buscar Filter Check. Advanced > Filter Check; también en S21 Setup. Si el identificador no aparece, no seguir modificando los menús. Verificar si el update.bin permanece tras reiniciar (en el código del fabricante, se borra después del camino de actualización exitosa). Confirmar S11, S21, PC Link antes de validar parámetros de filtros.

## Pruebas disponibles

Las pruebas nativas de matemática, interfaz, S21, USB y navegación completa bajo -Os pasaron sin warnings observados en este entorno. El verificador de imágenes se ensayó con una imagen sintética del tamaño máximo y con tamaños/vectores/marcas incorrectos. No es una prueba de ELF ARM real. Se verificaron sintácticamente las unidades de aplicación con GCC anfitrión. El límite real de memoria y la ejecución física de alpha2c permanecen pendientes.
