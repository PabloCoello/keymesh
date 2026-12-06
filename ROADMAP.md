# Hoja de ruta de Keymesh

La especificación y las instrucciones de trabajo quedan recogidas en
[SPEC.md](SPEC.md) y [AGENTS.md](AGENTS.md). El siguiente hito es fijar las
líneas base técnica y mecanográfica antes de instrumentar el Voyager.

## 1. Líneas base

- [ ] **Firmware.** Registrar la revisión de Keymesh, el commit y la rama
  `firmware24` del fork de ZSA, la versión del CLI de QMK, Python y el
  toolchain. Ejecutar `make check` y `make compile` en el entorno documentado.
  Anotar el tamaño del binario, el consumo y el margen de flash, así como la
  RAM estática y el margen estimado con los recursos de ejecución que
  corresponda medir. Adjuntar la salida de compilación a la referencia técnica.
- [ ] **Mecanografía.** Importar localmente el CSV de Monkeytype. Comprobar
  campos, periodo y cobertura, y agrupar por pruebas comparables. Calcular
  tendencias y dispersión de velocidad, precisión y consistencia, además del
  volumen de práctica que permita el fichero. Fijar pruebas repetibles para
  español e inglés y, si proceden, puntuación, números, código y resistencia.
  Mantener el CSV y el informe personal en local.
- [ ] **Comportamiento.** Registrar el resultado del protocolo del README en
  los tres sistemas. Incluir la conmutación por KVM, la detección y el ajuste
  manual del sistema, los símbolos, la iluminación, los atajos y las capas.

## 2. Observabilidad y referencia de uso

- [ ] Comprobar cómo usa Raw HID el fork de ZSA y probar la compatibilidad con
  Oryx. Elegir el transporte tras verificar la convivencia y el presupuesto de
  memoria de la fase anterior.
- [ ] Añadir los contadores agregados al Voyager y un recolector local sencillo
  en Ubuntu. Verificar los recuentos con pulsaciones conocidas, la atribución
  de teclas transparentes, los reintentos, los reinicios y la pérdida al
  conmutar. Revisar la memoria, el contenido de los mensajes y el
  comportamiento habitual con el recolector conectado y desconectado.
- [ ] Recoger la referencia de uso del layout vigente y anotar qué sistemas y
  periodos cubre. Evaluar después si el modelo de la chuleta sirve para dibujar
  mapas de calor privados por posición y para derivar recuentos por mano y dedo.

## 3. Experimentos del Voyager

- [ ] Probar una tarea de navegación o edición a una mano y medir cómo se
  accede a las capas y se vuelve a BASE.
- [ ] Probar combinaciones de modificadores con teclas arbitrarias y su
  liberación al salir de una capa o cambiar de anfitrión. Incluir en las
  pruebas las combinaciones de `os_chord()` y el posible arrastre del
  modificador de `U_APPSW` a la siguiente pulsación. Son riesgos identificados
  en la revisión estática, pendientes de reproducir.
- [ ] Evaluar el acceso a META con casos reales de Herdr, pantallas y
  configuración. Probar por separado cualquier cambio en ese acceso.
- [ ] Comparar cada variante con las referencias antes de incorporarla al uso
  diario. Aplicar el mismo protocolo de Monkeytype y repetir las pruebas
  físicas pertinentes.

## 4. Corne inalámbrico

- [ ] Cuando se disponga del Corne, definir la geometría y los controles de
  pulgar que se van a probar con ZMK. Trasladar primero un conjunto pequeño de
  acciones y aplicar el protocolo de comparación antes de plantear un modelo
  de layout común.
