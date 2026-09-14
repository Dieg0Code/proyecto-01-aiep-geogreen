#include <Arduino.h>

// ============================================================
//  GeoGreen - Prototipo Arduino UNO
//  Mide el llenado de un contenedor con un sensor ultrasonico
//  HC-SR04 y lo muestra con un semaforo de LEDs + buzzer.
// ============================================================

// --- Pines: cada constante representa un cable del circuito ---
const int PIN_TRIG     = 9;   // Arduino envia por aqui el pulso ultrasonico.
const int PIN_ECHO     = 10;  // Arduino recibe por aqui el eco del pulso.
const int PIN_VERDE    = 4;   // Nivel bajo: todavia hay espacio disponible.
const int PIN_AMARILLO = 3;   // Nivel medio: conviene comenzar a vigilar.
const int PIN_ROJO     = 2;   // Nivel alto: el contenedor esta lleno.
const int PIN_BUZZER   = 8;   // Alerta sonora cuando se alcanza el nivel rojo.

// --- Modelo del contenedor simulado ---
// El sensor esta en la tapa y mira hacia abajo. Por eso ocurre algo que puede
// parecer al reves: una distancia grande significa "vacio" y una distancia
// pequena significa "lleno".
const float DIST_VACIO = 100.0;  // 100 cm desde la tapa al fondo = 0 %.
const float DIST_LLENO = 10.0;   // 10 cm desde la tapa al residuo = 100 %.

// Estos limites se pueden cambiar para experimentar con otro semaforo.
const int UMBRAL_MEDIO = 40;  // Menos de 40 %: verde.
const int UMBRAL_ALTO  = 80;  // Desde 80 %: rojo y buzzer.

float medirDistanciaCm() {
  // TRIG necesita un pulso de 10 microsegundos para iniciar la medicion.
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  // ECHO permanece en HIGH durante el viaje de ida y vuelta del sonido.
  // El timeout evita que el programa quede esperando para siempre.
  unsigned long duracion = pulseIn(PIN_ECHO, HIGH, 30000UL);
  if (duracion == 0) return DIST_VACIO;

  // 0.0343 cm/us es aproximadamente la velocidad del sonido.
  // Dividimos por dos porque el pulso va hasta el objeto y luego regresa.
  return duracion * 0.0343 / 2.0;
}

int calcularLlenado(float distancia) {
  // Transformamos centimetros en una escala mas facil de entender: 0 a 100 %.
  float pct = (DIST_VACIO - distancia) * 100.0 / (DIST_VACIO - DIST_LLENO);

  // Proteccion: aunque el objeto salga del rango, nunca mostramos menos de
  // 0 % ni mas de 100 %.
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  return (int)round(pct);
}

// millis() permite recordar el tiempo sin necesitar un reloj externo.
const unsigned long INTERVALO_ALERTA_MS = 15UL * 60UL * 1000UL;
unsigned long ultimaAlerta = 0;
bool alertaArmada = true;

void pipPip() {
  // Dos tonos breves son suficientes para avisar sin dejar un sonido continuo.
  for (int i = 0; i < 2; i++) {
    tone(PIN_BUZZER, 2000);
    delay(120);
    noTone(PIN_BUZZER);
    delay(120);
  }
}

void mostrarEstado(int porcentaje) {
  // Las tres variables responden una pregunta sencilla: ¿en que rango estamos?
  bool amarillo = porcentaje >= UMBRAL_MEDIO && porcentaje < UMBRAL_ALTO;
  bool rojo = porcentaje >= UMBRAL_ALTO;
  bool verde = porcentaje < UMBRAL_MEDIO;

  digitalWrite(PIN_VERDE, verde ? HIGH : LOW);
  digitalWrite(PIN_AMARILLO, amarillo ? HIGH : LOW);
  digitalWrite(PIN_ROJO, rojo ? HIGH : LOW);

  if (rojo) {
    // Suena al entrar en rojo y luego, si continua lleno, cada 15 minutos.
    if (alertaArmada || millis() - ultimaAlerta >= INTERVALO_ALERTA_MS) {
      pipPip();
      ultimaAlerta = millis();
      alertaArmada = false;
    }
  } else {
    // Cuando deja de estar lleno, armamos de nuevo la proxima alerta.
    noTone(PIN_BUZZER);
    alertaArmada = true;
  }
}

void setup() {
  // setup() se ejecuta una sola vez cuando Arduino comienza.
  Serial.begin(9600);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_VERDE, OUTPUT);
  pinMode(PIN_AMARILLO, OUTPUT);
  pinMode(PIN_ROJO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
}

void loop() {
  // El ciclo completo es: SENSAR -> CALCULAR -> ACTUAR -> INFORMAR.
  float distancia = medirDistanciaCm();
  int porcentaje = calcularLlenado(distancia);
  mostrarEstado(porcentaje);

  Serial.print("Distancia: ");
  Serial.print(distancia, 1);
  Serial.print(" cm  |  Llenado: ");
  Serial.print(porcentaje);
  Serial.println(" %");

  delay(500);
}
