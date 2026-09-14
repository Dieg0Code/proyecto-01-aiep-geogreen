#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ============================================================
//  GeoGreen - HC-SR04 + semáforo + OLED + buzzer
//
//  Versión breve para estudiar el recorrido completo:
//  SENSAR distancia -> CALCULAR llenado -> DECIDIR estado -> ACTUAR.
//
//  Para la demostración física final se usa ../geogreen_proto, que agrega
//  filtrado e histéresis para estabilizar el valor cuando se mueve la mano.
// ============================================================

// Semáforo común. Cada LED lleva una resistencia de 220 o 330 ohm.
const int PIN_ROJO = 2;
const int PIN_AMARILLO = 3;
const int PIN_VERDE = 4;

// HC-SR04: TRIG envía el pulso y ECHO informa cuánto tardó en regresar.
const int PIN_BUZZER = 8;
const int PIN_TRIG = 9;
const int PIN_ECHO = 10;

// OLED SSD1306 I2C 128x64. SDA y SCL son las líneas de comunicación I2C;
// 0x3C es la dirección habitual de esta pantalla.
Adafruit_SSD1306 pantalla(128, 64, &Wire, -1);
bool pantallaDisponible = false;

// Geometría de escritorio para usar el sensor con la mano.
// Lejos (25 cm) representa vacío; cerca (3 cm) representa lleno.
const float DISTANCIA_VACIO_CM = 25.0;
const float DISTANCIA_LLENO_CM = 3.0;

void encenderSemaforo(int estado) {
  // Usamos un solo número para representar el estado:
  // 0 = verde, 1 = amarillo, 2 = rojo.
  digitalWrite(PIN_VERDE, estado == 0 ? HIGH : LOW);
  digitalWrite(PIN_AMARILLO, estado == 1 ? HIGH : LOW);
  digitalWrite(PIN_ROJO, estado == 2 ? HIGH : LOW);

  // Solo el estado rojo necesita una alerta adicional al color.
  if (estado == 2) tone(PIN_BUZZER, 1800);
  else noTone(PIN_BUZZER);
}

float leerDistanciaCm() {
  // El HC-SR04 comienza a medir cuando recibe un pulso HIGH de 10 us.
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  // pulseIn mide el tiempo de viaje completo. El limite de 30 ms impide que
  // una desconexión congele el resto del programa.
  unsigned long duracion = pulseIn(PIN_ECHO, HIGH, 30000UL);
  if (duracion == 0) return -1.0;

  // Velocidad del sonido: 0.0343 cm/us. Se divide por dos por la ida y vuelta.
  return duracion * 0.0343 / 2.0;
}

int calcularLlenado(float distancia) {
  // Convertir a porcentaje hace que la lectura sea comprensible sin conocer
  // la geometría del montaje. constrain mantiene el resultado entre 0 y 100.
  float porcentaje = (DISTANCIA_VACIO_CM - distancia) * 100.0 /
                     (DISTANCIA_VACIO_CM - DISTANCIA_LLENO_CM);
  return constrain((int)round(porcentaje), 0, 100);
}

void dibujarPantalla(float distancia, int porcentaje, int estado) {
  // El programa puede continuar aunque la OLED esté desconectada.
  if (!pantallaDisponible) return;

  const char *texto = estado == 2 ? "LLENO" : estado == 1 ? "MEDIO" : "BAJO";
  pantalla.clearDisplay();
  pantalla.setTextColor(SSD1306_WHITE);
  pantalla.setTextSize(1);
  pantalla.setCursor(0, 0);
  pantalla.print("GeoGreen  ");
  pantalla.print(texto);
  pantalla.setTextSize(2);
  pantalla.setCursor(0, 20);
  pantalla.print(porcentaje);
  pantalla.print(" %");
  pantalla.setTextSize(1);
  pantalla.setCursor(0, 48);
  pantalla.print(distancia, 1);
  pantalla.print(" cm");
  pantalla.display();
}

void autotest() {
  // Al arrancar encendemos cada LED. Esto permite detectar rápidamente un LED
  // invertido, una resistencia mal puesta o un cable suelto.
  const int pines[] = {PIN_VERDE, PIN_AMARILLO, PIN_ROJO};
  for (int pin : pines) {
    digitalWrite(pin, HIGH);
    delay(500);
    digitalWrite(pin, LOW);
  }
}

void setup() {
  // setup() prepara todos los componentes una sola vez.
  Serial.begin(9600);
  pinMode(PIN_ROJO, OUTPUT);
  pinMode(PIN_AMARILLO, OUTPUT);
  pinMode(PIN_VERDE, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  pantallaDisponible = pantalla.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  autotest();
}

void loop() {
  // Este bloque se repite: medir -> validar -> calcular -> responder.
  float distancia = leerDistanciaCm();
  if (distancia < 0 || distancia > 400) {
    noTone(PIN_BUZZER);
    Serial.println("Sin eco: revise posición y conexiones");
    delay(250);
    return;
  }

  // Operador ternario: una forma compacta de elegir rojo, amarillo o verde.
  int porcentaje = calcularLlenado(distancia);
  int estado = porcentaje >= 80 ? 2 : porcentaje >= 40 ? 1 : 0;

  encenderSemaforo(estado);
  dibujarPantalla(distancia, porcentaje, estado);

  Serial.print("Distancia: ");
  Serial.print(distancia, 1);
  Serial.print(" cm | Llenado: ");
  Serial.print(porcentaje);
  Serial.println(" %");
  delay(200);
}
