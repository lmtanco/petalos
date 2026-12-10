/*
  Prueba de extremos del servo (MG995) en el canal 0

  Mueve el servo hasta cerca de sus extremos para conocer su recorrido real.
  Dos modos:

  MODO 1: barrido automático entre PULSO_MIN y PULSO_MAX, con pausa en
          cada extremo.

  MODO 2: control manual desde el Monitor Serie (9600 baudios, "Nueva línea").
          Escribe un número en microsegundos (p. ej. 2300) y pulsa Enter:
          el servo va a esa posición. Sirve para buscar con calma el límite
          real de cada servo y, más adelante, de cada pétalo.

  CÓMO RECONOCER EL TOPE MECÁNICO
  Si en un extremo el servo ZUMBA, vibra o se calienta, está empujando
  contra su tope: consume mucho y se puede dañar. Vuelve atrás de inmediato
  y usa como límite un valor unos 50-100 us más hacia el centro.

  Valores habituales en un MG995: de ~500 a ~2500 us (unos 180 grados),
  pero cada unidad es distinta. Por eso empezamos en 600-2400.

  Alimentación: servos por la clema V+ (5 V), Arduino por USB, GND comunes.
*/

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

#define MODO 2                 // 1 = barrido automático, 2 = manual por Serial

#define CANAL      0
#define OSCILADOR  27607362    // calibrado con osciloscopio (10/12/2026)
#define FREQ_SERVO 50          // Hz

#define PULSO_CENTRO 1500      // us
#define PULSO_MIN     550      // us  -> si zumba, súbelo
#define PULSO_MAX    2500      // us  -> si zumba, bájalo

#define LIMITE_ABS_MIN  500    // el modo manual nunca baja de aquí
#define LIMITE_ABS_MAX 2500    // ni sube de aquí

#define PASO      10           // us por paso en el barrido
#define ESPERA    15           // ms entre pasos (más alto = más lento)
#define PAUSA   1500           // ms de pausa en cada extremo

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();   // dirección 0x40

int posicion = PULSO_CENTRO;   // última posición enviada (us)

// Mueve el servo suavemente desde la posición actual hasta 'destino'
void moverSuave(int destino) {
  int paso = (destino > posicion) ? PASO : -PASO;
  while (abs(destino - posicion) > PASO) {
    posicion += paso;
    pwm.writeMicroseconds(CANAL, posicion);
    delay(ESPERA);
  }
  posicion = destino;
  pwm.writeMicroseconds(CANAL, posicion);
}

void setup() {
  Serial.begin(9600);
  Serial.println("Prueba de extremos - canal 0");

  pwm.begin();
  pwm.setOscillatorFrequency(OSCILADOR);
  pwm.setPWMFreq(FREQ_SERVO);
  delay(10);

  pwm.writeMicroseconds(CANAL, posicion);      // empieza en el centro
  delay(1000);

#if MODO == 2
  Serial.print("Escribe un valor en us (");
  Serial.print(LIMITE_ABS_MIN);
  Serial.print("-");
  Serial.print(LIMITE_ABS_MAX);
  Serial.println(") y pulsa Enter. 0 = soltar el servo.");
#endif
}

void loop() {
#if MODO == 1
  Serial.print("-> MIN "); Serial.println(PULSO_MIN);
  moverSuave(PULSO_MIN);
  delay(PAUSA);

  Serial.print("-> MAX "); Serial.println(PULSO_MAX);
  moverSuave(PULSO_MAX);
  delay(PAUSA);

#else
  if (Serial.available()) {
    int valor = Serial.parseInt();
    while (Serial.available()) Serial.read();  // limpia el resto de la línea

    if (valor == 0) {
      pwm.setPWM(CANAL, 0, 4096);               // sin pulso: servo suelto
      Serial.println("Servo suelto (sin pulso)");
    } else {
      valor = constrain(valor, LIMITE_ABS_MIN, LIMITE_ABS_MAX);
      Serial.print("-> "); Serial.print(valor); Serial.println(" us");
      moverSuave(valor);
    }
  }
#endif
}
