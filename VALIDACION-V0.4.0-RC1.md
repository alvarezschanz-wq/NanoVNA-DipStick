# Registro de validación — RF Toolbox v0.4.0-RC1

Fecha: 15/12/2026. Base funcional: alpha3e. Responsable de pruebas sobre el equipo: Leonardo (LU1WBA). Paquete RC: congelación sin cambios de fuente ni opciones de compilación.

## Resultados informados por el usuario sobre hardware real

- Alpha2d: USB y medición NanoVNA Saver recuperados; detección AUTO LPF/BPF y parámetros coherentes.
- Alpha3a: TDR gráfico, Filter Check, S21 y USB/Saver correctos.
- Alpha3b: STANDARD, HIGH RES y LONG RANGE correctos con SOL adecuada; dependencia de última SOL activa y posible pérdida de calibraciones reportadas; no se estableció la causa de una eventual corrupción persistente.
- Alpha3d: TDR Auto Range, cambio de vista y otras herramientas correctos; indicador CAL transitorio y warning de fallthrough observados.
- Alpha3e: el usuario informó «Funciona todo tal cual lo esperado, incluyendo sub, filter check y s21». Se interpreta 'sub' como USB por contexto. Confirmación funcional general de TDR ULTRA y regresiones; no se dispone de trazas RF cuantitativas de ULTRA ni distancias específicas medidas. No se infiere certificación metrológica de esta confirmación.

## Compilación ARM realizada por el usuario (alpha3e)

```text
text    data    bss     dec     hex
162204  140     58456   220800  35e80
update.bin: 162344 bytes
2000e4e8 B _ebss
20010000 R _estack
```

FLASH disponible = 163840 - 162344 = 1496 B (99.0869% utilizada).
SRAM hasta _ebss = 58600 B (incluye alineación si corresponde); espacio hasta _estack = 6936 B; separación mínima 6144 B; margen adicional 792 B. No es una medición de máximo uso de pila. Se mantiene el límite documentado de 160 KiB del bootloader y el linker original de alpha3e. No ampliar.

## Nuevas pruebas nativas realizadas al congelar RC

| Objetivo | Resultado |
|---|---|
| test-tdr | PASS |
| test-filter | PASS (matemática y UI) |
| test-s21 | PASS |
| test-usb | PASS (lógica; no USB físico) |
| test-navigation | PASS, 0 fallos |
| test-navigation TDR=0 | PASS, 0 fallos |

Se ejecutaron realmente sobre una extracción del ZIP alpha3e, con gcc y UBSan, sin cambios en los fuentes. Logs en `verification/rc04/`. No se observó warning en estas ejecuciones nativas. No se recompiló ARM en este entorno por falta de toolchain. La prueba ARM anterior es la del usuario. No se dispone de su BIN ni hash, por lo que no se afirma identidad binaria verificada; la identidad verificada es de todos los archivos originales, incluyendo scripts y Makefile.

## Criterios para promoción a estable

Mantener el alcance congelado. Usar RC1 normalmente en banco y campo; registrar cualquier fallo con banda, carga, VF, perfil, secuencia de teclas y estado de calibración. Antes de promoción, recomendar (sin afirmar que se completaron):

- Repetición en frío y tras varias mediciones, alternando Cable Check, TDR, S21, Filter Check y PC Link sin reinicio.
- Verificación de persistencia tras ciclos de alimentación y calibración/reemplazo explícito del slot 4 si se acepta perder la SOL This band only; conservar copia de calibraciones si existe un método ya validado.
- ULTRA: carga independiente 50 ohm, coaxiales de 1 m y 3–5 m con extremos abiertos/cortos, repetibilidad, comparación con DETAIL, incertidumbre del VF y búsqueda de picos espurios/alias. No hay objetivo de certificar separación de 8 cm.
- Prueba física AUTO HPF/BRF si no se hizo; LPF/BPF sí informados previamente. No confundir los PASS sintéticos con prueba física.
- Si se investiga robustez de pila, medir high-water mark en una rama diagnóstica separada. No introducir instrumentación en la RC congelada.

Si surge un defecto funcional, crear RC2 con corrección mínima y repetir regresiones. No modificar RF/USB ni optimizaciones sin causa demostrada. Si no se detectan fallos bloqueantes, promover el mismo código a v0.4.0 estable documentando limitaciones.
