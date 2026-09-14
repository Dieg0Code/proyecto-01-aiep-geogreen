# Demos físicas — Mentoría GeoGreen

Índice de los tres ejemplos preparados para la **Arduino UNO R4 WiFi**. Todos
mantienen el mismo semáforo y muestran el ciclo **medir → decidir → responder**.

## Índice

| Demo física | Sensor y señal | Código que se debe cargar | Comportamiento |
|---|---|---|---|
| Nivel de llenado | HC-SR04: `Trig D9`, `Echo D10` | [`../geogreen_proto`](../geogreen_proto/) | OLED, semáforo, buzzer, matriz y lectura filtrada |
| Humedad ambiental | KY-015/DHT11: `S → D7` | [`02_dht11_humedad_semaforo.ino`](02_dht11_humedad_semaforo/02_dht11_humedad_semaforo.ino) | Aprende la humedad inicial y detecta su aumento |
| Nivel de luz | KY-018: `S → A0` | [`03_ky018_luz_semaforo.ino`](03_ky018_luz_semaforo/03_ky018_luz_semaforo.ino) | Se calibra cubierto e iluminado antes de medir |

La carpeta [`01_hc_sr04_oled_semaforo`](01_hc_sr04_oled_semaforo/) conserva una
versión simplificada de referencia. Para la demostración física del HC-SR04 se
usa `geogreen_proto`, que es el prototipo completo ya validado.

## Semáforo común

Cada LED lleva una resistencia de **220 Ω o 330 Ω** en serie.

| LED | Conexión |
|---|---|
| Rojo | `D2 → resistencia → ánodo`; cátodo a GND |
| Amarillo | `D3 → resistencia → ánodo`; cátodo a GND |
| Verde | `D4 → resistencia → ánodo`; cátodo a GND |

Los módulos KY se conectan leyendo las letras impresas en su placa:
`S` a la señal indicada, `+` a `5V` y `-` a `GND`.

## Qué código corresponde a cada entorno

- Los sketches de esta carpeta están adaptados a los **sensores físicos**.
- Las versiones de Wokwi están en
  [`arduino/wokwi-demos-mentoria-2026-09-14`](../../arduino/wokwi-demos-mentoria-2026-09-14/)
  y usan código separado.
- El DHT físico es `DHT11`; Wokwi simula un `DHT22`.
- El KY-018 físico necesita calibración; Wokwi puede trabajar con umbrales fijos.

## Carga rápida

Desde la raíz del repositorio:

```bash
# HC-SR04 completo
pio run -d arduino-r4/geogreen_proto -t upload

# Humedad KY-015 / DHT11
pio run -d arduino-r4/demos-mentoria-2026-09-14/02_dht11_humedad_semaforo -t upload

# Luz KY-018
pio run -d arduino-r4/demos-mentoria-2026-09-14/03_ky018_luz_semaforo -t upload
```

Bibliotecas necesarias:

- HC-SR04 completo: `Adafruit SSD1306` y `Adafruit GFX Library`.
- KY-015/DHT11: `DHT sensor library` y `Adafruit Unified Sensor`.
- KY-018: ninguna biblioteca externa.

## Comprobación antes de presentar

1. Cambiar sensores o cables siempre con el USB desconectado.
2. Confirmar el autotest verde → amarillo → rojo.
3. Abrir el Monitor Serie a `9600 baud`.
4. Probar los tres estados del sensor elegido.

En el KY-018, apagar la luz de la habitación puede no ser suficiente por la luz
del monitor: **linterna directa = verde**, transición = amarillo y sensor cubierto
con el dedo u otro objeto opaco = rojo.
