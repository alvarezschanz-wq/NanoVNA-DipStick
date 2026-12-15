# DipStick-F V0.2-S21-alpha4 — extensión experimental para NanoVNA-F original

Base: NanoVNA-DipStick-f-0.1.zip, commit indicado en el archivo original `e69af70724b7abc4de6ca1adeb8793e85fff44a9`. Conserva los avisos y licencias GPL del proyecto. Esta extensión no es una versión oficial del proyecto DipStick. Solo está destinada al NanoVNA-F de primera generación, STM32F103VE, Si5351, TLV320AIC3204 y tres caminos RF; no es para H/H4, F V2, F V3 ni otros modelos. Rango: 50 kHz–1,3 GHz. No se ha probado físicamente ni enlazado con GNU Arm en el entorno de preparación. No se incluye un BIN sin validar.

## Alpha4 — prueba de regresión controlada desde alpha2

Alpha3 queda descartada: en el equipo real empeoró la adquisición desde el arranque. Alpha4 vuelve al código alpha2, conserva exactamente rf_f1.c, si5351_f.c, aic3204_f.c, el almacenamiento S21, el script de enlace y el renderizador. El único cambio funcional es pausar los barridos S11 en Setup/Calibrate/Keypad/Help de S21; la gráfica continúa barriendo S21 y la calibración explícita sigue funcionando. No hay reinicio RF ni recuperación automática. No se promete solucionar el fallo durante MAG/PHASE: este es un ensayo aislado. Antes de probar, reinstalar alpha2 y confirmar que recupera su comportamiento inicial con la misma calibración, rango, puntos y cable THRU. No recalibrar ni borrar slots. Si alpha4 falla, volver a alpha2. Comparar también RAW con un slot vacío si existe (sin guardarlo), S11, teclas frente a táctil, y registrar si el fallo es persistente. No hay compilación ARM ni validación física en este entorno.

## Corrección alpha2 — consumo SRAM (13/12/2026)

La compilación de alpha1 con GNU Arm GCC 14.2.1 en WSL llegó al enlace pero falló la comprobación `less than 6 KB left for the stack`. Alpha2 elimina las tres tablas persistentes nuevas (3 × 201 × 2 × 4 = 4824 bytes). El barrido S21 completo o la referencia ISOLATION pendiente se conserva en `measured[1]`, ya presente y libre en F1. Los datos temporales de adquisición y tracking THRU usan 1608 bytes del buffer gráfico existente a partir del offset 8192, sin solaparse con los primeros 8192 bytes usados para preparar escrituras Flash. No se dibuja entre adquisición y consumo de la tabla temporal. Un barrido abortado no sustituye el último completo. Una calibración corta pone a cero las entradas sin usar. Se evita notificar a un analizador la finalización de un barrido del otro modo al cambiar de pantalla.

No se cambia `measured[0]`, el mapa de Flash, la estructura de slots, el algoritmo de calibración, el DMA, el tamaño de buffer de pantalla ni el script de enlace. Se mantiene la reserva de 6144 bytes para pila. La reducción de 4824 bytes corresponde a los buffers eliminados; el ahorro neto y espacio de pila definitivos se deben comprobar en el ELF ARM de alpha2. No se ha generado un BIN en el entorno de preparación (sin GNU Arm GCC).

Pruebas alpha2: sintaxis C de F1 con/sin S21, simulador F V2 original (0 fallos), pruebas nativas S21 con UBSan incluyendo reutilización real de `spi_buffer`, repintado y reintento THRU, barrido interrumpido, calibración de 21 puntos después de una de 201 y comprobación byte a byte de que `measured[0]` no se modifica. Registros en `verification/`. Las imágenes ilustrativas de alpha1 conservan validez visual; la interfaz no cambió.

## 1. Qué se incorporó

