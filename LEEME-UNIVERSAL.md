# DipStick-F v0.4-RF-Toolbox-alpha2 — Filter Check universal

Base: archivo completo NanoVNA-DipStick-F-V0.3.0-RC1(1).zip proporcionado por el operador. Esta distribución reemplaza la actualización por parche anterior: se integra directamente sobre RC1, no necesita alpha1 ni apply_update.py. RC1 se conserva como referencia funcional S11/S21/USB. Alpha2 es experimental; no es una versión validada físicamente ni certificada metrológicamente.

## Construcción e instalación

Descomprimir en una carpeta independiente. En WSL (Ubuntu), desde su raíz, con las mismas herramientas GNU Arm que RC1:

```sh
make -C NANOVNA_F clean
make -C NANOVNA_F test-filter test-s21 test-usb
make -C NANOVNA_F dipstick
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha2.elf
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha2.elf | grep -E ' (_ebss|_estack)$'
```

Salida prevista: `NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha2.bin`. Se conserva el linker de 176 KiB de aplicación y 64 KiB SRAM, con 6 KiB mínimos entre _ebss y _estack. No eliminar esas restricciones. Guardar el BIN de RC1 validado. Usar el procedimiento de carga previamente ensayado con update.bin, sin borrado completo de Flash ni modificación del bootloader. No se entrega BIN: no se dispone de GNU Arm GCC completo en este entorno; el enlace y las cifras de memoria definitivas quedan pendientes.

`make -C NANOVNA_F clean` seguido de `make -C NANOVNA_F dipstick FILTER=0` deshabilita Filter Check. El nombre y versión interna de la variante sin filtro vuelven a USB-alpha2. USB=0 conserva la variante autónoma S21-alpha4. Con la herramienta activa, About indica V0.4-RFa2; el protocolo y la identificación USB de RC1 permanecen intactos deliberadamente para preservar compatibilidad. No usar esta distribución en modelos distintos del NanoVNA-F v1.

## Uso

Advanced > Transmission S21 > S21 SETUP. Configurar Start y Stop (ahora se muestran en Hz enteros), Points (21/51/101/201), Cal slot. Seleccionar Filter type para alternar AUTO / LPF / HPF / BPF / BRF. Abrir Filter Check. El tipo se conserva en RAM durante la sesión, no se escribe en Flash. El rango debe contener al menos n-1 Hz. La calibración S21 conserva el método existente: ISOLATION (dos cargas de 50 ohm, puertos separados) y THRU (cable entre puertos). Seleccionar el rango y slot correctos antes de calibrar. Conectar el filtro entre los puertos. No conectar fuentes RF activas sin respetar los límites eléctricos del equipo.

- GRAPH: traza S21 logmag, marcador, fase en el marcador, umbral de -3 dB relativo y sombreado de banda válida (en BRF, la zona rechazada). Flechas mueven marcador, RESULTS abre la siguiente página.
- RESULTS: parámetros principales según tipo.
- WIDTHS / CUTS: anchos de banda o frecuencias de corte a los cinco niveles.
- DETAIL: pendientes y parámetros complementarios. GRAPH vuelve a la traza. SETUP regresa a la configuración. Tecla física central alterna páginas; el resto de navegación sigue la interfaz original. Las páginas se actualizan con barridos S21 completos, no se adquiere S11 simultáneamente.
- Live chart: gráfica S21 original de magnitud y fase; no es Filter Check. La opción Calibrate S21 también vuelve a la gráfica normal al completar la calibración.

## Método y limitaciones

Los resultados proceden de los datos S21 reales ya adquiridos, sin tabla de barrido adicional. Se reutilizan measured[1] y las tablas gráficas del modelo. El análisis no altera los datos. Los textos reservan 192 bytes estáticos más el estado y la alineación; el resultado analítico se construye temporalmente en pila. No se ha medido la pila real.

