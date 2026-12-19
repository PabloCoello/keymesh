# Especificación de Keymesh

Keymesh mantiene un layout español ISO para el ZSA Voyager con atajos
equivalentes en macOS, Ubuntu con GNOME y Windows. El Voyager es el teclado de
uso diario y la referencia para evaluar cambios. Su comportamiento actual se
describe en el [README](README.md) y sus invariantes en [AGENTS.md](AGENTS.md).
La observabilidad y los experimentos que se describen aquí están pendientes de
implementación.

## Observabilidad del uso

La primera prueba de concepto debe recoger contadores agregados del Voyager y
exportarlos a un recolector local en Ubuntu. El objetivo es medir qué
posiciones y capas se usan sin alterar la escritura, los atajos, la
iluminación ni la detección del sistema al conmutar el KVM.

- Cuenta cada pulsación física una vez, identificada por posición y capa
  efectiva. La capa efectiva es la que aporta el keycode. Por ejemplo, si NAV
  está activa y la posición es transparente en NAV, atribuye la pulsación a la
  capa inferior que la resuelve. Cuenta las activaciones de capa por separado.
- Asocia los agregados con el identificador de layout y la categoría de
  sistema operativo efectiva (macOS, Windows, Linux o sin determinar). La
  distribución por mano y dedo se puede calcular en el ordenador a partir de
  las posiciones.
- Limita la recogida a recuentos y sus metadatos de agrupación. Quedan fuera
  el texto, las secuencias de teclas, los eventos y tiempos por pulsación, las
  aplicaciones activas y los identificadores de los equipos. Mantén los
  agregados y sus informes en almacenamiento local y privado.
- Empieza evaluando contadores en RAM con exportaciones periódicas. El
  reinicio del KVM puede perder lo acumulado desde la última exportación.
  Mide esa pérdida, registra los reinicios o huecos que se puedan detectar y
  comprueba que las lecturas repetidas no dupliquen recuentos. La EEPROM de
  usuario queda reservada para ZSA.

El formato y el transporte se decidirán tras comprobar si Raw HID puede
coexistir con el tráfico de ZSA y Oryx. Un recuento de 32 bits por posición y
capa ocuparía 832 bytes para 52 posiciones y cuatro capas, o 3328 bytes con
cuatro categorías de sistema simultáneas. Es una estimación de los contadores.
La compilación de referencia determinará el margen real de RAM y flash.

## Comparación mecanográfica

Monkeytype aporta pruebas de mecanografía en condiciones controladas. El
histórico anterior a los cambios servirá de referencia para interpretar la
evolución atribuible a la práctica. El análisis local debe recoger velocidad
(WPM y WPM brutas), precisión, consistencia y frecuencia y duración de la
práctica según los campos disponibles. Solo se estudiarán errores por letra,
incluidas B, Y, F y J, si la exportación tiene esa granularidad.

Empieza con importación manual. Para repetir una prueba, conserva idioma,
corpus, modo, duración y puntuación, y registra el teclado y las versiones de
firmware y layout. La versión de layout permite comparar los resultados con
los agregados de uso cuando se conoce. Conserva el CSV, el historial y los
resultados personales en almacenamiento privado fuera del repositorio.

## Experimentos del layout

| Caso de uso | Qué debe comprobar el experimento |
| --- | --- |
| Uso a una mano | Acceder a navegación, edición y atajos frecuentes con una sola mano en las tareas acordadas. Comprobar la entrada y salida de las capas y que ninguna activación accidental persista. |
| Modificadores arbitrarios | Combinar Ctrl, Alt, Shift y GUI con la tecla que requiera el atajo, incluso al cambiar de capa. Mantener el acceso a Ctrl real y el comportamiento por sistema de `U_MAIN`. Comprobar pulsación, repetición y liberación sin modificadores residuales en los tres sistemas. |
| META | Evaluar el acceso a Rex y a las funciones de sistema, pantallas y LED. La referencia vigente exige mantener NAV y SYM a la vez. Cualquier acceso experimental debe mantener deliberadas las acciones de entrar en el bootloader y borrar la configuración. |

Define la tarea, la métrica y la prueba de regresión antes de cambiar una
asignación. Compara velocidad, precisión, consistencia y esfuerzo percibido
con la referencia. Los modificadores en la fila de inicio y los mod-taps están
sujetos a las restricciones de [AGENTS.md](AGENTS.md).

## Corne inalámbrico

El Corne queda como plataforma futura de experimentación con ZMK. Las
acciones semánticas y los criterios de comparación del Voyager servirán para
evaluar qué se puede trasladar a su geometría, a otras teclas de pulgar y a la
conexión inalámbrica. Las decisiones de hardware y de implementación siguen
abiertas. El funcionamiento diario del Voyager sigue siendo la referencia.
