# DipStick-F V0.3-USB-alpha1b — prueba de enlace CDC

Base: V0.3-USB-alpha1 (derivada de V0.2-S21-alpha4), NanoVNA-F v1 STM32F103VE, 50 kHz–1300 MHz. No usar en F V2 ni en otros modelos.

**Experimental, sin prueba física ni enlace completo GNU ARM en el entorno de desarrollo.** No permite todavía medir desde NanoVNA Saver. No se simulan ni se inventan datos RF. Mantener el binario alpha4 anterior disponible para volver atrás.

## Objetivo de esta etapa

Validar enumeración USB Full Speed, creación de COM en Windows, apertura CDC ACM, transferencias IN/OUT, paquetes fraccionados, comandos ASCII y reconexión. Los comandos `help`, `version`, `info` y `ping` terminan en CR o LF; el indicador de fin de respuesta es `ch> `; no hay eco. Los demás comandos se rechazan, incluyendo `scan`, `cal`, `data`, `save`.

## Diseño

- Menú Advanced > PC Link (USB test), con pantalla del motor y las fuentes originales. La UI se queda estática mientras el enlace está activo; batería mostrada al entrar, no se actualiza.
- El receptor no ejecuta barridos durante la sesión. El periférico RF no se reinicia ni se apaga; puede continuar emitiendo a la última frecuencia. No conectar al puerto 2 una fuente activa sin respetar los límites eléctricos del instrumento.
- USB por sondeo, sin interrupciones ni RTOS. EP0 control 64 bytes; EP1 OUT/IN bulk 64 bytes; EP2 IN interrupt 8 bytes, sin notificaciones asíncronas en esta etapa. PMA propia (512 bytes), sin compartir buffers RF/gráficos. Parser acotado, sin malloc ni printf.
- No se modifica el código de RF, I2S, DMA, almacenamiento, matemática S21, script de enlace, reloj, startup, motor gráfico ni bootloader. Los cambios de integración se condicionan por DT_F1_USB. El modo USB no llama a rutinas de escritura Flash; el firmware local conserva sus escrituras normales.
- Reloj USB: conserva la configuración de alpha4 (PLL 73,728 MHz / 1,5 = 49,152 MHz), fuera de la especificación nominal de 48 MHz. El usuario confirma USB operativo con stock; esto NO garantiza enumeración con este driver. No cambiar reloj ni RF en esta etapa.
- Corrección alpha1b: en PCB rev 2.2, R14 (1,5 kΩ) conecta D+ a PC10, no a VDD. Se configura PC10 como salida push-pull baja durante 100 ms; PA11/PA12 quedan como entradas flotantes; se inicializa USB y recién entonces PC10 pasa a alto. Al salir PC10 queda bajo y se restauran los modos de PA11/PA12. No se fuerza PA12 como salida. El firmware stock (Src/main.c, MY_USBDP_IO_Init) configura PC10 alto. No se cambia el árbol de reloj ni los descriptores, el parser o el protocolo. El resultado físico todavía no está confirmado.
- VID/PID 0483:5740, reutilizado del proyecto NanoVNA para prueba privada de laboratorio. No representa una autorización de ST para distribuir un producto USB. El descriptor de producto es DipStick-F USB1; Windows puede mostrar un nombre genérico o previamente almacenado. No tiene descriptor de serie único en esta etapa.

## Compilación (Ubuntu/WSL)

Desde la raíz de esta carpeta, con las herramientas instaladas para alpha4:

```
make -C NANOVNA_F clean
make -C NANOVNA_F test-s21
make -C NANOVNA_F test-usb
make -C NANOVNA_F dipstick
```

Archivo: `NANOVNA_F/build/NanoVNA-F_DipStick-V0.3-USB-alpha1b.bin`.

Antes de cargar, comprobar el ELF con:

```
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.3-USB-alpha1b.elf
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.3-USB-alpha1b.elf | grep -E ' (_ebss|_estack)$'
```

El linker conserva límite de aplicación 176 KiB y mínimo 6 KiB de pila. No eliminar las comprobaciones. Si falla el enlace, compartir salida y MAP. `make -C NANOVNA_F dipstick USB=0` compila la variante alpha4 sin módulo USB; conservar además el binario alpha4 real previamente validado.

## Prueba física en Windows

1. Cargar mediante procedimiento conocido de update.bin/bootloader original; no tocar update.all ni el bootloader. Mantener copia de alpha4. Verificar S11/S21 sin recalibrar.
2. Con el cable USB desconectado, entrar a Advanced > PC Link (USB test). Conectar el cable de datos al puerto USB-C y abrir Administrador de dispositivos. Buscar COM en Puertos (COM y LPT), o registrar código de error y hardware IDs si aparece un dispositivo desconocido.
3. PuTTY en modo Serial, COM correspondiente, 115200 8N1, flow control None, eco local Force on si se quiere ver lo escrito. El baud rate es virtual. Pulsar Enter, debe responder `ch> `; enviar `help`, `version`, `info`, `ping`. No abrir NanoVNA Saver todavía.
4. Alternativamente, en PowerShell Windows, desde la raíz del proyecto:

```
py -m pip install pyserial
py tools/pc/test_usb.py --list
py tools/pc/test_usb.py COM5 --count 100
```

Cambiar COM5 por el puerto real, cerrar PuTTY y otras aplicaciones que lo tengan abierto. Se prueban identificación, fragmentación, agrupación y 100 pings consecutivos.

5. Desenchufar USB, pulsar tecla física central para volver a Advanced. Comprobar S11 y S21 y repetir la entrada/salida varias veces. Probar además desconectar y reconectar cable mientras PC Link permanece activo. No recalibrar por un fallo de USB.

## Pruebas realizadas

`verification/usb_alpha1b_tests.log`: pruebas nativas UBSan del parser, descriptores, lógica de control EP0, estado bulk y regresión S21; comprobación de sintaxis del módulo USB. Las pruebas nativas no reproducen los GPIO, el reloj ni las transferencias físicas USB. `verification/usb_alpha1b_comparison.txt`: comparación con USB-alpha1. Los registros alpha1 previos se conservan como antecedentes. No se ha generado el .bin: se requiere compilar en WSL.

Si Windows no muestra un COM, comprobar también Administrador de dispositivos > Controladoras USB (un dispositivo desconocido es evidencia de detección física, aunque no de enumeración). Puede compararse con `Get-PnpDevice -PresentOnly | Where-Object { $_.InstanceId -like 'USB*' } | Format-Table Status,Class,FriendlyName,InstanceId -AutoSize` antes y después. Si no aparece ningún cambio, comprobar D+ en reposo y el estado de PC10, o verificar que el mismo cable enumera con el bootloader sin escribir archivos. Si aparece error de descriptor, investigar reloj/EP0 y capturar eventos USB. No tocar el RF ni recalibrar por un fallo USB.


## Fase siguiente (no incluida)

Una vez validado USB, implementar protocolo de NanoVNA Saver según su código actual y el de stock, grilla común y dos barridos S11/S21 consecutivos, sin escrituras Flash remotas, con comprobación de cobertura de calibración. Definir contrato de RAW/calibrado y comportamiento de cancelación/reconexión antes de agregar comandos de barrido.

Referencias: ST RM0008, USB FS device; ChibiOS USBv1 y usbcfg.c incluidos en el repositorio; esquema NanoVNA-F PCB rev 2.2; firmware stock https://github.com/flyoob/NanoVNA-F .
