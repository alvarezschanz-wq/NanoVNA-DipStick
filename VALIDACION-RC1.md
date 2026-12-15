# Registro de validación funcional — 14/12/2026

Instrumento del usuario: NanoVNA-F v1, 50 kHz–1300 MHz, SA602. PC: Windows, NanoVNA Saver 0.7.3. Evidencias: informe del operador y capturas incluidas en verification/hardware-20261214. No se dispone de los archivos Touchstone ni de las muestras originales.

| Versión | Prueba | Resultado comunicado |
|---|---|---|
| S21-alpha2 | medición autónoma | funciona, fallas intermitentes al navegar |
| S21-alpha3 | cambios de receptor | regresión; descartada |
| S21-alpha4 | suspender barridos S11 en menús S21 | mejora, sin repetición de falla hasta informe |
| USB-alpha1 | enlace ARM | correcto; no enumera |
| USB-alpha1b | PC10 pull-up, COM10 | enumera, 100 y 10000 pings correctos (2.36 s para 10000) |
| USB-alpha2 | Saver, 101/1010/2020 puntos, barrido continuo | correcto |
| USB-alpha2 | salir de PC Link y medir filtro autónomamente | correcto, sin reinicio |

Filtro CW, 4.431–4.433 MHz (valores de la pantalla, no datos exportados):

| Segmentos | Puntos | Paso nominal | S21 máximo dB | S11 mínimo dB | ROE mínima |
|---|---:|---:|---:|---:|---:|
|1|101|20 Hz|-11.580|-32.942|1.046|
|10|1010|1.982 Hz|-11.527|-32.505|1.049|
|20|2020|0.9906 Hz|-11.680|-32.398|1.049|

Diferencia entre máximos de S21: 0.153 dB. No se conoce el estado de calibración de las capturas. No equivalen a certificación de pérdida de inserción, rango dinámico, exactitud de frecuencia o resolución efectiva. Se observan pequeños picos aislados; no se confirma origen. El paso indicado por Saver no prueba resolución sub-Hz del equipo.

Pendientes: calibración en Saver y comparación RAW/corregido, barridos en HF/VHF/UHF y hasta 1300 MHz, estabilidad prolongada, pila máxima en ejecución, coherencia de grilla exportada, incertidumbre metrológica, memoria del enlace de alpha2. La ejecución nativa actual pasó; la prueba física se basa en el informe del operador. No se ha generado un ELF ni BIN en este entorno.
