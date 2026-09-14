#include <DHT.h>

// ============================================================
//  GeoGreen - DHT11 + semáforo de cambio de humedad
//
//  La humedad normal cambia según la sala. Por eso no usamos un número fijo:
//  primero aprendemos el ambiente y luego medimos cuánto aumenta la humedad.
//  Acercar la respiración permite producir ese cambio durante la demostración.
// ============================================================

// Pines del semáforo común y señal S del módulo KY-015/DHT11.
const int PIN_ROJO = 2;
const int PIN_AMARILLO = 3;
const int PIN_VERDE = 4;
const int PIN_DHT = 7;

#define TIPO_DHT DHT11

// Este objeto reúne el pin y el modelo de sensor que utilizará la biblioteca.
DHT dht(PIN_DHT, TIPO_DHT);

// humedadBase guarda el promedio inicial de la sala. calibrado evita comenzar
// a comparar antes de completar las cuatro muestras.
float humedadBase = 0;
bool calibrado = false;

void encenderSemaforo(int estado) {
  // Convención común: 0 = verde, 1 = amarillo, 2 = rojo.
  digitalWrite(PIN_VERDE, estado == 0 ? HIGH : LOW);
  digitalWrite(PIN_AMARILLO, estado == 1 ? HIGH : LOW);
  digitalWrite(PIN_ROJO, estado == 2 ? HIGH : LOW);
}

void autotest() {
  // Si los tres LEDs se encienden al iniciar, sabemos que el semáforo está
  // cableado antes de culpar al sensor o al código.
  const int pines[] = {PIN_VERDE, PIN_AMARILLO, PIN_ROJO};
  for (int pin : pines) {
    digitalWrite(pin, HIGH);
    delay(500);
    digitalWrite(pin, LOW);
  }
}

void calibrarHumedad() {
  // Promediamos cuatro lecturas válidas para que una sola medición extraña no
  // defina la referencia de toda la demostración.
  Serial.println("Calibrando humedad ambiente durante unos segundos...");
  float suma = 0;
  int validas = 0;

  while (validas < 4) {
    // readHumidity devuelve NaN si no pudo comunicarse con el DHT11.
    float humedad = dht.readHumidity();
    if (!isnan(humedad)) {
      suma += humedad;
      validas++;
      Serial.print("Muestra ");
      Serial.print(validas);
      Serial.print(": ");
      Serial.print(humedad, 1);
      Serial.println(" %");
    }
    delay(2000);
  }

  // Promedio = suma de las mediciones / cantidad de mediciones.
  humedadBase = suma / validas;
  calibrado = true;
  Serial.print("Humedad base: ");
  Serial.print(humedadBase, 1);
  Serial.println(" %. Acerque la respiración al sensor para elevarla.");
}

void setup() {
  // setup() se ejecuta una vez: prepara LEDs, sensor y referencia ambiental.
  Serial.begin(9600);
  pinMode(PIN_ROJO, OUTPUT);
  pinMode(PIN_AMARILLO, OUTPUT);
  pinMode(PIN_VERDE, OUTPUT);
  dht.begin();
  autotest();
  calibrarHumedad();
}

void loop() {
  // El programa no continúa hasta tener una humedad base confiable.
  if (!calibrado) return;

  float humedad = dht.readHumidity();
  float temperatura = dht.readTemperature();

  if (isnan(humedad) || isnan(temperatura)) {
    Serial.println("Lectura DHT11 inválida: revise S, + y -");
    encenderSemaforo(2);
    delay(2000);
    return;
  }

  // Nos interesa el cambio respecto del ambiente, no solamente el valor bruto.
  // Menos de +3 puntos = verde; +3 a +7.9 = amarillo; +8 o más = rojo.
  float aumento = humedad - humedadBase;
  int estado = aumento >= 8.0 ? 2 : aumento >= 3.0 ? 1 : 0;
  encenderSemaforo(estado);

  Serial.print("Temperatura: ");
  Serial.print(temperatura, 1);
  Serial.print(" C | Humedad: ");
  Serial.print(humedad, 1);
  Serial.print(" % | Cambio: ");
  Serial.print(aumento, 1);
  Serial.println(" puntos");

  // El DHT11 es lento; leerlo más seguido no produce información nueva.
  delay(2000);
}