- Advanced > Transmission S21: espacio de trabajo separado, con Start, Stop, Points (21/51/101/201), Cal slot (1–5), Recall range, Calibrate S21 y Live chart.
- Teclado de frecuencia original (kHz/MHz), límites 50 kHz–1300 MHz, Start < Stop. Para mover el rango por encima del Stop actual, cambiar Stop primero; para moverlo por debajo de Start, cambiar Start primero.
- Selección del camino de transmisión mediante el mismo registro de entrada del códec que usa el driver original (IN1 en canal derecho); referencia del canal izquierdo, correlación I/Q, división compleja. Se reutilizan Si5351, I2S/DMA y ganancias existentes. Se descartan 3 ms tras conmutar; S11 vuelve a IN3 y, si falla la conmutación, no publica el barrido como válido. Los barridos S21 solo ocurren en Live chart y no modifican frecuencia0/frequency1/sweep_points ni measured[0] de S11. Al salir del modo de transmisión, se vuelve al barrido habitual S11.
- Asistente de calibración ISOLATION y THRU con ilustraciones, progreso, detección de referencia ausente y comprobación heurística de THRU. Se guarda solo después de ambos pasos válidos. El umbral de THRU (tracking complejo > 1e-5 de magnitud y al menos 6 dB por encima de la fuga medida) se debe validar en el hardware, especialmente en armónicos. No se promete exactitud metrológica.
- Magnitud logarítmica S21 = 20 log10(|S21|), fase principal (−180° a +180°), marcador por teclas o toque; ambas lecturas en el marcador. En fase se cortan saltos de 180°; si hay demasiados saltos, se solicita un rango menor. RAW/NO CAL si el rango no está cubierto por el slot. En rango cubierto, corrección en la grilla exacta o interpolación compleja, sin extrapolación; si la interpolación cruza un cambio de banda de ganancia (270/540/810 MHz), se pide recalibrar. Para máxima precisión usar exactamente el mismo rango y puntos de la calibración y no cambiar cables/adaptadores. El valor de magnitud a señal nula se limita para presentación a −160 dB; no significa un piso de ruido medido.
- Temas, fuentes, colores, teclas y motor gráfico originales. El menú principal permanece sin cambios; Transmission S21 se añade a Advanced. La opción 75 ohm sigue aplicándose solo a las funciones S11; S21 usa 50 ohm.
- El modelo de corrección es de dos términos: `S21 = (M - I)/(T - I)`, donde I es fuga medida con ambos puertos terminados y T es THRU medido. No es SOLT vectorial de 12 términos, no corrige totalmente desadaptaciones de fuente/carga. S11 continúa con su OSL original. S12/S22 no se adquieren; para evaluar la transmisión inversa, invertir físicamente un DUT pasivo/seguro. Esta versión no incorpora retardo de grupo, exportación Touchstone, respuesta conjunta S11/S21 ni cálculo automático de ancho de banda de filtros.

## 2. Flash y compatibilidad

La aplicación está enlazada en `0x08010000`, longitud máxima 176 KiB, hasta `0x0803BFFF`. Se mantiene el linker `NANOVNA_F_V2/link_revc.ld` original: SRAM de 64 KiB y al menos 6 KiB reservados para pila. No se amplía la zona Flash. Se mantienen los 44 KiB originales de DipStick (0x0803C000–0x08046FFF, longitud 0xB000):

| Dirección | Longitud | Uso |
|---|---:|---|
| 0x0803C000 | 0x800 | Configuración existente |
| 0x0803C800 | 0x800 | Saved Results existente |
| 0x0803D000 | 0x2000 | Slot 1 |
| 0x0803F000 | 0x2000 | Slot 2 |
| 0x08041000 | 0x2000 | Slot 3 |
| 0x08043000 | 0x2000 | Slot 4 |
| 0x08045000 | 0x2000 | Slot 5 |

El formato binario S11 `properties_t` mantiene su tamaño (8072 bytes), magic, offset de tablas (28 bytes), cabecera, grilla, estado, términos Ed/Es/Er y algoritmo original de checksum. Las tablas complejas 3 y 4 (ET/EX no usadas en el port S11) guardan tracking e isolation S21 respectivamente. A continuación del checksum original, dentro del relleno del mismo slot, hay un registro S21 de 20 bytes (`magic`, `lo`, `hi`, `points`, `sum`) con validación independiente. S11 y S21 pueden tener grillas distintas en el mismo slot. No se cambia el flag APPLY de S11 ni se inventa un slot S11 cuando solamente existe S21. Al guardar S21 se conservan la cabecera y las tres tablas S11 y se recalcula su checksum si existía una calibración válida. Solo se borran las dos últimas páginas del slot, conservando las primeras dos páginas S11. Al guardar S11 se conservan las tablas y metadatos S21 válidos del slot, luego se verifica ambos registros. La memoria temporal de dibujo se reutiliza durante la escritura y se comprueba el retorno de Flash y el checksum de lectura.

