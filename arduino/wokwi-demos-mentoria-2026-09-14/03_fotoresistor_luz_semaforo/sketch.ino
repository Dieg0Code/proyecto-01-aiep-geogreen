// ============================================================
//  GeoGreen - Nivel de iluminacion con semaforo
//
//  Un fotoresistor cambia su resistencia segun la cantidad de luz. El modulo
//  transforma ese cambio en un voltaje que Arduino puede leer por una entrada
//  analogica. Luego el programa convierte el numero en verde, amarillo o rojo.
// ============================================================

// En Wokwi usamos su modulo fotoresistor; en el kit fisico usamos el KY-018.
// AO/S se conecta a A0 porque necesitamos leer un rango, no solamente ON/OFF.
const int PIN_SENSOR_LUZ = A0;

// El semaforo conserva los mismos pines de las otras demos.
const int PIN_LED_ROJO = 2;
const int PIN_LED_AMARILLO = 3;
const int PIN_LED_VERDE = 4;

void mostrarSemaforo(int lectura) {
  // analogRead() entrega un numero entre 0 y 1023 en este Arduino Uno.
  // En el modulo simulado, mas oscuridad produce un numero ADC mas alto.
  // Estos dos limites son el lugar mas sencillo para experimentar.
  //
  //   0 a 349    -> verde: ambiente iluminado
  //   350 a 699  -> amarillo: luz intermedia
  //   700 a 1023 -> rojo: ambiente oscuro
  digitalWrite(PIN_LED_VERDE, lectura < 350);
  digitalWrite(PIN_LED_AMARILLO, lectura >= 350 && lectura < 700);
  digitalWrite(PIN_LED_ROJO, lectura >= 700);
}

void setup() {
  // setup() se ejecuta una sola vez: configura los LEDs como salidas.
  Serial.begin(9600);
  pinMode(PIN_LED_ROJO, OUTPUT);
  pinMode(PIN_LED_AMARILLO, OUTPUT);
  pinMode(PIN_LED_VERDE, OUTPUT);

  Serial.println("GEOGREEN | LUZ");
  Serial.println("Mueve el control de iluminacion del fotoresistor.");
}

void loop() {
  // 1. SENSAR: tomamos una muestra del voltaje presente en A0.
  int lectura = analogRead(PIN_SENSOR_LUZ);

  // 2. DECIDIR Y ACTUAR: elegimos un color segun el numero recibido.
  mostrarSemaforo(lectura);

  // 3. INFORMAR: mostramos tanto el numero crudo como su interpretacion.
  Serial.print("Lectura analogica: ");
  Serial.print(lectura);

  if (lectura < 350) {
    Serial.println(" | Ambiente iluminado");
  } else if (lectura < 700) {
    Serial.println(" | Luz intermedia");
  } else {
    Serial.println(" | Ambiente oscuro");
  }

  // Una pausa corta hace legible el Monitor Serie y evita datos innecesarios.
  delay(300);
}
