# BAT4 — filtro de batería (LU1WBA)

> Historical BAT4 standalone instructions, retained for traceability; not the current release instructions. See [v0.4.0 integration](../v040/README.md).

**Firmware experimental completo basado exactamente en BAT3**, para el NanoVNA-F original STM32F103VE. Leonardo comprobó BAT3 físicamente: lectura de batería y About correctas, pero a batería el porcentaje fluctuaba aleatoriamente aproximadamente entre 83 y 86%. BAT4 añade exclusivamente el suavizado del voltaje que alimenta el indicador. El mantenedor confirmó que BAT4 funciona muy bien en su equipo. No es RC5 ni sustituye al RC4 de GitHub; queda pendiente el ensayo HW3.1 del issue #2.

## Cambio funcional

- Se mantiene el algoritmo BAT3 de identificación inicial del divisor x2 o x11.1, PA15 y recuperación ante errores. No se reclasifica el hardware durante la operación. VREFINT continúa únicamente como referencia de conversión.
- Se mantienen los 16 pares de conversiones y el período de caché de 2 segundos. No se agregan conversiones, comprobaciones de rango, controles de dispersión, histéresis, flags HOLD ni contadores.
- Sobre la tensión de batería obtenida con el divisor se aplica EMA: Vf[n] = Vf[n-1] + (Vbat[n] - Vf[n-1])/8. Alpha = 1/8, período nominal = 2 s, constante de tiempo aproximada = 15 s, respuesta al 95% en aproximadamente 45 s.
- Un único estado de 32 bits en RAM en el controlador (Q4, 1/16 mV, con redondeo del incremento). Se inicializa con la primera tensión válida, no con cero. No se reinicia cuando cambia una pantalla ni al conectar o desconectar USB. Los accesos de interfaz consumen el valor cacheado, no promedian repetidamente una misma muestra.
- Un fallo real de ADC/referencia o una tensión no disponible conserva el comportamiento visible BAT3 (--%). El filtro preserva internamente el último estado y retoma el cálculo en la siguiente adquisición válida, sin presentar una tensión obsoleta durante el fallo.
- About identifica la versión BAT4; BAT RAW muestra la tensión instantánea (sin EMA), el divisor y el estado PA15. PC0, VDDA, ADC y REF siguen siendo instantáneos. La barra superior usa la tensión filtrada; por lo tanto no siempre corresponde aritméticamente al BAT RAW que se muestra al mismo tiempo.
- La estimación porcentual permanece lineal entre 3,2 y 4,2 V, limitada a 0–100%, con el mismo truncamiento de BAT3. Es una aproximación por tensión, no un medidor preciso de carga. La EMA puede dejar una oscilación de un punto si la tensión está justo en un umbral; no se agrega histéresis hasta comprobar si hace falta.
- No se cambia adquisición RF, calibración, protocolo USB, almacenamiento persistente, linker ni bootloader. Se mantienen los nombres internos bat3_* y DT_F1_BAT3 porque corresponden al controlador base; la identidad visible y el archivo de instalación son BAT4. El modo PC Link sigue siendo modal (sin medidas locales mientras está activo).

## Compilar desde una carpeta nueva

Conservar RC4 y BAT3 intactos. Usar la misma cadena GCC ARM (14.2.1 en el RC4 probado).

    sha256sum --quiet -c verification/publication-files.sha256
    make -C NANOVNA_F clean
    make -C NANOVNA_F test-battery test-fonts test-tdr test-filter test-s21 test-usb test-navigation
    make -C NANOVNA_F prepare-update
    arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-BAT4.elf
    stat -c '%s bytes' NANOVNA_F/build/flash-bat4/update.bin
    arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-BAT4.elf | grep -E ' (_ebss|_estack)$'
    (cd NANOVNA_F/build/flash-bat4 && sha256sum -c SHA256SUMS.txt)

No superar 163840 bytes de BIN ni dejar menos de 6144 bytes entre _ebss y _estack; preferentemente al menos 512 bytes libres en Flash. No relajar límites. Solo el update.bin verificado por el procedimiento habitual del NanoVNA-F primera generación, con alimentación estable; no usar update.all ni borrar el bootloader ni cargar en otros modelos. Conservar RC4 para rollback.

## Prueba física sugerida

1. Encender sin USB y abrir About. En la unidad probada se espera x2 PA15 KEEP. Registrar BAT RAW y porcentaje superior durante al menos 60 s. BAT RAW puede seguir variando; el porcentaje debe responder con mucha menos fluctuación.
2. Cambiar de pantalla y volver a About; no debe reiniciarse el filtro ni regresar sistemáticamente al porcentaje más alto. No se exige que nunca cambie un solo punto: cerca de un umbral puede hacerlo.
3. Conectar USB, esperar estabilización; desconectar y observar la transición al menos 45–60 s. El descenso gradual es intencional. No forzar descarga profunda.
4. Repetir S11, S21, Filter Check, TDR y Saver, y verificar persistencia de configuración.
5. Solo tras superar las pruebas locales, puede ofrecerse al reportante de issue #2 una copia del BIN exacto probado con su SHA-256 y procedimiento de rollback. El divisor x11.1 y el posible pull-up de PA15 todavía requieren confirmación física en esa placa; no declarar resuelto el problema del reportante sin sus resultados.

## Verificación realizada

- Base BAT3 verificada byte a byte mediante su manifiesto. RC4 se conserva intacto en su rama y tag. Los cambios de firmware se limitan a la EMA, etiqueta BAT RAW e identidad de compilación.
- GCC nativo con UBSan: 1722 combinaciones de ADC/referencia/divisor, tests de cálculo Q4, seguimiento de un cambio de 1 mV, primer valor sin rampa, extremos numéricos, error real y recuperación.
- Mock del controlador real: 120 actualizaciones sintéticas, con 104 posteriores al asentamiento inicial; fluctuación pico a pico de la tensión en bloques de 30 mV a 7 mV después de la EMA. Cambios del porcentaje durante esa secuencia: 72 a 1. Se comprobó que múltiples lecturas antes de la siguiente actualización no alteran su estado, transición de tensión, fallo, recuperación y reinicio limpio. No es un ensayo físico ni una garantía de ausencia de fluctuación.
- Navegación y renderización: los cinco temas mantienen el porcentaje filtrado al navegar y muestran BAT RAW instantáneo independiente; pruebas de navegación -Oz y TDR=0 también pasan. TDR, Filter Check, S21, USB y fuentes pasan las regresiones nativas.
- Sintaxis de los archivos principales comprobada con GCC nativo; comprobador de identidad BAT4 ensayado con imágenes sintéticas, rechazando BAT3 como BAT4. El mantenedor compiló BAT4 y verificó su funcionamiento local. BIN de 160916 bytes, margen Flash 2924 bytes, reserva estática de pila 6848 bytes. SHA-256 verificado y comprobador estructural PASS.
- El registro de la imagen exacta está en [verification/bat4/final-image.md](final-image.md). El BIN experimental se distribuye por separado del código fuente.
