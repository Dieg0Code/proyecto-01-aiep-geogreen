#include <DHT.h>

// ============================================================
//  GeoGreen - Humedad ambiental con semaforo
//
//  El sensor entrega dos datos: temperatura y humedad. En esta demo usamos
//  la humedad para tomar la decision y dejamos la temperatura como informacion
//  adicional en el Monitor Serie.
// ============================================================

// Wokwi ofrece el DHT22. El modulo azul del kit fisico es un DHT11: ambos se
// programan con la misma biblioteca, pero al pasar a la placa hay que cambiar
// DHT22 por DHT11.
#define PIN_DHT 7
#define TIPO_DHT DHT22

// Mantenemos D2, D3 y D4 en todas las demos. Asi podemos cambiar el sensor sin
// tener que volver a construir el semaforo.
const int PIN_LED_ROJO = 2;
const int PIN_LED_AMARILLO = 3;
const int PIN_LED_VERDE = 4;

DHT dht(PIN_DHT, TIPO_DHT);

void mostrarSemaforo(float humedad) {
  // Rangos didacticos, elegidos para recorrer facilmente los tres estados con
  // el control deslizante de Wokwi. No son una norma de salud o confort.
  //
  //   menos de 60 % -> verde
  //   60 a 74.9 %   -> amarillo
  //   75 % o mas    -> rojo
  digitalWrite(PIN_LED_VERDE, humedad < 60.0);
  digitalWrite(PIN_LED_AMARILLO, humedad >= 60.0 && humedad < 75.0);
  digitalWrite(PIN_LED_ROJO, humedad >= 75.0);
}

void setup() {
  // setup() prepara las salidas y despierta el sensor una sola vez.
  Serial.begin(9600);
  pinMode(PIN_LED_ROJO, OUTPUT);
  pinMode(PIN_LED_AMARILLO, OUTPUT);
  pinMode(PIN_LED_VERDE, OUTPUT);
  dht.begin();

  Serial.println("GEOGREEN | HUMEDAD");
  Serial.println("Mueve el control de humedad del DHT22.");
}

void loop() {
  // 1. SENSAR: pedimos al DHT sus dos mediciones.
  float humedad = dht.readHumidity();
  float temperatura = dht.readTemperature();

  // isnan significa "no es un numero". Puede ocurrir si el sensor esta mal
  // conectado o si intentamos leerlo antes de que termine una medicion.
  if (isnan(humedad) || isnan(temperatura)) {
    // Apagamos las salidas porque no hay datos confiables para decidir.
    digitalWrite(PIN_LED_ROJO, LOW);
    digitalWrite(PIN_LED_AMARILLO, LOW);
    digitalWrite(PIN_LED_VERDE, LOW);
    Serial.println("No se pudo leer el sensor");
    delay(1000);
    return;
  }

  // 2. DECIDIR Y ACTUAR: convertimos la humedad en un color.
  mostrarSemaforo(humedad);

  // 3. INFORMAR: el Monitor Serie nos deja ver el dato que origino la decision.
  Serial.print("Temperatura: ");
  Serial.print(temperatura, 1);
  Serial.print(" C | Humedad: ");
  Serial.print(humedad, 1);
  Serial.println(" %");

  // Los sensores DHT son lentos; no tiene sentido consultarlos miles de veces.
  delay(1000);
}
