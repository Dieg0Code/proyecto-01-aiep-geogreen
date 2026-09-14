// ============================================================
//  GeoGreen - KY-018 + semáforo de iluminación
//
//  El KY-018 contiene un fotoresistor: su respuesta cambia con la luz. Como
//  cada módulo y cada sala pueden producir números diferentes, esta demo mide
//  primero sus propios extremos oscuro y claro antes de tomar decisiones.
// ============================================================

// La señal S del KY-018 va a A0. Una entrada analógica permite observar todo
// el rango entre oscuro y claro; una entrada digital solo entregaría 0 o 1.
const int PIN_ROJO = 2;
const int PIN_AMARILLO = 3;
const int PIN_VERDE = 4;
const int PIN_LUZ = A0;

// Estas variables serán reemplazadas durante la calibración.
int lecturaOscura = 0;
int lecturaClara = 1023;

// Guardamos el estado anterior para aplicar histéresis. La histéresis evita
// que una pequeña variación justo en el límite haga parpadear dos LEDs.
int estadoActual = 1;
unsigned long ultimoCambioEstado = 0;

// Un color permanecerá visible al menos este tiempo. Es una decisión didáctica:
// permite observar la secuencia completa aunque la mano cambie la luz muy rápido.
const unsigned long DURACION_MIN_ESTADO_MS = 1000;

void encenderSemaforo(int estado) {
  // Convención compartida por las demos: 0 = verde, 1 = amarillo, 2 = rojo.
  digitalWrite(PIN_VERDE, estado == 0 ? HIGH : LOW);
  digitalWrite(PIN_AMARILLO, estado == 1 ? HIGH : LOW);
  digitalWrite(PIN_ROJO, estado == 2 ? HIGH : LOW);
}

void autotest() {
  // Encender los LEDs uno por uno permite comprobar el cableado antes de medir.
  const int pines[] = {PIN_VERDE, PIN_AMARILLO, PIN_ROJO};
  for (int pin : pines) {
    digitalWrite(pin, HIGH);
    delay(500);
    digitalWrite(pin, LOW);
  }
}

int promedioDurante(unsigned long tiempoMs) {
  // Una sola lectura puede contener ruido eléctrico. Tomar muchas muestras y
  // calcular el promedio entrega un extremo más estable.
  unsigned long inicio = millis();
  long suma = 0;
  int muestras = 0;
  while (millis() - inicio < tiempoMs) {
    suma += analogRead(PIN_LUZ);
    muestras++;
    delay(25);
  }
  return suma / muestras;
}

void calibrar() {
  // Paso 1: enseñamos al programa qué número significa "oscuro".
  // El LED rojo funciona también como instrucción visual: mientras esté
  // encendido, el fotoresistor debe permanecer completamente cubierto.
  encenderSemaforo(2);
  Serial.println("CALIBRACION KY-018");
  Serial.println("ROJO: cubra completamente el sensor.");
  Serial.println("La medicion del extremo oscuro comienza en 5 segundos.");
  delay(5000);
  lecturaOscura = promedioDurante(3000);
  Serial.print("Extremo cubierto: ");
  Serial.println(lecturaOscura);

  // Paso 2: repetimos el proceso con el sensor descubierto o iluminado.
  // El cambio a verde indica que ya puede quitarse la mano y usar una linterna.
  encenderSemaforo(0);
  Serial.println("VERDE: descubra el sensor o ilumínelo.");
  Serial.println("La medicion del extremo iluminado comienza en 5 segundos.");
  delay(5000);
  lecturaClara = promedioDurante(3000);
  Serial.print("Extremo iluminado: ");
  Serial.println(lecturaClara);

  if (abs(lecturaClara - lecturaOscura) < 30) {
    // Sin suficiente diferencia entre los extremos, el porcentaje sería muy
    // sensible al ruido. El aviso pide repetir con mayor contraste.
    Serial.println("Aviso: hubo poco cambio. Repita reiniciando y use más contraste de luz.");
  } else {
    Serial.println("Calibracion completada. Comienza la medicion normal.");
  }
}

int porcentajeLuz(int lectura) {
  // map() traduce el rango real del sensor a una escala intuitiva de 0 a 100.
  // También funciona si el módulo entrega números mayores en oscuridad.
  long porcentaje = map(lectura, lecturaOscura, lecturaClara, 0, 100);
  return constrain((int)porcentaje, 0, 100);
}

int decidirEstadoEstable(int luz) {
  // Si el color acaba de cambiar, todavía no permitimos otro cambio.
  if (millis() - ultimoCambioEstado < DURACION_MIN_ESTADO_MS) {
    return estadoActual;
  }

  // Para cambiar de color se exige cruzar el límite con un pequeño margen.
  // Ejemplo: al entrar en verde (70 %) no se abandona hasta bajar de 60 %.
  int nuevoEstado = estadoActual;

  if (estadoActual == 2) {          // Actualmente rojo.
    if (luz >= 35) nuevoEstado = 1;
  } else if (estadoActual == 1) {   // Actualmente amarillo.
    if (luz < 25) nuevoEstado = 2;
    else if (luz >= 70) nuevoEstado = 0;
  } else {                          // Actualmente verde.
    if (luz < 60) nuevoEstado = 1;
  }

  if (nuevoEstado != estadoActual) {
    estadoActual = nuevoEstado;
    ultimoCambioEstado = millis();
  }

  return estadoActual;
}

void setup() {
  // Fijamos 10 bits para que analogRead entregue valores entre 0 y 1023.
  Serial.begin(9600);
  analogReadResolution(10);
  pinMode(PIN_ROJO, OUTPUT);
  pinMode(PIN_AMARILLO, OUTPUT);
  pinMode(PIN_VERDE, OUTPUT);
  autotest();
  calibrar();
}

void loop() {
  // Ciclo central: SENSAR -> CONVERTIR -> DECIDIR -> ACTUAR -> INFORMAR.
  // Promediamos durante 300 ms. Así se cancelan gran parte del ruido eléctrico
  // y del parpadeo rápido de ampolletas LED que el ojo humano no alcanza a ver.
  int lectura = promedioDurante(300);
  int luz = porcentajeLuz(lectura);

  // La decisión usa histéresis alrededor de los límites 30 % y 65 %.
  int estado = decidirEstadoEstable(luz);
  encenderSemaforo(estado);

  Serial.print("Lectura: ");
  Serial.print(lectura);
  Serial.print(" | Luz relativa: ");
  Serial.print(luz);
  Serial.println(" %");
  delay(100);
}
