# Publicación RC3 — LU1WBA

Paquete fuente preparado sobre exp3. No contiene BIN ARM. No publicar hasta validar el BIN RC3 exacto; RC1/RC2 públicas quedan intactas.

## 1. Compilar en WSL desde esta raíz

```bash
sha256sum --quiet -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0-RC3.elf
stat -c '%s bytes' NANOVNA_F/build/flash-rc3/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4.0-RC3.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-rc3 && sha256sum -c SHA256SUMS.txt)
```

Mantener flags predeterminados (GCC ARM 14.2.1). Límite 163840 B, preferible al menos 512 B disponibles; pila >=6144 B. No alterar linker. Instalar únicamente `NANOVNA_F/build/flash-rc3/update.bin` con procedimiento original en F1 compatible; conservar copia del BIN previo. No utilizar update.all ni borrar toda la Flash.

## 2. Verificar físicamente el BIN exacto

- Splash `RF Toolbox V0.4.0-RC3`; About `Independent build`, LU1WBA, versión RC3, créditos y QR legibles.
- Reinicio y recuperación de calibraciones SOL/S21 existentes, sin sobrescrituras imprevistas.
- Herramientas S11 originales; Advanced conserva sus seis entradas.
- S21 magnitud/fase, THROUGH y atenuador conocido; Filter Check y páginas de resultados.
- PC Link RAW, Saver con calibración comprobada (ver #866), barrido continuo/segmentado, salida por central, regreso a modo autónomo.
- TDR: las tres vistas calibradas, PEAK, dos zoom, movimiento, escala, BACK, SCAN; repetir y comprobar S21/Filter/USB después. Comprobar cable de longitud conocida y diferentes terminaciones.
- Repetir cambios de herramientas y ciclos de encendido; sin bloqueos ni pérdida de calibración.

Solo si todo pasó, ejecutar (registra tu confirmación y SHA256 exacto; no publica):

```bash
python3 tools/pc/record_rc3_validation.py --hardware-pass
```

## 3. Importar a la rama rf-toolbox

Desde esta raíz fuente (reemplazar ruta si corresponde):

```bash
SRC="$PWD"
REPO='/mnt/e/000 - Proyectos/008 - Electronica/001-DipStickS21/003-GitHub/NanoVNA-DipStick'
git -C "$REPO" switch rf-toolbox
git -C "$REPO" pull --ff-only origin rf-toolbox
python3 tools/pc/import_rc3.py "$REPO"
cd "$REPO"
git diff --cached --stat
sha256sum --quiet -c verification/publication-files.sha256
```

El importador exige rama limpia y HEAD RC2 público `392f6a3783fcf75d8f10b88e1dd0627d9ff4bfe3`. Si existe divergencia, detenerse y revisar; no resetear ni forzar push. Importa solo archivos del manifiesto, no build/ ni BIN.

## 4. Commit, tag y pre-release

Revisar cambios antes de continuar. Si Issues aún está deshabilitado, habilitar desde Settings → General → Features → Issues (o `gh repo edit alvarezschanz-wq/NanoVNA-DipStick --enable-issues`).

```bash
git commit -m "Release candidate v0.4.0-RC3: TDR Analyzer and independent build"
git push origin rf-toolbox
git tag -a v0.4.0-RC3 -m "DipStick-F RF Toolbox v0.4.0-RC3"
git push origin v0.4.0-RC3
(cd "$SRC/NANOVNA_F/build/flash-rc3" && sha256sum -c SHA256SUMS.txt)
gh release create v0.4.0-RC3 \
  "$SRC/NANOVNA_F/build/flash-rc3/update.bin" \
  "$SRC/NANOVNA_F/build/flash-rc3/SHA256SUMS.txt" \
  --repo alvarezschanz-wq/NanoVNA-DipStick --verify-tag --prerelease \
  --title 'DipStick-F RF Toolbox v0.4.0-RC3' \
  --notes-file RELEASE-v0.4.0-RC3.md
gh release view v0.4.0-RC3 --repo alvarezschanz-wq/NanoVNA-DipStick
```

Verificar la Release y sus dos assets. No publicar como estable todavía. No modificar tags o releases anteriores.
