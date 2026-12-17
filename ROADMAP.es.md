# RF Toolbox — horizonte después de v0.4.0

**Propuesta de planificación, no compromiso de desarrollo.** La prioridad de v0.4.0 es cerrar el alcance validado de RC4, no agregar funciones. Mantener la versión 0.4.0: las RC pertenecen a esa misma serie. Usar 0.4.1 para correcciones compatibles, 0.5.0 para una ampliación funcional justificada. Una 1.0.0 solo tendría sentido al declarar una interfaz y alcance de soporte maduros y explícitos; no es requisito para una primera publicación estable.

## A. Puerta a estable

- Validar el BIN exacto RC4 y publicar como pre-release. Usar en banco/campo durante un período acordado (propuesta 1–2 semanas, no un criterio de seguridad automático), examinar Issues y buscar regresiones reproducibles. Procurar otro equipo F1 compatible; no extender afirmaciones a revisiones no ensayadas.
- Documentar HPF/BRF físicos si disponibles, barridos USB prolongados, persistencia, interrupciones y reconexión; caracterizar pila en una compilación diagnóstica separada si es posible. No confundir pruebas sintéticas con hardware. Ningún defecto crítico abierto conocido; problemas no críticos y limitaciones explícitos.
- Preparar v0.4.0 con identidad propia; repetir compilación y regresión sobre su BIN exacto, crear nuevo tag y assets. No retaggear RC4 ni publicar un BIN RC4 bajo una etiqueta estable distinta. No prometer exactitud trazable.

## B. Mantenimiento y caracterización (recomendado incluso si no hay v0.5)

| Prioridad | Trabajo | Criterio de aceptación |
|---|---|---|
| Alta | Matriz de hardware y regresiones | Revisiones, bootloader, pantalla, RF y USB declarados como probados/no probados; evidencia reproducible. |
| Alta | Pila y estabilidad | Build diagnóstico de high-water con guardas y supervisión; ejercitar TDR/S21/USB, render y casos de borde; no cambiar límites del linker. La medición de patrón estima profundidad, no demuestra ausencia de overflow en todos los caminos. |
| Alta | Rango dinámico S21 por frecuencia | THRU, aislamiento, cargas y atenuadores de valores conocidos; repetir conexiones, calentar, registrar dispersión y nivel mínimo útil por bandas; no copiar el -60 dB del H4. |
| Alta | TDR práctico | Cable adaptado, abierto, corto, T, tramos 50/75 ohm y fallas; variar longitud y VF; establecer repetibilidad, resolución efectiva y aliasing. Magnitud no distingue inequívocamente abierto/corto. |
| Media | Automatización | CI nativa con UBSan, toolchain ARM fijado y manifiesto/checksum; reproducibilidad comprobada con builds independientes; pruebas de cada PR. |

Estos trabajos pueden realizarse sin consumir Flash del firmware de producción. Si la versión cubre las necesidades y no hay demanda real de más funciones, es perfectamente válido declarar el desarrollo funcional completo y mantener solo correcciones de forma voluntaria, sin obligaciones de soporte.

## C. Candidatos para una eventual v0.5.0

| Candidato | Beneficio | Costo/riesgo preliminar | Decisión |
|---|---|---|---|
| Indicadores de límite dinámico | Evitar cifras engañosas en stopband | Bajo/medio; requiere datos físicos | Primero caracterizar; incorporar solo si hay umbrales defendibles |
| Choke Check | Z compleja de choque de modo común a partir de S21 | Bajo/medio en cálculo; UI y fixture por validar | Buen primer candidato RF autónomo, si se justifica |
| Retardo de grupo S21 | Caracterizar filtros y líneas | Medio: unwrap, derivada, ruido, unidades y grilla | Evaluar primero en PC; advertir alias de fase y baja SNR |
| Refinamiento adaptativo Filter Check | Más muestras en bordes estrechos | Medio/alto: calibración S21 requiere grilla exacta; no reutilizar corrección incompatible | Solo con nueva estrategia validada; alternativa manual ya disponible |
| Marcadores A/B y delta | Diferencia de frecuencia, dB o distancia | Bajo/medio: estado, interacción, redondeo | Prioridad si usuarios lo piden; TDR/S21 candidatos |
| Exportación/diagnósticos en PC | Registro, Touchstone S1P y S21 separado, informes | Bajo impacto de firmware; protocolo existente y host | Preferir PC; no afirmar S2P completo sin S12/S22 |
| Rango S11 personalizado | Uso general fuera de bandas | Medio/alto: selección SOL y almacenamiento | Posponer hasta validar necesidades y cobertura |

Choke Check: para un fixture serie ideal con puertos de 50 ohm, Z=100(1/S21-1) complejo. Medir conexión/calibración y parasíticos, evitar singularidad cerca del piso de ruido; comparar resistores/inductores conocidos y choke real; no presentar una magnitud como resistencia. Inspiración H4 DT-2.0, no copiar firmware sin adaptación.

El margen UX3 de 4236 B Flash y 768 B sobre la reserva mínima de pila no es presupuesto para gastar completamente. Estimaciones de costo cualitativas, pendientes de compilación/medición. Mantener al menos el límite de pila actual de 6144 B y preferentemente margen Flash de 1–2 KiB para mantenimiento; no tocar el bootloader. Cada experimento aislado y reversible, con pruebas y memoria verificadas.

## D. Fuera de alcance por ahora

- S12/S22 o SOLT bidireccional completo: el hardware y la arquitectura de adquisición no se han validado para ello.
- FFT/segmentación TDR como promesa de superresolución, pendiente de fase como nueva estimación de picos y precisión VF adicional: descartadas/reservadas según decisiones previas. Más muestras no sustituyen ancho de banda ni calibración.
- Importación masiva de H4, F V2/V3, reorganización de Flash y cambios en drivers sin necesidad comprobada.
- Funciones de espectro o potencia absoluta sin hardware/calibración apropiados.

## E. Relación con upstream

Mantener independencia y atribución GPL v3; evaluar PR separados, si interesa, para compresión RLE, unidades globales o mejoras de navegación/validación. Comprobar primero si upstream ya resolvió cada problema y adaptar a su código actual. No comprometer soporte de plataformas sin hardware ni fusionar ramas completas. Ver [CONTRIBUTING.md](CONTRIBUTING.md).

## Decisión sugerida

Cerrar 0.4.0, usarlo en trabajo real y escuchar a usuarios. Dedicar el esfuerzo siguiente a caracterización y documentación; decidir después si una mejora aporta valor medible. Si hay demanda suficiente, iniciar una rama experimental de una sola mejora (Choke Check o marcadores delta). De lo contrario, conservar el proyecto como instrumento terminado en su alcance, con mantenimiento cuando sea necesario.
