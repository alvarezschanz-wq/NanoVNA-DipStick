# Alpha2d — ensayo controlado de optimización de PC Link

Base: alpha2c, que instala y mide correctamente en Filter Check pero falla en los barridos RAW de PC Link. RC1 recuperó la curva CW con el mismo montaje. El registro del usuario muestra S21 máximo -11.561/-11.561/-11.552 dB en RC1 y -61.834/-62.372/-62.364 dB en alpha2c; dispersión mediana punto a punto S11 0.003 vs 7.303 dB, S21 0.048 vs 8.149 dB. No se han inspeccionado los JSON originales; son estadísticas comunicadas por el usuario.

Hipótesis a comprobar: la optimización -Os de dipstick.c altera el comportamiento del camino remoto. Único cambio funcional de construcción: DT_F1_PC_O2 aplica GCC optimize("O2") a las funciones definidas por pc_rf.h y a main (contiene el bucle PC Link). El resto de dipstick.c sigue -Os, al igual que dt_screens.c y dt_gfx.c; RF, USB y hardware siguen -O2. No se modifica ninguna instrucción C de adquisición, temporización, almacenamiento, formato USB, calibración ni cálculo de Filter Check. La identificación local cambia a V0.4-RFa2d. El identificador USB sigue como RC1 deliberadamente. No se garantiza identidad binaria de las funciones con RC1: dependencias, disposición e inlining pueden variar. Es una hipótesis experimental, no una corrección demostrada.

## Compilar en WSL

```
make -C NANOVNA_F clean
make -C NANOVNA_F test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha2d.elf
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-RF-Toolbox-alpha2d.elf | grep -E ' (_ebss|_estack)$'
```

Cargar exclusivamente `NANOVNA_F/build/flash-alpha2d/update.bin` si las comprobaciones terminan correctamente. Límite 163840 B, pila mínima 6144 B, no tocar bootloader/calibraciones. El enlace ARM y tamaño real no se han comprobado aquí. Si desborda el límite, no cargar ni relajar el linker; compartir el error y mapa. Mantener BIN RC1 probado.

## Ensayo

Mantener exactamente el filtro, cables, rango, y estado de calibración de las capturas anteriores. Confirmar V0.4-RFa2d al arrancar; entrar en PC Link desde el arranque sin pasar por Filter Check; cerrar Saver. En PowerShell, usando el script de comparación ya entregado:

```
py dipstick_rf_compare.py capture COM10 --label alpha2d --out alpha2d_CW.json
py dipstick_rf_compare.py compare RC1_CW.json alpha2d_CW.json
```

Si recupera la respuesta, repetir tras usar Filter Check y salir a PC Link sin reiniciar; validar ambos canales, barridos 10/20 segmentos y retorno a modo autónomo. Comparar forma y repetibilidad con RC1; el ruido de rechazo profundo puede variar. Si falla, no cambiar DMA ni recalibrar. Próximo diagnóstico: comparar RC1 con optimización -Os en dipstick.c (sin Filter Check) y registrar niveles RF directos, símbolos RAM/pila y código ARM. Conservar JSON originales, logs y binarios.

Pruebas nativas y comparación de fuentes en verification/alpha2d. No emulan RF ni temporización ARM, no confirman la hipótesis.