AUTO: clasifica la forma de la respuesta observada, no la topología eléctrica interna. Exige al menos 6 dB de contraste, tres muestras por región, margen de 1 dB en los extremos respecto del umbral -3 dB y un candidato único. Si no cumple, FILTER AUTO / AUTO unclear; ajustar span o seleccionar tipo manualmente. Una selección manual no fuerza cruces inexistentes. Puede haber clasificaciones ambiguas, por ejemplo cuando el barrido solo cubre una pendiente de un BPF. No extrapola.

LPF/HPF: un cruce descendente/ascendente, frecuencias a -3/-6/-20/-40/-60 dB relativas al máximo medido; pérdida de inserción en el punto de máxima transmisión (solo corregido); ripple en 80% central de la porción de pasabanda observada; mínimo S21 y rechazo relativo observado. BPF: dos cruces válidos alrededor del máximo; centro aritmético, ancho de banda, Q equivalente centro/BW3 (>=3 muestras dentro del umbral, BW >=1 Hz), ripple en 80% central de BW3, factor de forma BW60/BW6. BRF: dos cruces alrededor del mínimo; referencia = menor de los máximos medidos a ambos lados del mínimo; centro de cruces, frecuencia de mínimo, profundidad relativa, anchos de rechazo, Q equivalente, ripple de cada lado observado, mejor pérdida de inserción solo en corregido. Los anchos de rechazo BRF normalmente disminuyen al aumentar la profundidad requerida. No se usa el factor de forma BPF para BRF.

Los cruces se interpolan linealmente en dB sobre la grilla real en Hz enteros. No equivalen a exactitud física de 1 Hz. Las pendientes muestran magnitud media positiva entre cruces -3 y -20 dB: 17/abs(log10(f20/f3)) dB/dec y 17/abs(log2(f20/f3)) dB/oct. No son pendiente asintótica ni orden del filtro. N/A si no hay cruces únicos o falta resolución, o si el cruce depende de una muestra en el piso numérico -160 dB. Para mínimos en el piso se muestra Floor -160 dB; no implica rango dinámico físico. El rechazo profundo depende del aislamiento, ruido y calibración real. La corrección de S21 sigue siendo ISOLATION/THRU, no un modelo de 12 términos. RAW permite estudiar forma relativa pero no mostrar pérdida de inserción absoluta como calibrada. El ripple depende del span y de la definición de banda; no representa necesariamente la especificación del fabricante. Q equivalente no es el Q individual de cada resonador.

## Pruebas en hardware sugeridas

1. Compilar y compartir size y nm. Comprobar S11, S21 y PC Link; repetir 20 segmentos en Saver y retorno a modo local.
2. Filtro CW: 4431000 a 4433000 Hz, 201 puntos, 10 Hz nominal por intervalo. Calibrar el rango si no está cubierto. Probar BPF y AUTO, comparar BW y centro con Saver usando la misma grilla y calibración.
3. LPF y HPF: incluir zonas pasante y de rechazo a ambos lados del corte. BRF: incluir las dos pasabandas y el notch. No medir únicamente la transición si se desea AUTO o ripple. Verificar N/A con span reducido y datos RAW. Alternar las cuatro páginas repetidamente.
4. Verificar S21 autónomo y PC Link de nuevo; conservar el binario RC1 si aparece regresión. No recalibrar indiscriminadamente para corregir un fallo de interfaz.

## Validación y trazabilidad

verification/filter_alpha2/tests.log: pruebas nativas UBSan de matemática, UI, renderizador, conservación de calibraciones y buffers, adaptador PC y USB lógico. filter_disabled_tests.log: regresión con FILTER=0. syntax.log: comprobación de sintaxis de unidades de traducción integradas, con y sin las funciones. comparison.txt: comparación de todos los archivos respecto del RC1 exacto proporcionado. Capturas PNG: salidas del renderer original con respuestas sintéticas, no mediciones reales. Los tests integrados usan el código de modelo S21 real y drivers RF/Flash simulados; no ejecutan todas las rutas del dispatcher táctil ni el hardware ARM. Las capturas históricas de RC1 y su manifiesto SHA256 se mantienen como antecedentes; ese manifiesto no valida los archivos modificados de esta rama. Se conserva la licencia original y los avisos de autoría.
