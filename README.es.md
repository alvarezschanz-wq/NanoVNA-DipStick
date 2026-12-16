# DipStick-F RF Toolbox

**Firmware ampliado para el NanoVNA-F original (primera generación)** · **v0.4.0-RC2**

[English](README.md) · [Compilación](BUILD.md) · [Manual](USER-MANUAL.es.md) · [Validación](VALIDATION.md) · [Cambios de versión](CHANGELOG-RF-TOOLBOX.md)

RF Toolbox es una extensión independiente del firmware libre [NanoVNA-DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick). Nació de la necesidad de aprovechar mejor el hardware existente y disponer de un instrumento de diagnóstico de RF más versátil, tanto en banco como en campo, preservando la simplicidad y autonomía de DipStick. No requiere modificaciones electrónicas ni reemplazar el bootloader original en el equipo ensayado.

| Herramienta | Motivación y beneficio |
|---|---|
| Transmission S21 | Aprovechar ambos puertos para medir magnitud y fase de redes de RF, con calibración de transmisión, sin computadora. |
| USB PC Link | Facilitar el análisis, los barridos segmentados y la documentación de mediciones con NanoVNA Saver. |
| Filter Check universal | Reducir cálculos manuales al caracterizar filtros LPF, HPF, BPF y BRF, con identificación automática o selección manual. |
| TDR gráfico Auto Range | Localizar discontinuidades en líneas de transmisión. Seleccionar el coaxial o VF y medir; el equipo adquiere las bandas disponibles y permite alternar las vistas sin repetir el barrido. |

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

**Compatibilidad:** exclusivamente NanoVNA-F v1 original, STM32F103VE. No instalar el BIN en NanoVNA-F V2/V3, H o H4. Los demás targets heredados quedan fuera de la validación de esta RC.

RC2 elimina el acceso redundante a Filter Check desde Advanced: se accede mediante **Advanced → Transmission S21 → Filter Check**. Los algoritmos de medición permanecen iguales a RC1, validada funcionalmente sobre el NanoVNA-F original. Consultá [las instrucciones en castellano](LEEME-V0.4.0-RC2.md) y [las limitaciones conocidas](VALIDACION-V0.4.0-RC1.md) antes de actualizar el instrumento.

Agradecimientos a HamRadioDude, DiSlord, edy555 y a la comunidad NanoVNA. Desarrollo y validación física de RF Toolbox: Leonardo (LU1WBA), con asistencia de IA. Licencia [GNU GPL v3](LICENSE). Ver [AUTHORS.md](AUTHORS.md).
