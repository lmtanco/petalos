/*
  Prueba PCA9685 + 1 servo en el canal 0 (conector más a la izquierda)

  PASO 1 (MODO = 1, SIN servo): pulso fijo de 1500 us en el canal 0.
     Osciloscopio: sonda en el pin PWM del canal 0 (fila superior),
     masa en GND. Debes ver:
       - periodo de 20 ms (50 Hz)
       - pulso alto de 1,5 ms
     Si el periodo no es 20 ms, ajusta OSCILADOR:
       periodo medido > 20 ms  -> baja OSCILADOR
       periodo medido < 20 ms  -> sube OSCILADOR
     (regla de tres: OSCILADOR_nuevo = OSCILADOR * 20 ms / periodo_medido)

  PASO 2 (MODO = 2, CON servo y V+ alimentado por la clema):
     barrido lento y seguro entre PULSO_MIN y PULSO_MAX.

  Conexión Arduino -> PCA9685: GND-GND, 5V-VCC, SDA-SDA, SCL-SCL
*/

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

#define MODO 2                 // 1 = osciloscopio, 2 = servo

#define CANAL      0
#define OSCILADOR  27607362    // calibrado con osciloscopio (10/12/2026): 27 MHz daba 19,56 ms
#define FREQ_SERVO 50          // Hz

#define PULSO_CENTRO 1500      // us
#define PULSO_MIN    1000      // us  (valores conservadores para empezar)
#define PULSO_MAX    2000      // us

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();   // dirección 0x40

void setup() {
  Serial.begin(9600);
  Serial.println("Prueba PCA9685 - canal 0");

  pwm.begin();
  pwm.setOscillatorFrequency(OSCILADOR);
  pwm.setPWMFreq(FREQ_SERVO);
  delay(10);

  pwm.writeMicroseconds(CANAL, PULSO_CENTRO);   // empieza siempre en el centro
}

void loop() {
#if MODO == 1
  // Nada que hacer: el PCA9685 mantiene el pulso él solo.
  // Puedes medir con el osciloscopio el tiempo que quieras.

#else
  // Barrido lento ida y vuelta
  for (int us = PULSO_MIN; us <= PULSO_MAX; us += 10) {
    pwm.writeMicroseconds(CANAL, us);
    delay(20);
  }
  delay(500);
  for (int us = PULSO_MAX; us >= PULSO_MIN; us -= 10) {
    pwm.writeMicroseconds(CANAL, us);
    delay(20);
  }
  delay(500);
#endif
}
