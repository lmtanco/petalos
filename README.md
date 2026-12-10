# Pétalos

Pruebas de control de servomotores para una flor gigante con pétalos de cartón,
proyecto de estudiantes de la Facultad de Bellas Artes.

## Hardware

- Arduino UNO R4
- Controlador PWM de 16 canales PCA9685 (I²C, dirección 0x40)
- Servomotores MG995
- Fuente de 5 V para los servos en la clema V+ (Arduino alimentado por USB, GND comunes)

Conexión Arduino → PCA9685: `GND-GND`, `5V-VCC`, `SDA-SDA`, `SCL-SCL`.

## Sketches (`Arduino/`)

| Sketch | Qué hace |
|---|---|
| `pwmtest-unservo` | Pulso fijo en el canal 0 para medir con osciloscopio |
| `prueba-50hz` | Calibración del oscilador (modo 1) y barrido seguro de un servo (modo 2) |
| `prueba-extremos` | Recorrido completo del servo, automático o manual por Monitor Serie |
| `prueba-carga` | Varios servos a la vez para comprobar el límite de la fuente |

Requiere la librería **Adafruit PWM Servo Driver** (Gestor de librerías del IDE de Arduino).

## Notas

- Oscilador calibrado para este PCA9685: `27607362` (periodo de 20,0 ms a 50 Hz).
- Recorrido de los MG995: 500–2500 µs.
- Una fuente de 5 V / 2 A no aguanta tres MG995 arrancando a la vez: mover los pétalos de forma escalonada.

## Documentación

- `doc/`: patillaje de la placa (Adafruit).
- [Datasheet PCA9685 (NXP)](https://www.nxp.com/docs/en/data-sheet/PCA9685.pdf)
- [Guía de Adafruit](https://learn.adafruit.com/16-channel-pwm-servo-driver)
