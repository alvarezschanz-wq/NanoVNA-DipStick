# DipStick-F RF Toolbox

**Firmware ampliado para el NanoVNA-F original (primera generación)** · **v0.4.0-RC1**

[English](README.md) · [Compilación](BUILD.md) · [Manual](USER-MANUAL.md) · [Validación](VALIDATION.md) · [Historial](CHANGELOG-RF-TOOLBOX.md)

RF Toolbox es una extensión independiente del firmware libre [NanoVNA-DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick). Nació de la necesidad de aprovechar mejor el hardware existente y disponer de un instrumento de diagnóstico de RF más versátil, tanto en banco como en campo, preservando la simplicidad y autonomía de DipStick. No requiere modificaciones electrónicas ni reemplazar el bootloader original en el equipo ensayado.

| Herramienta | Motivación y beneficio |
|---|---|
| Transmission S21 | Aprovechar ambos puertos para medir magnitud y fase de redes de RF, con calibración de transmisión, sin computadora. |
| USB PC Link | Facilitar el análisis, los barridos segmentados y la documentación de mediciones con NanoVNA Saver. |
| Filter Check universal | Reducir cálculos manuales al caracterizar filtros LPF, HPF, BPF y BRF, con identificación automática o selección manual. |
| TDR gráfico Auto Range | Localizar discontinuidades en líneas de transmisión. Seleccionar el coaxial o VF y medir; el equipo adquiere las bandas disponibles y permite alternar las vistas sin repetir el barrido. |

Se conservan las herramientas S11, Antenna Check, Cable Check y Coax Test. La filosofía es simplificar y medir, prolongando la vida útil del hardware.

**Compatibilidad:** exclusivamente NanoVNA-F v1 original, STM32F103VE. No instalar el BIN en NanoVNA-F V2/V3, H o H4. Los demás targets heredados quedan fuera de la validación de esta RC.

RC1 congela alpha3e, validada funcionalmente por el operador sobre su equipo; no constituye certificación metrológica. El identificador interno permanece en alpha3e. Consultar [LEEME-V0.4.0-RC1.md](LEEME-V0.4.0-RC1.md) y [VALIDACION-V0.4.0-RC1.md](VALIDACION-V0.4.0-RC1.md) para instrucciones y resultados en castellano, y [BUILD.md](BUILD.md) antes de instalar. Las capturas sintéticas y las pruebas sobre hardware se distinguen en la documentación.

Agradecimientos a HamRadioDude, DiSlord, edy555 y a la comunidad NanoVNA. Desarrollo y validación física de RF Toolbox: Leonardo (LU1WBA), con asistencia de IA. Licencia [GNU GPL v3](LICENSE). Ver [AUTHORS.md](AUTHORS.md).
