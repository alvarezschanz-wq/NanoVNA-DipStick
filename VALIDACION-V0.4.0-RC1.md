# Registro de validación — RF Toolbox v0.4.0-RC1

Fecha: 15/12/2026. Responsable de pruebas sobre el equipo: Leonardo (LU1WBA).

## Validación funcional sobre hardware real

- S21, PC Link USB y NanoVNA Saver: funcionamiento confirmado por el operador.
- Filter Check: funcionamiento confirmado; detección AUTO de LPF y BPF comprobada. Las pruebas físicas de HPF y BRF no están documentadas.
- TDR Auto Range: funcionamiento confirmado, incluidas las tres vistas y la alternancia entre ellas. No se dispone de una caracterización cuantitativa de exactitud, resolución efectiva o rango dinámico de ULTRA.
- Las pruebas funcionales no constituyen certificación metrológica. Las capturas de NanoVNA Saver corresponden a mediciones físicas de un filtro CW.

## Compilación ARM de referencia

```text
text    data    bss     dec     hex
162204  140     58456   220800  35e80
update.bin: 162344 bytes
2000e4e8 B _ebss
20010000 R _estack
```

FLASH disponible = 163840 - 162344 = 1496 B (99.0869% utilizada).
SRAM hasta _ebss = 58600 B (incluye alineación si corresponde); espacio hasta _estack = 6936 B; separación mínima 6144 B; margen adicional 792 B. No es una medición de máximo uso de pila. Se mantiene el límite documentado de 160 KiB del bootloader y las restricciones del linker. No ampliar.

## Pruebas nativas de RC1

| Objetivo | Resultado |
|---|---|
| test-tdr | PASS |
| test-filter | PASS (matemática y UI) |
| test-s21 | PASS |
| test-usb | PASS (lógica; no USB físico) |
| test-navigation | PASS, 0 fallos |
| test-navigation TDR=0 | PASS, 0 fallos |

Pruebas ejecutadas con gcc y UBSan sobre el código de RC1. Logs en `verification/rc04/`. No se observó warning en estas ejecuciones nativas. La compilación ARM de referencia fue realizada por el responsable de las pruebas físicas. No se dispone de su BIN ni hash, por lo que no se afirma identidad binaria verificada; la identidad verificada es de todos los archivos originales, incluyendo scripts y Makefile.

## Criterios para promoción a estable

Mantener el alcance congelado. Usar RC1 normalmente en banco y campo; registrar cualquier fallo con banda, carga, VF, perfil, secuencia de teclas y estado de calibración. Antes de promoción, recomendar (sin afirmar que se completaron):

- Repetición en frío y tras varias mediciones, alternando Cable Check, TDR, S21, Filter Check y PC Link sin reinicio.
- Verificación de persistencia tras ciclos de alimentación y calibración/reemplazo explícito del slot 4 si se acepta perder la SOL This band only; conservar copia de calibraciones si existe un método ya validado.
- ULTRA: carga independiente 50 ohm, coaxiales de 1 m y 3–5 m con extremos abiertos/cortos, repetibilidad, comparación con DETAIL, incertidumbre del VF y búsqueda de picos espurios/alias. No hay objetivo de certificar separación de 8 cm.
- Prueba física AUTO HPF/BRF si no se hizo; LPF/BPF sí informados previamente. No confundir los PASS sintéticos con prueba física.
- Si se investiga robustez de pila, medir high-water mark en una rama diagnóstica separada. No introducir instrumentación en la RC congelada.

Si surge un defecto funcional, crear RC2 con corrección mínima y repetir regresiones. No modificar RF/USB ni optimizaciones sin causa demostrada. Si no se detectan fallos bloqueantes, promover el mismo código a v0.4.0 estable documentando limitaciones.

Las [fotografías reales del equipo en funcionamiento](USER-MANUAL.md#real-hardware-examples) complementan la evidencia funcional. Las lecturas visibles no son valores de referencia independientes ni certifican la exactitud del instrumento.
