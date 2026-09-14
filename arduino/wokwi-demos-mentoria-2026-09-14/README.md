# Demos Wokwi — Mentoría GeoGreen

Tres simulaciones breves del ciclo **sensor → decisión → semáforo**. Cada carpeta
es un proyecto independiente para **Arduino Uno clásico** y contiene todo lo
necesario para abrirla en Wokwi.

## Índice

| Demo | Qué permite cambiar | Archivos principales | Equivalente físico |
|---|---|---|---|
| [`01_hc_sr04_semaforo`](01_hc_sr04_semaforo/) | Distancia al HC-SR04 | `sketch.ino` + `diagram.json` | [`arduino-r4/geogreen_proto`](../../arduino-r4/geogreen_proto/) |
| [`02_dht22_humedad_semaforo`](02_dht22_humedad_semaforo/) | Humedad del DHT22 | `sketch.ino` + `diagram.json` + `libraries.txt` | [`02_dht11_humedad_semaforo`](../../arduino-r4/demos-mentoria-2026-09-14/02_dht11_humedad_semaforo/) |
| [`03_fotoresistor_luz_semaforo`](03_fotoresistor_luz_semaforo/) | Nivel de iluminación | `sketch.ino` + `diagram.json` | [`03_ky018_luz_semaforo`](../../arduino-r4/demos-mentoria-2026-09-14/03_ky018_luz_semaforo/) |

Demo publicada del HC-SR04: <https://wokwi.com/projects/465870536462930945>

## Conexiones comunes

- LED rojo: `D2`
- LED amarillo: `D3`
- LED verde: `D4`
- Humedad: `D7`
- Luz: `A0`
- HC-SR04: `Trig D9`, `Echo D10`; buzzer: `D8`

## Cómo abrir una demo

1. Crear un proyecto de **Arduino Uno** en <https://wokwi.com/projects/new/arduino-uno>.
2. Copiar en él el `sketch.ino` y el `diagram.json` de una misma carpeta.
3. Para humedad, agregar la biblioteca Adafruit DHT indicada en `libraries.txt`.
4. Ejecutar la simulación y hacer clic en el sensor para modificar su valor.

También pueden probarse desde la raíz de esta carpeta:

```bash
bash simular.sh 01_hc_sr04_semaforo
bash simular.sh 02_dht22_humedad_semaforo
bash simular.sh 03_fotoresistor_luz_semaforo
```

## Wokwi y la placa física

Las simulaciones y los montajes físicos **no usan exactamente el mismo código**:

- Wokwi usa valores controlados y umbrales fijos para explicar la lógica.
- El montaje físico usa una **UNO R4 WiFi**, filtra lecturas y se calibra según el
  sensor y el ambiente reales.
- Wokwi ofrece un `DHT22`; el módulo físico KY-015 contiene un `DHT11`.
- El fotoresistor simulado y el KY-018 comparten `A0`, pero pueden entregar rangos
  e incluso sentidos diferentes.

Por eso cada entorno conserva su propio sketch. El principio y el mapa general de
pines se mantienen; lo que cambia es la adaptación al sensor real.
