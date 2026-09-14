#!/usr/bin/env bash
# Compila y simula una demo desde terminal.
# Uso: bash simular.sh 01_hc_sr04_semaforo
set -e

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DEMO="${1:-01_hc_sr04_semaforo}"

case "$DEMO" in
  01_hc_sr04_semaforo|02_dht22_humedad_semaforo|03_fotoresistor_luz_semaforo) ;;
  *)
    echo "Demo no valida: $DEMO" >&2
    exit 1
    ;;
esac

PROJECT="$ROOT/$DEMO"
PIO="$HOME/.local/bin/pio.exe"
WOKWI="$HOME/.local/bin/wokwi-cli.exe"

if [ -z "$WOKWI_CLI_TOKEN" ] && [ -f "$HOME/.wokwi_token" ]; then
  export WOKWI_CLI_TOKEN="$(tr -d '[:space:]' < "$HOME/.wokwi_token")"
fi

if [ -z "$WOKWI_CLI_TOKEN" ]; then
  echo "Falta WOKWI_CLI_TOKEN o ~/.wokwi_token" >&2
  exit 1
fi

"$PIO" run -d "$PROJECT"
"$WOKWI" "$PROJECT" --timeout 5000 --serial-log-file "$PROJECT/serial.log"
cat "$PROJECT/serial.log"
