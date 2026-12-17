# Publicación v0.4.0-RC4 — LU1WBA

RC4 consolida UX1–UX3 sobre RC3. Los tres ensayos físicos fueron satisfactorios, pero la identidad nueva requiere verificar su propio BIN. No contiene un BIN ARM precompilado. No se altera ninguna release anterior.

## 1. Compilación y puerta de salida

Desde esta raíz en WSL, con las opciones predeterminadas:

```bash
sha256sum --quiet -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F test-fonts test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0-RC4.elf
stat -c '%s bytes' NANOVNA_F/build/flash-rc4/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0-RC4.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-rc4 && sha256sum -c SHA256SUMS.txt)
```

Límite absoluto 163840 B; objetivo >=512 B libres; espacio para pila >=6144 B. UX3 fue 159604 B y 6912 B disponibles para pila; no son medidas de RC4. Instalar exclusivamente el update.bin verificado en un F1 compatible, mediante el procedimiento original, con alimentación estable y copia de retorno. No usar update.all, borrado masivo ni cambiar linker.

## 2. Ensayo físico del BIN exacto

- Inicio y About RC4; independent build, LU1WBA y créditos originales; comprobar los cinco temas, textos, táctil y jog.
- Main Menu → RF Toolbox y acceso a las seis herramientas; Filter Check únicamente desde S21; regreso coherente.
- SOL existente y S11: verificar carga conocida, Calibrate, Tune, cancelación de una nueva SOL y recuperación anterior sin guardar; probar NO CAL/STARTER solo si existen naturalmente, no borrar registros para forzar condiciones. Comprobar protección del slot 4 ULTRA.
- Settings → Units Metric/Imperial, persistencia tras reinicio; Cable Check/tabla de pérdidas, Coax Test y TDR en ambas unidades. Coax Test conserva longitud y VF; todos los ejes TDR coherentes.
- S21 magnitud/fase con THRU y atenuador conocido; Filter Check y páginas; LPF/BPF; HPF/BRF reales si disponibles, dejando explícito lo no ensayado.
- PC Link RAW con Saver, evitar doble corrección y comprobar #866; barrido continuo/segmentado; salida física central; retorno a autónomo.
- TDR tres vistas disponibles, PEAK, dos niveles ZOOM, BACK, SCAN y cambio de herramientas; comparar longitud conocida y terminaciones.
- Repetir transiciones, arranques y verificar que no se pierdan SOL/S21 ni ajustes. No crear calibraciones destructivas solo para probar.

Solo si todos los checks aplicables pasaron, y los casos no disponibles se documentan, registrar el BIN exacto:

```bash
python3 tools/pc/record_rc4_validation.py --hardware-pass
```

El script comprueba identidad, BIN/ELF, SHA256 y límites; registra la declaración del mantenedor, no realiza las pruebas físicas ni mide profundidad real de pila. Si hay casos opcionales no ensayados, utilizar `--notes "HPF/BRF no disponibles; STARTER no disponible"` junto con `--hardware-pass`, ajustando el texto al ensayo real. No declarar pruebas físicas inexistentes.

## 3. Importar a rf-toolbox (después de la validación)

```bash
SRC="$PWD"
REPO='/mnt/e/000 - Proyectos/008 - Electronica/001-DipStickS21/003-GitHub/NanoVNA-DipStick'
git -C "$REPO" switch rf-toolbox
git -C "$REPO" pull --ff-only origin rf-toolbox
python3 tools/pc/import_rc4.py "$REPO"
cd "$REPO"
git diff --cached --stat
sha256sum --quiet -c verification/publication-files.sha256
```

El importador exige repositorio limpio y HEAD RC3 público `d00f7227c1090f780124465f36e88781a9352b88`; si diverge, detenerse y revisar. No usar reset ni force push. Solo importa archivos del manifiesto y permite retirar una lista explícita de guías y scripts obsoletos de RC3 (disponibles en sus tags originales). No copia build ni BIN al árbol Git. Revisar las eliminaciones y el diff antes del commit.

## 4. Commit, tag y pre-release

```bash
git commit -m "Release candidate v0.4.0-RC4: UI and UX refinement"
git push origin rf-toolbox
git tag -a v0.4.0-RC4 -m "DipStick-F RF Toolbox v0.4.0-RC4"
git push origin v0.4.0-RC4
(cd "$SRC/NANOVNA_F/build/flash-rc4" && sha256sum -c SHA256SUMS.txt)
gh release create v0.4.0-RC4 \
  "$SRC/NANOVNA_F/build/flash-rc4/update.bin" \
  "$SRC/NANOVNA_F/build/flash-rc4/SHA256SUMS.txt" \
  --repo alvarezschanz-wq/NanoVNA-DipStick --verify-tag --prerelease \
  --title 'DipStick-F RF Toolbox v0.4.0-RC4' \
  --notes-file RELEASE-v0.4.0-RC4.md
gh release view v0.4.0-RC4 --repo alvarezschanz-wq/NanoVNA-DipStick
```

No marcar como estable. Para v0.4.0 crear un nuevo commit/tag, actualizar identidad, repetir compilación y validación del BIN exacto. Nunca reemplazar los assets ni retaggear RC4. Ver ROADMAP.es.md para alcance futuro.
