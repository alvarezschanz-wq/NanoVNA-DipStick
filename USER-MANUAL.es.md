# DipStick-F RF Toolbox — Manual de usuario

**Firmware v0.4.0 · NanoVNA-F original (primera generación, STM32F103VE)**

Compilación independiente de LU1WBA. Reportar problemas en [RF Toolbox](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues).

[English](USER-MANUAL.md) · [Proyecto](README.es.md) · [Compilación e instalación](BUILD.md) · [Validación y límites](VALIDATION.md)

Este manual desarrolla la operación de las herramientas incorporadas, desde la conexión y calibración hasta la medición e interpretación de los resultados. Está dirigido a quienes utilizan el instrumento por primera vez, radioaficionados y técnicos de RF. Todas las pantallas incluidas son **ejemplos simulados generados por el simulador nativo del firmware**, con datos de RF sintéticos. No son fotografías, especificaciones de exactitud ni resultados de ensayos físicos. Las fotografías del equipo real se encuentran en el README del proyecto.

## Índice

1. [Primeros pasos](#1-primeros-pasos)
2. [Controles y navegación](#2-controles-y-navegación)
3. [Calibración y almacenamiento](#3-calibración-y-almacenamiento)
4. [Transmission S21](#4-transmission-s21)
5. [PC Link (USB)](#5-pc-link-usb)
6. [Filter Check universal](#6-filter-check-universal)
7. [TDR gráfico](#7-tdr-gráfico)
8. [Ejemplos prácticos de medición](#8-ejemplos-prácticos-de-medición)
9. [Resolución de problemas](#9-resolución-de-problemas)
10. [Limitaciones y soporte](#10-limitaciones-y-soporte)

## 1. Primeros pasos

RF Toolbox incorpora mediciones vectoriales de transmisión directa, adquisición asistida por computadora vía USB, caracterización automática de filtros y análisis gráfico de reflexiones en función de la distancia. Las herramientas originales de DipStick (Antenna Check, Multi-band Scan, Tune Mode, SWR Chart, Cable Check, Smith Chart, R + jX Chart y Coax Test) se mantienen. Su operación detallada queda fuera del alcance de este manual; consultar la [documentación original](README-UPSTREAM.md).

**Compatibilidad:** exclusivamente NanoVNA-F v1 original con STM32F103VE. No instalar en F V2/V3, H ni H4. Consultar [BUILD.md](BUILD.md) antes de instalar o actualizar.

### Conexiones y precauciones

| Elemento | Función |
|---|---|
| PORT 1 (CH0) | Excitación de RF y medición de reflexión S11; conexión del cable para TDR. |
| PORT 2 (CH1) | Recepción de la señal transmitida para S21. |
| Pantalla táctil | Entradas de menú, teclas virtuales, teclado numérico y marcador. |
| Tres mandos físicos | Controles direccionales y botón central; el firmware los trata como un mando de navegación y selección. |
| USB de datos | Comunicación PC Link con NanoVNA Saver o cliente serie. |

Utilizar estándares de calibración de 50 Ω y adaptadores adecuados. Desconectar transmisores, equipos energizados, polarizaciones de CC y fuentes externas de RF antes de conectar el dispositivo bajo ensayo (DUT). Nunca conectar directamente un transmisor activo a ninguno de los puertos. No asumir límites de potencia o tensión de entrada; consultar la documentación del hardware. Mantener alimentación estable al guardar calibraciones. Conservar un firmware funcional y, si se dispone de un método validado, un respaldo de calibraciones.

| Necesidad | Herramienta |
|---|---|
| Impedancia, ROE o pérdida de retorno de antena | Herramientas S11 originales |
| Ganancia/pérdida y fase de una red pasiva de dos puertos | Transmission S21 |
| Análisis de respuesta en frecuencia en computadora | PC Link (USB) |
| Corte, ancho de banda, rechazo o forma de filtro | Filter Check |
| Localización de reflexiones en coaxiales | TDR Analyzer |

<img src="doc/rf-toolbox/manual/about-v040.png" width="220" alt="v0.4.0 About (simulador)">

La pantalla About de la versión final conserva los créditos y licencias originales, la versión y el diagnóstico de batería; no muestra códigos QR promocionales.

Los ejemplos de distancia en metros presuponen Settings → Units = Metric. Las pantallas de medición sin cambios conservan ilustraciones anteriores del simulador; las nuevas pantallas de menús, unidades y estados SOL se generan con RC4.

## 2. Controles y navegación

La interfaz combina menús y herramientas de medición a pantalla completa. Desde el menú principal, abrir **RF Toolbox** para acceder a Transmission S21, PC Link y TDR Analyzer; Filter Check se encuentra dentro de Transmission S21. Cada pantalla dispone de sus propias teclas virtuales en el borde inferior. Leer siempre la etiqueta, porque su ubicación y acción pueden variar según el contexto.

| Menú principal | Menú RF Toolbox |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/main-menu-rc4.png" width="240" alt="Menú principal simulado"> | <img src="doc/rf-toolbox/manual/rf-toolbox-rc4.png" width="240" alt="Menú RF Toolbox simulado"> |

| Acción | Pantalla táctil | Mandos físicos |
|---|---|---|
| Seleccionar una fila | Tocar la fila: se abre o cambia inmediatamente. | Mover el resaltado con las teclas direccionales y pulsar el botón central. |
| Desplazarse por un menú | `UP` / `DOWN` cuando estén disponibles. | Teclas direccionales; mantener pulsadas para repetir en las vistas compatibles. |
| Volver | `BACK`, `MENU` o `SETUP`, según pantalla. | Pulsación prolongada del botón central en la interfaz normal. |
| Cambiar vista o página | `PHASE`, `MAG`, `RESULTS`, `WIDTHS`, `DETAIL`, `GRAPH` o `VIEW`. | Pulsación corta central en la correspondiente pantalla de medición. |
| Mover marcador | Tocar el gráfico o sus flechas. | Teclas direccionales; mantener pulsadas para avanzar repetidamente. |
| Ayuda contextual | Tocar la parte izquierda del título/barra de estado en pantallas compatibles. | Utilizar la pantalla táctil. |

El sentido de los mandos físicos depende de la orientación de pantalla y de **Settings → Jog direction**. La entrada de frecuencias utiliza teclado táctil; la pulsación corta central acepta el número ingresado en MHz. PC Link es una pantalla modal especial: se sale con el botón físico central, no mediante la navegación táctil normal. En calibraciones o adquisiciones TDR sincrónicas, dejar finalizar la operación en curso.

La barra superior informa batería y estado de calibración. BAT4 detecta el divisor al encender; el porcentaje usa una estimación de tensión filtrada y About muestra BAT RAW instantáneo, divisor x2/x11,1, PA15, PC0, VDDA, ADC y REF. Una lectura inválida se indica con `--%`. Dejar unos 45–60 s después de conectar o desconectar USB para que se estabilice el indicador; no es un instrumento preciso de estado de carga. No modificar el hardware basándose en este diagnóstico. `CAL OK` indica que existe una calibración adecuada para el contexto actual; no garantiza exactitud. `NO CAL` / `RAW` indica que la corrección correspondiente no está disponible o está desactivada. S11, S21 y TDR tienen criterios diferentes.

### 2.1 Unidades y navegación coherentes

En **Settings → Units → CHANGE**, seleccionar Metric (m) o Imperial (ft). La preferencia se conserva al apagar. Cable Check, Coax Test, tabla de pérdidas (dB/100 m o dB/100 ft) y TDR utilizan esta preferencia. No hay selectores M/FT locales. Cable Check conserva una equivalencia secundaria. Coax Test conserva la longitud física al convertir; STEP sigue la unidad elegida (máximo físico 999,9 m). No se necesita recalibrar al cambiar unidades. Los cálculos TDR siguen en SI. La salida BACK/MENU está a la derecha; PC Link se cierra con el botón físico central.

| Settings — Metric | Settings — Imperial | TDR en pies |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/settings-metric-rc4.png" width="210" alt="Metric"> | <img src="doc/rf-toolbox/manual/settings-imperial-rc4.png" width="210" alt="Imperial"> | <img src="doc/rf-toolbox/manual/tdr-ft-rc4.png" width="210" alt="TDR en pies"> |

En Antenna Check y Tune Mode, STARTER y NO CAL indican lecturas orientativas en gris, sin GOOD/OK/HIGH, estrellas ni recomendaciones de ajuste. Tune Mode desactiva corrección si no existe SOL que cubra la frecuencia y la recupera al volver a una cubierta. En Calibrate, la cabecera sigue el preset seleccionado y los colores indican disponibilidad de SOL guardada. BAND ONLY identifica la calibración específica de banda. Cancelar una SOL con BACK recupera la grilla y la SOL guardada coincidente anterior sin escribir Flash; si no puede recuperarla, deja la corrección desactivada. No se modifica la asignación de slots.

| NO CAL | STARTER | Calibrate |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/antenna-nocal-rc4.png" width="210" alt="NO CAL"> | <img src="doc/rf-toolbox/manual/antenna-starter-rc4.png" width="210" alt="STARTER"> | <img src="doc/rf-toolbox/manual/sol-presets-rc4.png" width="210" alt="Estados SOL"> |

## 3. Calibración y almacenamiento

### 3.1 ¿Qué calibración necesito?

| Herramienta | Calibración requerida |
|---|---|
| S11 / funciones originales | OPEN, SHORT, LOAD (SOL) en PORT 1, para el rango requerido. |
| S21 y Filter Check | ISOLATION y THRU de dos puertos, con slot y grilla S21 seleccionados. |
| PC Link (RAW por defecto) | Calibración realizada en la aplicación de PC. |
| PC Link (`cal on`) | SOL S11 completa activa y registro S21 seleccionado, ambos cubriendo todo el barrido solicitado. |
| TDR | SOL del usuario guardada en las grillas exactas de los presets admitidos. Una calibración inicial/importada (starter) o una SOL arbitraria de banda estrecha no basta. |

La calibración establece el plano de referencia. Incluir los adaptadores y cables que se mantendrán entre el instrumento y el DUT. Evitar mover o alterar conexiones luego de calibrar; repetir la calibración si cambian. La referencia nominal de las nuevas funciones es 50 Ω; el ajuste original de 75 Ω no modifica el modelo S21.

### 3.2 Presets SOL y slots S21

Abrir **Main Menu → Calibrate**. Seleccionar un preset y pulsar `START` para comenzar el asistente SOL. El preset determina automáticamente el rango y el lugar de guardado; no es un selector genérico de archivos.

| Preset SOL / etiqueta de menú | Rango | Slot interno | Número en menú S21 para la misma área |
|---|---|---:|---:|
| HF all bands | 1,5–31 MHz | 0 | 1 |
| VHF / UHF | 45–475 MHz | 1 | 2 |
| LoRa / 33cm | 800–1000 MHz | 2 | 3 |
| 1 to 1.3 GHz | 1000–1300 MHz | 3 | 4 |
| TDR ULTRA (slot 4) o This band only | 45–1300 MHz o banda actual | 4 | 5 |

**Importante:** el menú S21 numera los cinco slots del 1 al 5, mientras que la etiqueta TDR ULTRA emplea la numeración interna desde cero (`slot 4`). Los registros S11 y S21 son lógicamente independientes y pueden tener grillas distintas, pero comparten almacenamiento físico Flash. Un guardado normal conserva el otro registro válido; una escritura fallida o interrumpida puede invalidar cualquiera de ellos. Una nueva calibración sustituye el registro correspondiente del slot elegido. No apagar durante la escritura. Para aprender S21, elegir inicialmente un slot sin calibraciones valiosas.

| Selección de preset SOL | Primer paso SOL |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/sol-presets-rc4.png" width="240" alt="Presets SOL simulados"> | <img src="doc/rf-toolbox/manual/sol-open.png" width="240" alt="Calibración OPEN simulada"> |

### 3.3 Realizar una calibración SOL

1. Seleccionar el preset deseado. Para la operación habitual de TDR, calibrar **HF all bands** y **VHF / UHF**. El asistente utiliza 201 puntos en estos presets.
2. Colocar el estándar OPEN en el plano de referencia de PORT 1 y pulsar `MEASURE`. Esperar el paso siguiente.
3. Sustituir OPEN por SHORT; pulsar `MEASURE`. Repetir con la carga LOAD de 50 Ω.
4. Si aparece una advertencia, revisar el estándar y la conexión. Usar `MEASURE AGAIN` o `REDO OPEN`, según corresponda; no utilizar `IGNORE` como procedimiento habitual.
5. Luego del último paso válido el equipo calcula y guarda la calibración. Comprobar que no se indique error de guardado; `REDO` repite el asistente. Volver con `MENU`.
6. Verificar con una carga independiente conocida, cuando sea posible. El guardado correcto no garantiza la calidad de los estándares ni del plano de referencia.

Para la calibración ancha opcional de TDR, ver [sección 7.5](#75-vista-ultra-opcional). La calibración S21 se realiza desde su propio menú.

## 4. Transmission S21

### 4.1 Qué mide

S21 es el coeficiente complejo de transmisión directa desde PORT 1 hacia PORT 2. La magnitud en dB es `20 log10(|S21|)` y la fase se expresa en grados. En un atenuador pasivo adaptado, −10 dB representa una pérdida de inserción de 10 dB. El equipo no mide directamente S12 ni S22. En un DUT pasivo y seguro, invertirlo físicamente permite medir la transmisión directa en el sentido opuesto; recalibrar si cambia la conexión de referencia.

Conexión: `PORT 1 ── DUT ── PORT 2`. Emplear un THRU de referencia corto y adecuado, con los mismos adaptadores durante calibración y medición. No conectar amplificadores energizados ni transmisores sin aislamiento y protección de entrada adecuados.

### 4.2 Configurar el barrido

Desde **Main Menu → RF Toolbox → Transmission S21**, abrir `S21 SETUP`.

| Configuración | Teclado de frecuencia |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/s21-setup.png" width="240" alt="Configuración S21 simulada"> | <img src="doc/rf-toolbox/manual/s21-keypad.png" width="240" alt="Teclado S21 Start simulado"> |

| Campo | Operación |
|---|---|
| `Start` / `Stop` | Abrir el teclado, ingresar el número con punto decimal y pulsar `kHz` o `MHz` para aceptar. `BACK` cancela; la flecha de borrado elimina el último carácter. Rango válido: 50 kHz–1300 MHz, Start < Stop. |
| `Points` | Cada selección alterna 21 → 51 → 101 → 201 → 21. Más puntos mejoran el muestreo en frecuencia, pero aumentan el tiempo. |
| `Cal slot` | Alterna entre 1 y 5. Elegir el registro a utilizar o sustituir. |
| `Recall range` | `Saved` recupera Start, Stop y Points del registro elegido. `Empty` indica que no hay registro S21 válido. |
| `Calibrate S21` | `OK` indica que hay registro guardado que cubre el rango; `Needed` indica lo contrario. Abre la calibración. |
| `Live chart` | Abre la medición continua de magnitud/fase S21. |
| `Filter Check` / `Filter type` | Abre y configura el analizador de filtros (sección 6). |

Si ambos nuevos extremos quedan por encima del rango actual, introducir primero Stop; si quedan por debajo, introducir primero Start. Ejemplo: para 4,431–4,433 MHz, ingresar `4.431` y `MHz` en Start, y `4.433` y `MHz` en Stop, respetando el orden válido. Con N puntos el intervalo nominal es `(Stop − Start)/(N − 1)`; las frecuencias reales son enteras en Hz. En filtros estrechos conviene usar 201 puntos y cubrir ambos flancos.

### 4.3 Calibración de transmisión en dos pasos

Definir el rango final, la cantidad de puntos y el slot; seleccionar `Calibrate S21`.

| Paso 1 — ISOLATION | Paso 2 — THRU |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/s21-isolation.png" width="240" alt="Asistente ISOLATION con dos cargas independientes"> | <img src="doc/rf-toolbox/manual/s21-thru.png" width="240" alt="Asistente THRU con puertos conectados"> |

1. **ISOLATION:** terminar PORT 1 y PORT 2 por separado con dos cargas de 50 Ω. No unir los puertos. Pulsar `MEASURE` o el botón central brevemente. Esperar `DONE` y el paso siguiente.
2. **THRU:** retirar ambas cargas. Unir PORT 1 y PORT 2 mediante el trayecto THRU de referencia. Pulsar nuevamente `MEASURE`. Mantener estable esa configuración.
3. Cuando ambas adquisiciones son válidas, el firmware guarda y verifica el registro S21 seleccionado. `Saved and verified` y los dos pasos completados indican éxito. Pulsar `CHART` o botón central para abrir el gráfico; `BACK` regresa a Setup.
4. Verificar el THRU antes de insertar el DUT: magnitud cercana a 0 dB y fase cercana a 0° respecto a la calibración. Probar un atenuador conocido si está disponible. Si la comprobación falla, revisar conexiones y recalibrar.

`BACK` antes de completar correctamente THRU no guarda el nuevo registro. El mensaje `Weak THRU: check cable / loads` indica una referencia insuficiente: corregir la conexión y repetir THRU. Si aparece `Flash save failed. Retry THRU.`, repetir con alimentación estable y verificar el registro guardado tras reiniciar si el problema persiste.

El equipo aplica `S21 = (M − I)/(T − I)`, con M respuesta compleja medida, I aislamiento y T THRU. Es una corrección de tracking/aislamiento de transmisión directa, no una SOLT completa de 12 términos. No corrige totalmente la desadaptación de fuente y carga. Se prefiere calibrar sobre la grilla exacta. Se admite interpolación dentro del rango, pero puede rechazarse si atraviesa los cambios de ganancia de 270/540/810 MHz; recalibrar sobre la grilla de medición. No se extrapola fuera del rango guardado.

### 4.4 Gráfico en vivo y marcador

Conectar el DUT en lugar del THRU. Abrir `Live chart` si no se está midiendo. La curva se actualiza con barridos completos.

| S21 LOGMAG | S21 PHASE | Sin calibrar (RAW) |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/s21-logmag.png" width="200" alt="Magnitud calibrada simulada"> | <img src="doc/rf-toolbox/manual/s21-phase.png" width="200" alt="Fase calibrada simulada"> | <img src="doc/rf-toolbox/manual/s21-raw.png" width="200" alt="Transmisión RAW simulada"> |

El ejemplo calibrado simulado muestra una respuesta compleja constante, aproximadamente −5,1 dB y −26,6°, no la curva de un filtro real. La zona superior indica frecuencia del marcador y magnitud o fase; debajo se presenta la otra variable. Ambas vistas emplean los mismos datos S21.

| Tecla | Acción |
|---|---|
| `PHASE` / `MAG` | Alternar fase/magnitud; también pulsación corta central. |
| Flechas o toque en el gráfico | Desplazar el marcador a una frecuencia muestreada. |
| `SETUP` | Volver a S21 SETUP; también pulsación prolongada central. |

La fase se presenta en el intervalo ±180°. El gráfico evita unir artificialmente los saltos de fase; si aparece `Too many phase wraps: narrow span`, reducir el rango y recalibrar. RAW sirve para una inspección preliminar de forma, no para informar pérdidas calibradas. El piso numérico de −160 dB no especifica el rango dinámico del equipo. El gráfico S21 local no proporciona retardo de grupo ni parámetros inversos.

## 5. PC Link (USB)

### 5.1 Conectar y medir con NanoVNA Saver

PC Link entrega temporalmente a la computadora el control de las frecuencias y adquisición de datos. En este modo no hay barridos autónomos locales ni escrituras Flash. S11 y S21 se adquieren secuencialmente sobre la misma grilla solicitada, no de manera simultánea.

<img src="doc/rf-toolbox/manual/pc-link.png" width="240" alt="Pantalla PC Link simulada">

1. Si se utilizará la corrección del instrumento, seleccionar antes el slot S21 y comprobar que la SOL deseada esté activa. Para el uso habitual con Saver, dejar la corrección a cargo de la PC.
2. Abrir **RF Toolbox → PC Link (USB)**. Conectar un cable USB **de datos** a la computadora. La pantalla muestra instrucciones de conexión y salida; se suspende la interfaz local normal.
3. Abrir NanoVNA Saver, seleccionar el nuevo puerto serie (COM en Windows; habitualmente CDC ACM en Linux) y conectar. Se verificó funcionalmente Saver 0.7.3; otras versiones pueden diferir.
4. Ingresar Start/Stop en Saver dentro de 50 kHz–1300 MHz. Comenzar con un barrido único. El equipo admite 2–201 puntos por segmento; Saver puede combinar varios segmentos (se ensayaron 10 y 20). Más segmentos incrementan el tiempo de adquisición.
5. Para medir calibrado, utilizar el procedimiento de calibración de Saver con los estándares y planos de referencia adecuados, siguiendo la documentación de su propia interfaz. Elegir las gráficas S11 y/o S21 y guardar/exportar según las prestaciones de Saver. Recalibrar si el cambio de rango o conexiones lo requiere.
6. Para medir continuamente utilizar la opción de barrido continuo de Saver. Detener la adquisición antes de desconectar. Desconectar desde Saver, retirar el USB y pulsar el **botón físico central** para retornar a RF Toolbox. Retirar el cable por sí solo no abandona la pantalla modal. En operación normal no hace falta reiniciar.
El mismo protocolo PC Link 0.3.0 permite usar [DipDesk RF Toolbox RC1](https://github.com/alvarezschanz-wq/DipDesk), con corrección en la PC. Detener el barrido, pulsar DISCONNECT, desconectar el USB y pulsar el botón físico central. La recuperación de RC5 integrada en v0.4.0 descarta los resultados remotos y reinicializa solamente el subsistema RF al salir; no altera los registros locales de calibración. Esperar el retorno al menú RF Toolbox antes de medir. Si aparece "RF restart failed", documentarlo, reintentar PC Link o reiniciar y reportar la secuencia.


### 5.2 Elegir una única estrategia de corrección

| Estrategia | Ajuste PC Link | Aplicación de PC |
|---|---|---|
| Recomendada: corrección en PC | `cal off` (RAW), por defecto al entrar o reiniciarse USB. | Calibrar y aplicar corrección en Saver. |
| Corrección en instrumento (avanzada) | `cal on` mediante un cliente serie. Requiere SOL activa no starter y slot S21 seleccionado, ambos cubriendo el rango. | No aplicar otra corrección. |

Evitar la doble corrección. `cal on` es un comando de protocolo, no una opción táctil independiente. Un reset USB restaura RAW: comprobar el estado antes de utilizar la corrección local. Para desarrollo avanzado en PC, utilizar un solo cliente serie a la vez; cerrar o cambiar de aplicación puede reiniciar la conexión. Una SOL local activa no corrige automáticamente un barrido PC Link en RAW.

> **Saver 0.6.8/0.7.3:** [incidencia #866](https://github.com/NanoVNA-Saver/nanovna-saver/issues/866), reportada por N2EME. Un cero complejo válido puede desactivar silenciosamente la corrección S21 en PC. Verificar un THROUGH nuevo próximo a 0 dB y un atenuador independiente después de calibrar. El parche local superó ensayos Windows/USB; no se presupone incorporado oficialmente. No alterar ceros ni duplicar correcciones. S21 autónomo calibrado es una alternativa.

### 5.3 Diagnóstico serie (opcional)

Enviar comandos ASCII terminados en CR o LF, esperando el prompt `ch> `. Utilizar una terminal solamente con Saver desconectado. Una prueba breve es:

```text
ping
cal
scan 4431000 4433000 101
frequencies
data 0
data 1
```

| Comando | Significado |
|---|---|
| `ping` / `help` / `version` / `info` | Comprobación de conexión e información del protocolo/equipo. Los identificadores de protocolo no son el número de la versión pública. |
| `scan start stop points` | Adquiere ambos canales; frecuencias enteras en Hz, 2–201 puntos, grilla estrictamente creciente. Esperar el prompt. |
| `frequencies` | Una frecuencia por línea para la grilla actual. |
| `data 0` / `data 1` | Componentes real e imaginaria de S11 / S21 tras un barrido completo correcto. |
| `cal`, `cal off`, `cal on` | Consultar o elegir modo de corrección; no escribe calibraciones. |

`ERR: no complete scan` requiere realizar un barrido correcto antes de pedir datos. Los errores de RF/calibración descartan el barrido fallido. No se ofrecen comandos remotos de guardado Flash, adquisición de calibración, captura de pantalla ni ajuste de ancho de banda. Consultar el [proyecto NanoVNA Saver](https://github.com/NanoVNA-Saver/nanovna-saver) para las instrucciones propias de la aplicación.

## 6. Filter Check universal

### 6.1 Finalidad y configuración

Filter Check analiza la magnitud de transmisión directa medida y obtiene características del filtro sin cálculos manuales con marcadores. Utiliza la configuración y calibración S21, no la SOL S11. Abrir **RF Toolbox → Transmission S21** para acceder a S21 SETUP. Seleccionar `Filter type` y luego abrir `Filter Check` desde esa pantalla.

<img src="doc/rf-toolbox/manual/filter-setup.png" width="240" alt="Configuración Filter Check simulada en AUTO">

1. Conectar y calibrar S21 según la sección 4. En un filtro estrecho, localizar primero la respuesta con un barrido preliminar más amplio, luego elegir un rango que cubra las transiciones necesarias y recalibrar con 201 puntos.
2. Seleccionar `Filter type` para alternar `AUTO → LPF → HPF → BPF → BRF → AUTO`.
3. Seleccionar la fila `Filter Check` para abrir el gráfico. Seleccionar solamente el tipo no inicia la medición. El gráfico se actualiza con barridos completos.
4. Si aparece `AUTO unclear. Select type.`, ajustar el rango o elegir el tipo conocido. La selección manual no inventa los cruces faltantes.

| Tipo | Forma de respuesta necesaria dentro del rango medido |
|---|---|
| LPF — paso bajo | Banda de paso en el extremo inferior y rechazo en el superior. |
| HPF — paso alto | Rechazo en el extremo inferior y banda de paso en el superior. |
| BPF — paso banda | Una banda de paso entre dos regiones de rechazo. |
| BRF — rechazo de banda/notch | Dos bandas de paso alrededor de una región rechazada. |
| AUTO | Clasifica conservadoramente la forma observada, no la topología del circuito. Requiere suficientes muestras, contraste y margen en los extremos. |

| LPF | HPF | BPF | BRF |
|:---:|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/filter-lpf-graph.png" width="180" alt="LPF simulado"> | <img src="doc/rf-toolbox/manual/filter-hpf-graph.png" width="180" alt="HPF simulado"> | <img src="doc/rf-toolbox/manual/filter-bpf-graph.png" width="180" alt="BPF simulado"> | <img src="doc/rf-toolbox/manual/filter-brf-graph.png" width="180" alt="BRF simulado"> |

Son respuestas sintéticas sobre una misma grilla de ejemplo; sus frecuencias no corresponden a un LPF o HPF físico ensayado.

### 6.2 Navegar las páginas de resultados

El gráfico presenta la curva S21, marcador de frecuencia, umbral relativo de −3 dB y región sombreada si es válida. En BRF se sombrea la banda de rechazo; en los otros tipos, la porción de banda de paso dentro del rango. Las flechas o un toque desplazan el marcador.

| Gráfico | Resumen | Anchos / cortes | Detalle |
|:---:|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/filter-bpf-graph.png" width="180" alt="Gráfico BPF"> | <img src="doc/rf-toolbox/manual/filter-bpf-page2.png" width="180" alt="Resumen BPF"> | <img src="doc/rf-toolbox/manual/filter-bpf-page3.png" width="180" alt="Anchos BPF"> | <img src="doc/rf-toolbox/manual/filter-bpf-page4.png" width="180" alt="Detalle BPF"> |

Pulsar `RESULTS → WIDTHS → DETAIL → GRAPH` sucesivamente, o el botón físico central en cada paso. `SETUP` retorna a S21 SETUP desde cualquier página. El marcador se mueve únicamente en el gráfico, no en las tablas. Todas las páginas emplean los datos del barrido en vivo; pueden actualizarse con nuevas adquisiciones, de modo que conviene mantener el DUT y las conexiones estables al registrar las distintas pantallas.

### 6.3 Interpretar todos los resultados

En LPF/HPF/BPF el analizador toma como referencia el mayor S21 observado; en BRF utiliza el menor de los dos máximos de las bandas de paso a ambos lados del notch. Un corte de −3 dB significa 3 dB por debajo de esa referencia, no necesariamente −3 dB absolutos en el gráfico. Los cruces se interpolan entre puntos medidos adyacentes; no hay extrapolación. Cruces múltiples o faltantes pueden invalidar un resultado.

| Etiqueta en pantalla | Interpretación |
|---|---|
| Peak freq / Peak S21 | Frecuencia y nivel en dB del mayor valor de transmisión muestreado. |
| Min S21 / Notch freq | Menor transmisión muestreada; frecuencia del notch cuando existe una región BRF válida. |
| Insertion loss / Best ins. loss | Opuesto del S21 máximo en dB, únicamente con calibración S21. En un DUT pasivo normalmente resulta una pérdida positiva. |
| Ref. S21 | Nivel de referencia observado utilizado para los umbrales relativos. |
| Cutoff −3 dB / Cut −X dB | Frecuencia de cruce LPF/HPF a la atenuación indicada respecto a la referencia. |
| Low / High −3 dB | Frecuencias inferior y superior de cruce BPF/BRF. |
| Center −3 dB | Punto medio aritmético `(f_inf + f_sup)/2`; no necesariamente coincide con el pico o notch. |
| BW −3/−6/−20/−40/−60 dB | Ancho de paso BPF o de rechazo BRF al nivel indicado; requiere ambos cruces. |
| Loaded Q eq. / Notch Q eq. | Q equivalente `centro/BW_3dB`, redondeado a entero; requiere suficiente muestreo. No es el Q descargado del resonador. |
| Shape 60/6 | Solo BPF: `BW_60dB/BW_6dB`; cercano a 1 indica flancos más abruptos. |
| Notch depth / Rel. rejection | Diferencia entre referencia y mínimo muestreado. No equivale al rango dinámico ni rechazo absoluto del instrumento. |
| Ripple (80%) / Ripple low/high | Variación pico a pico en el 80% interior de la(s) banda(s) de paso observada(s), excluyendo bordes; requiere al menos tres muestras. |
| Low/High dB/dec, dB/oct | Magnitud de la pendiente media entre cruces −3 y −20 dB, en dB por década/octava. Flanco no disponible o inaplicable: N/A. |

`N/A` es un resultado significativo, no un cero. Puede indicar rango o muestreo insuficiente, múltiples cruces, piso numérico o pérdida de inserción sin calibrar. El recorte `Floor -160 dB` es numérico, no un piso de rechazo medido. En BRF el ancho puede disminuir a niveles de mayor profundidad; no interpretarlo como ancho BPF.

**Ejemplo simulado resuelto:** el resumen BPF anterior muestra pico y centro en 4.432.000 Hz, S21 máximo de −10,00 dB, pérdida de inserción de 10,00 dB y ancho a −3 dB de 80 Hz. El umbral relativo de −3 dB es −13 dB; Q equivalente = 4.432.000/80 = 55.400. Son valores sintéticos que ilustran la interpretación, no especificaciones medidas del filtro CW.

### 6.4 Referencia de pantallas para otros tipos de filtros

| Tipo | Resumen | Cortes / anchos | Detalle |
|---|:---:|:---:|:---:|
| LPF | <img src="doc/rf-toolbox/manual/filter-lpf-page2.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-lpf-page3.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-lpf-page4.png" width="160"> |
| HPF | <img src="doc/rf-toolbox/manual/filter-hpf-page2.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-hpf-page3.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-hpf-page4.png" width="160"> |
| BRF | <img src="doc/rf-toolbox/manual/filter-brf-page2.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-brf-page3.png" width="160"> | <img src="doc/rf-toolbox/manual/filter-brf-page4.png" width="160"> |

## 7. TDR gráfico

### 7.1 Qué muestra el TDR

La reflectometría gráfica en el dominio del tiempo transforma muestras uniformes de S11 complejo en una respuesta de magnitud impulsional pasabanda en función de la distancia. Permite localizar discontinuidades reflectantes, como conectores, cambios de impedancia, circuitos abiertos y cortocircuitos. No es un TDR de escalón que muestre directamente impedancia en función de distancia, ni diferencia abierto y corto mediante magnitud solamente.

El eje horizontal indica distancia a lo largo del cable en metros o pies, calculada a partir del retardo de ida y vuelta: `distancia = c × VF × retardo / 2`. VF es el factor de velocidad del cable, una fracción de la velocidad de la luz. Un VF incorrecto escala proporcionalmente la distancia. El eje vertical indica magnitud impulsional normalizada en dB, no ROE ni impedancia local.

### 7.2 Preparar el equipo y el cable

1. Guardar SOL del usuario para **HF all bands** y **VHF / UHF** (sección 3). TDR no interpola calibraciones ni utiliza registros starter. Se necesita al menos una grilla guardada compatible; dos permiten una comprobación cruzada.
2. Desconectar el cable de los equipos energizados en ambos extremos. Conectar el extremo cercano a PORT 1 en el plano calibrado. Dejar el extremo lejano en una condición conocida si se mide un cable de referencia; una carga adaptada puede producir una reflexión final poco visible.
3. Abrir **RF Toolbox → TDR Analyzer**. La pantalla de configuración se titula `TDR CHECK`. Leer `HF OK`, `VHF OK`, `ULTRA OK` o el estado de ausencia/opcional; indican disponibilidad de calibraciones, no el estado del cable.

| TDR CHECK | Selector de coaxial | Teclado VF personalizado |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/tdr-setup.png" width="220" alt="Configuración TDR simulada"> | <img src="doc/rf-toolbox/manual/tdr-coax.png" width="220" alt="Selector de coaxial simulado"> | <img src="doc/rf-toolbox/manual/tdr-vf.png" width="220" alt="Teclado VF simulado"> |

| Tecla | Acción |
|---|---|
| `COAX` | Abre lista de cables. Tocar el tipo o resaltarlo y pulsar `SELECT` / central. El preset aporta VF; verificarlo con la ficha del cable real. |
| `CUSTOM` | Ingresar dos dígitos (p. ej. `66` significa 0,66). Rango 0,30–0,99. `OK` guarda; `CANCEL` sale sin cambios; la flecha permite borrar. |
| `MEASURE` | Inicia las adquisiciones calibradas o permanece en Setup si ninguna es válida. El botón central también inicia desde la configuración normal. |
| `BACK` | Retorna a RF Toolbox. |

Valores de la biblioteca: RG-58 0,66; RG-8X 0,78; RG-213 0,66; LMR-240 0,84; LMR-400 0,85; RG-174 0,66; RG-316 0,69; RG-6 0,85; RG-59 0,66. El VF real varía según fabricante y construcción.

La selección de cable/VF se comparte con Cable Check y puede guardarse como configuración. TDR utiliza la unidad global de Settings → Units en distancia, resolución y ejes de las vistas completas y ampliadas. La adquisición no escribe calibraciones ni guarda curvas en Flash.

### 7.3 Auto Range y las vistas

El instrumento adquiere automáticamente las grillas guardadas compatibles, restaura las propiedades S11 activas anteriores después de cada barrido y conserva los resultados válidos en RAM. No existe un ajuste Start/Stop de frecuencia en TDR. La vista inicial se selecciona por una comparación conservadora de respuestas HF y VHF; no es una estimación de longitud ni un detector de aliasing. Puede trabajar con una sola banda válida; las faltantes o fallidas se omiten.

| Vista | SOL requerida | Rango de frecuencias | Resolución nominal | Alcance mostrado |
|---|---|---|---:|---:|
| OVERVIEW | HF (slot 0) | 1,5–31 MHz | 3,35 m | 335,36 m |
| DETAIL | VHF/UHF (slot 1) | 45–475 MHz | 0,23 m | 23,01 m |
| ULTRA (opcional) | SOL ancha (slot 4) | 45–1300 MHz | 0,079 m | 7,88 m |

Valores para VF 0,66 y 201 puntos de calibración. Resolución nominal `c × VF/(2 × ancho de banda)` y alcance mostrado `c × VF/(4 × paso de frecuencia)`; este último es la mitad de la distancia periódica. El gráfico siempre presenta 201 muestras de visualización. Su separación no equivale a capacidad real de resolver discontinuidades; la ventana Hann ensancha los picos, y la atenuación y efectos del hardware limitan el alcance y resolución útiles. Para igual cantidad de puntos, mayor ancho de banda mejora resolución nominal pero reduce alcance.

| OVERVIEW — ejemplo 10 m | DETAIL — ejemplo 10 m | OVERVIEW — ejemplo 100 m |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/tdr-overview-short.png" width="215" alt="Cable simulado de 10 m, vista Overview"> | <img src="doc/rf-toolbox/manual/tdr-detail.png" width="215" alt="Cable simulado de 10 m, vista Detail"> | <img src="doc/rf-toolbox/manual/tdr-overview-long.png" width="215" alt="Cable simulado de 100 m, vista Overview"> |

Los ejemplos de 10 m corresponden al mismo cable simulado en dos escalas. El de 100 m es otro cable sintético; no esperar que DETAIL cubra esa distancia sin ambigüedad. El marcador puede moverse manualmente; la estimación de pico no garantiza la longitud real.

### 7.4 Leer el gráfico y navegar

| Indicador / tecla | Significado |
|---|---|
| `DISTANCE` | Posición del marcador sobre el cable. Inicialmente se sitúa en la reflexión muestreada más intensa de cada vista, que no necesariamente es el extremo. |
| `DISTANCE~` | Estimación parabólica local válida de un máximo; tres decimales no implican exactitud milimétrica. |
| `IMPULSE dB` | Magnitud impulsional en el marcador. Mayor nivel indica reflexión más intensa; pérdidas y reflexiones múltiples dificultan la interpretación cuantitativa. |
| `VF`, `Res~`, extremo derecho | Factor de velocidad elegido, resolución espacial nominal y límite de distancia mostrado. |
| `PEAK` | Busca el máximo muestreado de la vista/ventana actual. |
| `ZOOM` | Amplía alrededor del marcador; ver 7.6. |
| `<` / `>` (zoom), toque en gráfico o teclas físicas | Mover marcador. |
| `VIEW` | Alterna bandas disponibles almacenadas en RAM sin adquirir RF de nuevo. Pulsación corta central también alterna. Si hay una sola banda válida, VIEW se sustituye por SCAN. |
| `SCAN` | Adquiere nuevamente todas las bandas disponibles y sustituye las curvas previas. Usar esta tecla táctil para repetir la medición incluso cuando hay una sola vista. |
| `BACK` | Desde zoom vuelve a la vista completa sin barrer; desde vista completa retorna a TDR CHECK. También pulsación prolongada central. |

Comparar siempre OVERVIEW antes de interpretar un pico de corto alcance. Una reflexión más allá del alcance DETAIL/ULTRA puede plegarse (aliasing) dentro de la vista. La reflexión de conexión cercana a cero puede ocultar cables cortos. Un extremo adaptado puede no producir una reflexión final visible; la ausencia de pico no demuestra que el cable esté bien ni que termine allí. Las pérdidas pueden ocultar defectos lejanos. Verificar con cables conocidos y comprobaciones independientes. Cambiar cable o VF requiere nueva medición; al volver a ingresar a la herramienta se descartan las curvas anteriores.

### 7.5 Vista ULTRA opcional

Es una vista experimental de corto alcance, no necesaria para la operación habitual del TDR. Requiere SOL propia del usuario de **45–1300 MHz**. Utilizar solamente con estándares adecuados, una carga independiente de verificación y conocimiento del mayor riesgo de errores en alta frecuencia y aliasing. No implica exactitud centimétrica garantizada.

1. Abrir **Main Menu → Calibrate → TDR ULTRA (slot 4)**. Pulsar `START`.
2. Si el slot 4 contiene otra SOL (`This band only`), el asistente advierte y requiere `CONFIRM`. Pulsar `MENU` para cancelar si se desea conservar esa calibración. El reemplazo inverso también requiere confirmación. Los demás presets SOL ocupan slots distintos.
3. Realizar OPEN/SHORT/LOAD según sección 3. Luego de guardar, volver a TDR CHECK y comprobar `ULTRA OK`.
4. Pulsar `MEASURE`. Si otras bandas calibradas tienen éxito, la vista inicial permanece en OVERVIEW o DETAIL; usar `VIEW` para acceder a ULTRA. Si ULTRA es la única vista válida, se muestra directamente.

| Advertencia de slot compartido | ULTRA — cable simulado de 5 m |
|:---:|:---:|
| <img src="doc/rf-toolbox/manual/sol-conflict.png" width="230" alt="Confirmación simulada del slot compartido"> | <img src="doc/rf-toolbox/manual/tdr-ultra.png" width="230" alt="Vista ULTRA simulada de cable de 5 m"> |

### 7.6 Estimación de picos y zoom matemático

Elegir la vista apropiada y comparar OVERVIEW para detectar posibles ecos plegados. `PEAK` busca el máximo muestreado; para seleccionar otro eco, tocar el gráfico o mover las teclas físicas. `DISTANCE~` indica una estimación parabólica local en dB válida.

Pulsar `ZOOM`: se adquiere nuevamente solo la banda seleccionada con su SOL exacta y se evalúa una ventana de cuatro resoluciones nominales. Otro `ZOOM` reduce a una resolución nominal sin nueva adquisición RF; pulsaciones adicionales recentran esa ventana mínima. La escala vertical es automática: comparar valores numéricos en dB y no alturas entre escalas. En zoom, `PEAK` busca el máximo local de la ventana, `<`/`>` mueven el marcador y `BACK` retorna a la vista completa del mismo espectro. Salir del zoom antes de cambiar de banda o realizar SCAN. Mantener el DUT sin cambios. Ante `Zoom failed - retry`, revisar conexiones y calibración y reintentar; se conserva la curva anterior.

| Vista completa | Zoom 1 | Zoom 2 |
|:---:|:---:|:---:|
| <img src="doc/rf-toolbox/manual/tdr-rc3-full.png" width="210" alt="Vista completa simulada"> | <img src="doc/rf-toolbox/manual/tdr-rc3-zoom1.png" width="210" alt="Zoom 1 simulado"> | <img src="doc/rf-toolbox/manual/tdr-rc3-zoom2.png" width="210" alt="Zoom 2 simulado"> |

Ejemplo sintético de 1,04 m. Para VF 0,66 en ULTRA y 201 muestras de pantalla, el paso en Zoom 2 es aproximadamente 0,394 mm, **no** resolución física ni exactitud. La resolución nominal sigue siendo 7,88 cm; la ventana Hann ensancha el impulso. Los ecos múltiples, dispersión, pérdidas y VF limitan la estimación.

En el ensayo exp3 de un RG-58 de 4,65 m, se observaron ecos finales de aproximadamente −8,6 dB abierto, −9,5 dB en corto y −22 dB con carga de 50 Ω. Una carga real puede dejar una reflexión residual. Esos niveles son magnitudes impulsionales, no return loss puntual. Abierto y corto ideales tienen igual magnitud y fase opuesta; no se distinguen inequívocamente en esta pantalla. Ver [fotografías y validación](verification/rc03/exp3-hardware.md).

## 8. Ejemplos prácticos de medición

### A. Filtro paso banda estrecho de CW

Comenzar con un filtro pasivo conocido alrededor de 4,432 MHz. En S21 SETUP elegir 4,431–4,433 MHz y 201 puntos (paso nominal de 10 Hz). Calibrar en la grilla exacta, conectar el DUT y utilizar `Live chart` para localizar la banda de paso. Elegir `BPF` o `AUTO`, abrir `Filter Check` y registrar pico, extremos −3 dB, ancho y Q equivalente. Si no hay cruces −20/−60 dB, ampliar el rango y recalibrar; no ampliar tanto que se pierda muestreo en la banda estrecha. Los ejemplos BPF de la sección 6 son sintéticos y muestran el procedimiento, no las especificaciones del filtro CW real.

### B. Filtro paso bajo pasivo

Elegir un rango desde bastante por debajo del corte previsto hasta dentro de la banda de rechazo, sin superar 1300 MHz. Calibrar S21, seleccionar LPF y medir. Revisar referencia y `Cutoff -3 dB`; avanzar con `WIDTHS` (la página se titula FILTER CUTS en LPF) y `DETAIL` para consultar la pendiente superior. Para HPF aplicar el procedimiento inverso, incluyendo la banda de paso superior.

### C. Coaxial de longitud conocida

Utilizar el VF de la ficha real (p. ej., 0,66), un cable conocido de 10 m y extremo lejano desconectado/abierto. Calibrar HF y VHF/UHF, conectar el extremo cercano a PORT 1, seleccionar VF y `MEASURE`. Comparar OVERVIEW y DETAIL con `VIEW`. Mover el marcador al mismo eco plausible; registrar VF, resolución nominal y distancia observada. Repetir con carga conocida en el extremo lejano para comprobar el cambio de reflexión. Una discrepancia requiere revisar VF, plano de referencia, aliasing o calibración, no aceptar ciegamente el pico más alto.

### D. Barrido de filtro CW desde PC

Ingresar a PC Link en RAW, conectar Saver y ajustar 4,431–4,433 MHz. Comenzar con un segmento, calibrar desde la PC y luego ensayar varios segmentos si se requiere. Comparar S21 calibrado de Saver y medición autónoma con planos de referencia equivalentes. Guardar resultados en Saver. Detener, desconectar, retirar USB y pulsar central para retomar el uso autónomo. No comparar valores de pérdida RAW y calibrados como si fueran equivalentes.

## 9. Resolución de problemas

| Síntoma / mensaje | Causa probable y acción |
|---|---|
| S21 `Needed`, `NO CAL` o `RAW` | Registro ausente o fuera del rango. Revisar slot, Recall range o calibrar en grilla exacta. |
| `Weak THRU: check cable / loads` | Puertos no unidos, cable defectuoso o tracking insuficiente. Revisar conexión y repetir THRU. |
| `Receiver / reference error`, `Invalid calibration` | Fallo de adquisición o corrección. Revisar conexiones, reintentar, verificar THRU y recalibrar si persiste. |
| `Recalibrate on this frequency grid` | Interpolación en transición de ganancia o calibración inválida. Utilizar grilla exacta. |
| Teclado S21 rechaza frecuencia | Unidad/límites incorrectos o Start ≥ Stop. Ingresar extremos en orden válido. |
| `Widen span or reduce points` | Menos intervalos enteros de Hz que puntos−1. Ampliar rango o reducir puntos. |
| `AUTO unclear` / cruces faltantes o múltiples | Ajustar rango, aumentar puntos, elegir tipo conocido; no forzar resultado inválido. |
| Insertion loss N/A | RAW o dato inválido. Calibrar S21 y comprobar cobertura y adquisición. |
| Rechazo cercano al piso | Piso numérico, fuga o ruido. No afirmar rango dinámico medido a partir de ese valor. |
| No aparece puerto USB | Entrar a PC Link, revisar cable de datos y reconocimiento/permisos del puerto serie. Probar otro cable/puerto. |
| Saver no conecta | Cerrar otros clientes serie; elegir puerto correcto; comprobar `ping` por separado. Usar versión de Saver ensayada. |
| `ERR: calibration unavailable for range` | Con `cal on` ambos registros deben cubrir la grilla. Recalibrar o usar `cal off` y calibrar en PC. |
| `ERR: RF or calibration error; scan discarded` | Barrido fallido. Comprobar conexiones RF, calibración y límites, luego repetir. |
| PC Link permanece en pantalla al retirar USB | Comportamiento esperado: pulsar botón físico central para regresar a RF Toolbox. |
| `HF missing`, `VHF missing`, `ULTRA optional` | SOL guardada requerida ausente/no válida. Calibrar el preset exacto; ULTRA no es obligatorio. |
| TDR `No valid sweep - retry` | Fallo en adquisición de banda o transformación. Revisar calibración, conexiones y alimentación, repetir. |
| Pico TDR a distancia inesperada | VF, plano, reflexión de conexión, alias lejano o ecos múltiples. Comparar OVERVIEW, verificar cable conocido y repetir. |
| `One band only` | Solo una banda produjo curva válida. Utilizable con precaución adicional; restaurar otras SOL para comparar. |
| Pérdida de calibración o error al guardar | Revisar alimentación, slot y estándar; no sobrescribir reiteradamente registros valiosos. Recalibrar solo el afectado e informar fallos reproducibles. |

## 10. Limitaciones y soporte

RF Toolbox v0.4.0 es una versión funcional estable, no una certificación metrológica. La calibración S21 corrige tracking/aislamiento; Filter Check caracteriza la forma muestreada; TDR es una respuesta impulsional pasabanda con ancho de banda finito, aliasing e incertidumbre de VF. El desempeño ULTRA opcional no ha sido caracterizado cuantitativamente. Los algoritmos HPF/BRF cuentan con pruebas nativas; no se afirma haber ensayado físicamente todos esos filtros. Consultar [VALIDATION.md](VALIDATION.md) para evidencia y límites.

Para informar un problema reproducible, registrar revisión de hardware, identificador de firmware en Settings → About, herramienta, rango/puntos/slot, estado CAL o RAW, estándares y DUT, VF/vista cuando corresponda, pasos exactos y resultado esperado/observado. Adjuntar foto o exportación segura si ayuda. No publicar dumps privados de calibración ni datos personales ajenos al problema. Informar en los Issues de este fork independiente si están habilitados.

Créditos: [AUTHORS.md](AUTHORS.md). Se conservan las contribuciones de NanoVNA-DipStick y de la comunidad NanoVNA. [GNU GPL v3](LICENSE).
