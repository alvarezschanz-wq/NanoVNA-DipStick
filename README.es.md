# DipStick-F RF Toolbox

**Firmware ampliado para el NanoVNA-F original (primera generación)** · **v0.4.0**

**Firmware comunitario independiente, no es una versión oficial de DipStick.** Mantenido por Leonardo (LU1WBA); reportar problemas de RF Toolbox en [este fork](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues), no en el repositorio original.

[English](README.md) · [Compilación](BUILD.md) · [Manual](USER-MANUAL.es.md) · [Validación](VALIDATION.md) · [Cambios de versión](CHANGELOG-RF-TOOLBOX.md)

RF Toolbox es una extensión independiente del firmware libre [NanoVNA-DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick). Nació de la necesidad de aprovechar mejor el hardware existente y disponer de un instrumento de diagnóstico de RF más versátil, tanto en banco como en campo, preservando la simplicidad y autonomía de DipStick. No requiere modificaciones electrónicas ni reemplazar el bootloader original en el equipo ensayado.

| Herramienta | Motivación y beneficio |
|---|---|
| Transmission S21 | Aprovechar ambos puertos para medir magnitud y fase de redes de RF, con calibración de transmisión, sin computadora. |
| USB PC Link | Facilitar el análisis, los barridos segmentados y la documentación de mediciones con NanoVNA Saver o [DipDesk RF Toolbox](https://github.com/alvarezschanz-wq/DipDesk). |
| Filter Check universal | Reducir cálculos manuales al caracterizar filtros LPF, HPF, BPF y BRF, con identificación automática o selección manual. |
| TDR gráfico Auto Range | Localizar discontinuidades en líneas de transmisión. Seleccionar el coaxial o VF y medir; el equipo adquiere las bandas disponibles y permite alternar las vistas sin repetir el barrido. Estimar máximos y ampliar localmente. |

Se conservan las herramientas S11, Antenna Check, Cable Check y Coax Test. La filosofía es simplificar y medir, prolongando la vida útil del hardware.

## El instrumento en funcionamiento

Fotografías del NanoVNA-F en funcionamiento real.

<p align="center">
  <a href="doc/rf-toolbox/photos/bench-filter.jpg"><img src="doc/rf-toolbox/photos/bench-filter.jpg" alt="NanoVNA-F original conectado a un filtro bajo ensayo" width="360"></a>
</p>

<p align="center"><em>Mediciones autónomas de RF sobre el hardware original.</em></p>

| Transmisión S21 | Filter Check universal |
|:---:|:---:|
| <a href="doc/rf-toolbox/photos/s21-magnitude.jpg"><img src="doc/rf-toolbox/photos/s21-magnitude.jpg" alt="Magnitud S21 de un filtro CW" width="260"></a> | <a href="doc/rf-toolbox/photos/bpf-results.jpg"><img src="doc/rf-toolbox/photos/bpf-results.jpg" alt="Resultados de caracterización BPF" width="260"></a> |
| Respuesta de magnitud de un filtro CW alrededor de 4,432 MHz. | Parámetros del filtro calculados directamente en el instrumento. |

| TDR gráfico | PC Link USB |
|:---:|:---:|
| <a href="doc/rf-toolbox/photos/tdr-detail.jpg"><img src="doc/rf-toolbox/photos/tdr-detail.jpg" alt="Vista TDR DETAIL en el instrumento real" width="260"></a> | <a href="doc/rf-toolbox/photos/pc-link.jpg"><img src="doc/rf-toolbox/photos/pc-link.jpg" alt="NanoVNA-F conectado a NanoVNA Saver" width="260"></a> |
| Reflexión en el dominio de distancia; marcador a 1,04 m. | Medición asistida por computadora mediante NanoVNA Saver. |

Consultar el [manual de usuario ilustrado](USER-MANUAL.es.md) para calibración, manejo, ejemplos y resolución de problemas. Más fotografías en la [galería del equipo](doc/rf-toolbox/photos) y en el [barrido real del filtro CW con NanoVNA Saver (20 segmentos)](verification/hardware-20261214/NanovnaSaver_DipStick_USB_20segmentos.webp). Las lecturas ilustran el funcionamiento; no certifican exactitud ni resolución.

**Compatibilidad:** exclusivamente NanoVNA-F v1 original, STM32F103VE. No instalar el BIN en NanoVNA-F V2/V3, H o H4. Los demás targets heredados quedan fuera de la validación de esta versión.

**v0.4.0 integra RC5 y BAT4.** RC5 restaura el subsistema RF al salir de PC Link; BAT4 identifica el divisor de batería (x2 o x11,1) al encender, suaviza el porcentaje y muestra el diagnóstico instantáneo en Settings → About. Ambos componentes fueron validados por separado en hardware F1; BAT4 recibió además dos reportes positivos del indicador de batería en HW3.1. La imagen integrada R01 superó las regresiones nativas, la compilación ARM y las pruebas funcionales físicas del mantenedor el 30/12/2026. R02 elimina únicamente los QR de donaciones y redes sociales de About; conserva créditos, licencia y diagnóstico de batería. Las regresiones automatizadas superadas y las comprobaciones físicas finales de R02 fueron confirmadas por LU1WBA el 30/12/2026. Esta es la primera versión estable; se distribuye el mismo BIN R02 ensayado, sin recompilar. Consultar el [registro de integración](verification/v040/README.md). No cambia PC Link 0.3.0, formatos de calibración, algoritmos de medición, bootloader ni distribución de Flash.

RC4 consolida UX1, UX2 y UX3, validadas por el mantenedor: fuentes comprimidas sin pérdida, estados SOL más claros, recuperación al cancelar, unidades globales y menú RF Toolbox. Conserva el TDR con zoom de RC3. Filter Check permanece en **RF Toolbox → Transmission S21 → Filter Check**. Consultar [VALIDATION.md](VALIDATION.md) y el [registro de imagen RC4](verification/rc04/final-image.md) para el estado del binario definitivo. La [incidencia #866 de Saver](https://github.com/NanoVNA-Saver/nanovna-saver/issues/866) afecta la calibración en PC de las versiones 0.6.8/0.7.3; no requiere cambios de firmware. Consultá [las instrucciones de compilación e instalación](BUILD.md) y [las limitaciones conocidas](VALIDATION.md) antes de actualizar el instrumento.

Agradecimientos a HamRadioDude, DiSlord, edy555 y a la comunidad NanoVNA. Desarrollo y validación física de RF Toolbox: Leonardo (LU1WBA), con asistencia de IA. Licencia [GNU GPL v3](LICENSE). Ver [AUTHORS.md](AUTHORS.md).
