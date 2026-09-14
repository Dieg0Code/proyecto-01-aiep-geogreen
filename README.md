# GeoGreen Escolar

Programa de Vinculación con el Medio de **AIEP Osorno** junto al **Instituto
Comercial Liceo Bicentenario de Osorno**. Utiliza un sistema de monitoreo
ambiental como caso para que estudiantes de tercero medio transformen un
problema en una propuesta tecnológica, construyan evidencia y la presenten en
una competencia final.

```text
PROBLEMA → MATERIAL → DISPOSITIVO → SOFTWARE → EVIDENCIA → PRESENTACIÓN
```

GeoGreen es el referente del recorrido, no una solución que los equipos deban
copiar. Su arquitectura resume la idea técnica del programa:

```text
SENSAR → ENVIAR → VISUALIZAR → ALERTAR
```

## Estado actual · 14 de septiembre de 2026

- Los **cuatro talleres** ya fueron ejecutados.
- El Taller 3 se reprogramó por un choque de horarios y terminó siendo una
  experiencia práctica de protoboard, seguridad, Arduino IDE y encendido de LED.
- El Taller 4 se realizó el **2 de septiembre** y conectó dispositivo, software,
  desarrollo agéntico e inteligencia artificial.
- La **Mentoría 1** ya fue ejecutada. Su principal hallazgo fue la dificultad de
  varios equipos para pasar de la idea a una propuesta tecnológica construible.
- La **Mentoría 2** dispone de README, planificación, ficha grupal, infografía,
  presentación y demostraciones físicas/simuladas con tres sensores.
- El trabajo actual consiste en acompañar la construcción, recopilar evidencia y
  preparar las mentorías restantes y la competencia final.

La programación inicial cambió durante la ejecución por actividades del liceo.
Para reconstruir fechas debe distinguirse entre la
[`programación ajustada`](cronograma/propuestas/2026-08-10-liceo/README.md) y los
hitos efectivamente registrados en los materiales posteriores.

## Dónde está cada cosa

| Si necesitas… | Ir a… |
|---|---|
| Alcance formal de la postulación | [`1_Proyecto (1).docx`](1_Proyecto%20(1).docx) y [`RESUMEN-PROYECTO.md`](RESUMEN-PROYECTO.md) |
| Plan general del programa | [`PLAN-GEOGREEN-ESCOLAR.md`](PLAN-GEOGREEN-ESCOLAR.md) |
| Programación y documentos de coordinación | [`cronograma/`](cronograma/) |
| Talleres 1–4: README, PPT, fichas e infografías | [`talleres/`](talleres/) |
| Mentorías y materiales para cada sesión | [`mentorias/`](mentorias/) |
| Entregables producidos por los equipos | [`entregables/`](entregables/) |
| Evidencias de ejecución | [`evidencias/`](evidencias/) |
| Ruta breve desde la idea hasta el concurso | [`docs/ruta-estudiantes/`](docs/ruta-estudiantes/) |
| Ideas semilla para equipos bloqueados | [`banco-ideas/`](banco-ideas/) |
| Lineamientos de la competencia final | [`concurso/`](concurso/) |
| Inventario y manuales de sensores | [`docs/inventario/`](docs/inventario/) y [`docs/kit-sensores/`](docs/kit-sensores/) |
| Infografías, armado, presupuestos y difusión | [`docs/`](docs/) |
| Presentaciones y antecedentes de reuniones | [`reuniones/`](reuniones/) |

El índice ampliado de documentos se conserva en [`MATERIALES.md`](MATERIALES.md).

## Recorrido educativo

| Etapa | Resultado esperado por equipo |
|---|---|
| Taller 1 | Problema ambiental identificado |
| Taller 2 | Material o residuo comprendido |
| Taller 3 | Propuesta de dispositivo y primera experiencia con Arduino |
| Taller 4 | Software que amplía el alcance del dispositivo |
| Mentorías | MVP definido, construido, probado y documentado |
| Competencia | Evidencia, demostración y presentación ante jurado |

Las fichas y productos son **grupales**. Las mentorías revisan, orientan y
destraban; no reemplazan el trabajo que corresponde a cada equipo.

## Dispositivo y software

| Carpeta | Qué contiene |
|---|---|
| [`arduino/`](arduino/) | Firmware base, circuito Wokwi y pruebas automatizadas del HC-SR04 |
| [`arduino/wokwi-demos-mentoria-2026-09-14/`](arduino/wokwi-demos-mentoria-2026-09-14/) | Simulaciones didácticas de distancia, humedad y luz |
| [`arduino-r4/`](arduino-r4/) | Firmware para la UNO R4 WiFi y prototipo físico completo |
| [`arduino-r4/demos-mentoria-2026-09-14/`](arduino-r4/demos-mentoria-2026-09-14/) | Sketches físicos para HC-SR04, KY-015/DHT11 y KY-018 |
| [`app/`](app/) | PWA con mapa de Osorno, estados, alertas, historial y planificación de retiro |
| [`web/`](web/) | Contenedor 3D interactivo y plano explosionado del módulo |
| [`geogreen-v0/`](geogreen-v0/) | Validación experimental ESP32 + sensor A02YYUW |
| [`geogreen-v1/`](geogreen-v1/) | Diseño candidato de PCB con ESP32-C6 |

El prototipo físico educativo usa una **Arduino UNO R4 WiFi**, un `HC-SR04`,
tres LEDs, buzzer y OLED. Convierte distancia en porcentaje de llenado y aplica
el semáforo común: `< 40 %` verde, `40–79 %` amarillo y `≥ 80 %` rojo.

## Demos de sensores

Las versiones Wokwi y físicas comparten el propósito y los pines principales,
pero conservan sketches separados:

| Variable | Wokwi | Montaje físico UNO R4 |
|---|---|---|
| Llenado | HC-SR04 + semáforo + buzzer | HC-SR04 + OLED + semáforo + buzzer + matriz |
| Humedad | DHT22 en `D7`, umbrales controlados | KY-015/DHT11 en `D7`, calibración ambiental |
| Luz | Fotoresistor en `A0`, umbrales fijos | KY-018 en `A0`, calibración cubierto/iluminado |

Pines comunes del semáforo: rojo `D2`, amarillo `D3` y verde `D4`.

## Inicio rápido

```bash
# Simular y probar el firmware base
bash arduino/sim.sh
bash arduino/test.sh

# Compilar y cargar el prototipo físico completo
pio run -d arduino-r4/geogreen_proto
pio run -d arduino-r4/geogreen_proto -t upload

# Ejecutar el dashboard
cd app
npm install
npm run dev

# Servir las visualizaciones 3D
python -m http.server 8099 --directory web
```

## Seguridad esencial

- Armar o modificar circuitos con el USB desconectado.
- Revisar voltaje, polaridad, GND común, resistencias y pinout antes de energizar.
- El `Echo` de 5 V del HC-SR04 puede conectarse directo a la UNO R4, que trabaja
  a 5 V. En una placa de 3,3 V, como un ESP32 DevKit, requiere adaptación de nivel.
- Ante una conexión dudosa, no energizar hasta revisarla presencialmente.

---

Proyecto académico de Vinculación con el Medio · AIEP Osorno · Programación y
Análisis de Sistemas · Electricidad y Electrónica · Trabajo Social.