**Advertencia importante:** las tablas comparten dos páginas de Flash. Una pérdida de alimentación, error de Flash o reset durante una escritura puede invalidar una calibración de S11 o S21 en ese slot; no hay journal ni copia redundante. No se garantiza conservación ante cortes ni ante el comportamiento del cargador de firmware, que no se ensayó. Antes de actualizar conservar el BIN original y, si se dispone de acceso SWD de lectura y se conocen los pines/condiciones eléctricas de la placa, hacer una copia de `0x0803C000` de longitud `0xB000` con una herramienta como STM32CubeProgrammer. No cambiar option bytes, no hacer mass erase, no desbloquear protección de lectura si está activa. El primer ensayo de calibración S21 debe utilizar un slot sin calibración S11 valiosa; realizar con alimentación estable. El firmware v0.1 puede leer S11 después de una escritura S21 correcta porque se conserva su estructura; si se vuelve a v0.1 y se recalibra un slot, su rutina original borrará las tablas S21 y el trailer de ese slot. Se mantiene fuera de las escrituras previstas el bootloader y el área stock de fábrica que el README F1 ubica en `0x08078000`.

## 3. Compilación recomendada en Windows 10/11

Instalar WSL2 + Ubuntu. En PowerShell como administrador:

```powershell
wsl --install -d Ubuntu
```

Reiniciar si Windows lo solicita y abrir Ubuntu. En su terminal:

```bash
sudo apt update
sudo apt install -y build-essential gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi unzip
arm-none-eabi-gcc --version
arm-none-eabi-objcopy --version
make --version
```

Extraer el ZIP completo y entrar en la raíz del código (no solamente copiar NANOVNA_F). Puede trabajarse desde `/mnt/c/...`, o preferentemente copiar el ZIP a la carpeta personal de Ubuntu y descomprimirlo allí. No se necesitan Arduino IDE, PlatformIO, STM32CubeIDE, ChibiOS ni Keil para este port. Se incluyen en el árbol dependencias de otros targets que no se usan en F1. VS Code + extensión WSL son opcionales para editar.

Desde la raíz del proyecto:

```bash
make -C NANOVNA_F clean
make -C NANOVNA_F test-s21
make -C NANOVNA_F dipstick
```

Se generan:

```
NANOVNA_F/build/NanoVNA-F_DipStick-V0.2-S21-alpha4.bin
NANOVNA_F/build/NanoVNA-F_DipStick-V0.2-S21-alpha4.elf
NANOVNA_F/build/NanoVNA-F_DipStick-V0.2-S21-alpha4.map
```

**Atención:** `make` sin `dipstick` genera el firmware de diagnóstico de hardware, no el firmware de medición. Para comprobar el resultado:

```bash
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.2-S21-alpha4.elf
stat -c '%n %s bytes' NANOVNA_F/build/NanoVNA-F_DipStick-V0.2-S21-alpha4.bin
arm-none-eabi-objdump -h NANOVNA_F/build/NanoVNA-F_DipStick-V0.2-S21-alpha4.elf
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.2-S21-alpha4.elf | grep -E ' (_ebss|_estack)$'
```

El BIN debe ser menor o igual a 180224 bytes (176 KiB), la primera sección vectorial a partir de 0x08010000. La restricción de pila está comprobada por el script de enlace (si no se cumple, el enlace falla). No flashear si falla el enlace o si las direcciones/tamaños no coinciden. Se puede construir la variante S11-only con `make -C NANOVNA_F dipstick S21=0` (salida V0.1); no se ha verificado que el BIN sea idéntico bit a bit al publicado. El comando `explorer.exe .` desde Ubuntu permite ver los archivos del proyecto en el explorador de Windows.

## 4. Instalación y pruebas físicas propuestas

