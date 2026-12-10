/*
  Prueba de carga: varios servos a la vez para ver hasta dónde llega la fuente

  Servos en los canales 0, 1, 2... (NUM_SERVOS), todos alimentados por la
  clema V+. Arduino por USB. GND comunes.

  MODO 1: SIMULTÁNEO SUAVE   - todos se mueven a la vez, poco a poco.
  MODO 2: SIMULTÁNEO DE GOLPE - todos saltan de un extremo al otro a la vez.
          Es el PEOR CASO: máximo pico de corriente.
  MODO 3: ESCALONADO          - cada servo arranca un poco después del
          anterior (como harán los pétalos). Debería ser el más llevadero.

  Prueba recomendada: empieza con NUM_SERVOS = 2 y MODO 1, luego MODO 2.
  Después sube a 3 servos y repite. Compara con el MODO 3.

  QUÉ OBSERVAR
  - Polímetro (o osciloscopio) en la clema V+/GND: cuánto cae la tensión
    durante el movimiento. Por debajo de ~4,5 V los servos sufren.
  - Servos que tiemblan, dan tirones, se quedan a medio camino o pierden
    fuerza: la fuente no llega.
  - Si la fuente se protege, puede cortar y volver a arrancar sola.
  - El servo/fuente no deberían calentarse en una prueba corta.
*/

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

#define MODO        1          // 1 = simultáneo suave, 2 = de golpe, 3 = escalonado
#define NUM_SERVOS  3         // servos conectados en los canales 0..NUM_SERVOS-1

#define OSCILADOR  27607362    // calibrado con osciloscopio (10/12/2026)
#define FREQ_SERVO 50          // Hz

#define PULSO_CENTRO 1500      // us
#define PULSO_MIN     600      // us  (lejos de los topes 500/2500)
#define PULSO_MAX    2400      // us

#define PASO      10           // us por paso
#define ESPERA    15           // ms entre pasos
#define DESFASE   30           // pasos de retraso entre servos (MODO 3)
#define PAUSA   2000           // ms de pausa en cada extremo

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();   // dirección 0x40

// Pone todos los servos en el mismo pulso
void todos(int us) {
  for (int c = 0; c < NUM_SERVOS; c++) pwm.writeMicroseconds(c, us);
}

// Todos a la vez, poco a poco, de 'desde' a 'hasta'
void simultaneoSuave(int desde, int hasta) {
  int paso = (hasta > desde) ? PASO : -PASO;
  for (int us = desde; (paso > 0) ? us <= hasta : us >= hasta; us += paso) {
    todos(us);
    delay(ESPERA);
  }
  todos(hasta);
}

// Cada servo arranca DESFASE pasos después del anterior
void escalonado(int desde, int hasta) {
  int pasos = abs(hasta - desde) / PASO;
  int total = pasos + DESFASE * (NUM_SERVOS - 1);
  for (int t = 0; t <= total; t++) {
    for (int c = 0; c < NUM_SERVOS; c++) {
      int k = constrain(t - c * DESFASE, 0, pasos);   // paso de este servo
      int us = desde + ((hasta > desde) ? k : -k) * PASO;
      pwm.writeMicroseconds(c, us);
    }
    delay(ESPERA);
  }
}

void setup() {
  Serial.begin(9600);
  Serial.print("Prueba de carga - servos: ");
  Serial.print(NUM_SERVOS);
  Serial.print("  modo: ");
  Serial.println(MODO);

  pwm.begin();
  pwm.setOscillatorFrequency(OSCILADOR);
  pwm.setPWMFreq(FREQ_SERVO);
  delay(10);

  // Llevamos los servos al centro de uno en uno para no pedir
  // toda la corriente de golpe al arrancar
  for (int c = 0; c < NUM_SERVOS; c++) {
    pwm.writeMicroseconds(c, PULSO_CENTRO);
    delay(500);
  }
  delay(1000);
  simultaneoSuave(PULSO_CENTRO, PULSO_MIN);
  delay(PAUSA);
}

void loop() {
  Serial.println("-> MAX");
#if MODO == 1
  simultaneoSuave(PULSO_MIN, PULSO_MAX);
#elif MODO == 2
  todos(PULSO_MAX);
#else
  escalonado(PULSO_MIN, PULSO_MAX);
#endif
  delay(PAUSA);

  Serial.println("-> MIN");
#if MODO == 1
  simultaneoSuave(PULSO_MAX, PULSO_MIN);
#elif MODO == 2
  todos(PULSO_MIN);
#else
  escalonado(PULSO_MAX, PULSO_MIN);
#endif
  delay(PAUSA);
}