1. Guardar los archivos de recuperación de la versión original del fabricante (`update.bin` y `update.all`) y el binario DipStick v0.1 que ya funciona. Confirmar que se conoce el procedimiento de retorno del modelo F1. Copiar calibraciones si es posible según sección 2.
2. Renombrar únicamente el BIN de la compilación válida S21 a `update.bin`. Apagar, mantener la tecla central al encender, copiar al disco de actualización que aparece, esperar a que termine la copia, expulsar si corresponde y apagar/encender. Seguir el procedimiento del README original. Nunca escribir este BIN en 0x08000000 ni efectuar borrado global; el bootloader lo coloca a 0x08010000.
3. **Antes de calibrar S21**, comprobar arranque, About, pantalla táctil, temas, menú, calibraciones S11 existentes y medición de 50 ohm (comparar con v0.1). Abrir Advanced > Transmission S21, comprobar navegación y salir; volver a medir S11.
4. Seleccionar un slot sin S11 importante. Empezar con 1–30 MHz o un rango corto dentro de HF y 101 puntos. Dos cargas de 50 ohm, una en cada puerto, no conectadas entre sí: ISOLATION > MEASURE. Después conectar un THRU corto/conocido entre ambos puertos, sin cargas: THRU > MEASURE. Debe indicar Saved and verified. Usar ese cable/plano de referencia durante la medición. No conectar transmisores activos ni tensiones a los puertos.
5. Sin cambiar el THRU, medir magnitud cercana a 0 dB y fase cercana a 0°. Probar atenuadores conocidos de 3/6/10/20 dB, un filtro conocido y un cable de longitud conocida. Un atenuador de 10 dB ideal presenta S21 ≈ −10 dB. Comparar fase y magnitud con firmware stock; comprobar el signo y el retardo esperado en cables. Verificar aislamiento con las cargas. No deducir rango dinámico de un valor puntual de pantalla.
6. Reiniciar, elegir el mismo slot, Recall range; verificar que CAL OK persiste. Volver a S11 y comparar de nuevo. Tras pasar HF, repetir VHF, UHF y 1–1,3 GHz; primero calibrar en rangos estrechos y no cruzar zonas armónicas mediante interpolación. Usar los 201 puntos si el DUT cambia rápido. Probar cada modo, navegación táctil y teclas, abortar un barrido y observar que no aparecen resultados parciales.
7. Si hay fallos, registrar About, revisión de hardware si se conoce, frecuencia, cantidad de puntos, estado de calibración, pantalla, valores S11/S21 antes y después y, si es posible, resultados con el firmware stock. Volver a v0.1 o stock si el equipo no funciona correctamente. No recalibrar un slot S11 valioso para solucionar un fallo de S21.

## 5. Comprobaciones efectuadas en PC

- Sintaxis C con GCC nativo de los archivos modificados para F1 con y sin `DT_F1_S21`.
- Simulador original de F V2: ALL PASSED (sin flag S21; comprueba que los cambios compartidos no afectan esa compilación simulada).
- `make -C NANOVNA_F test-s21`: tests nativos de la implementación de matemáticas, almacenamiento Flash simulado y espacio de trabajo S21 con UBSan; carga de slots originales S11, independencia de grillas, preservación de cabecera y tablas S11, checksum, corrupción, aborto de barrido, ausencia de receptor, modo sin calibrar, rendering 201 puntos y fase con saltos. Las imágenes de ejemplo son señales sintéticas, no capturas del instrumento físico.
- No se ha probado la conmutación real del codec, las ganancias en S21, el tiempo de estabilización, el signo de fase en el hardware, la precisión, el espacio final tras enlace ARM ni el cargador de actualización. El entorno no disponía de arm-none-eabi-gcc y no pudo resolver los repositorios Debian para instalarlo. La primera compilación en WSL y las pruebas físicas son condiciones de aceptación, no se ha generado ni certificado un BIN.

## 6. Cambios de archivos

Nuevos: `NANOVNA_F/s21_math.h`, `s21_store.h`, `s21_ui.h`, `tools/sim/s21_f1_test.c`. Modificados: `NANOVNA_F/Makefile`, `rf_f1.c`, `NANOVNA_F_V2/rf.h`, `dipstick.c`, `vna_modules/dt_ui.c`, `dt_screens.h`, `dt_screens.c`. La mayor parte está protegida con `DT_F1_S21`. Los drivers originales `si5351_f.c`, `aic3204_f.c`, el linker, el código de hardware de pantalla/touch, las fuentes y las funciones originales de calibración OSL no se modificaron.
