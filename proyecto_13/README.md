# Proyecto 13 · Clima en una página web

El ESP32 lee el DHT11 y publica la temperatura y la humedad en una página web que se actualiza sola.

**Nivel:** 3 · ESP32 conectado · **Tiempo:** 40 min · **Pines:** D4, 3V3 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656739287425025](https://wokwi.com/projects/483656739287425025)

## Materiales

- ESP32 DevKit V1
- Módulo DHT11
- Cables dupont
- Red WiFi de 2,4 GHz

## Conexiones

![Esquema de conexión](esquema.png)

- DHT11 + → 3V3
- DHT11 OUT → D4
- DHT11 – → GND

## Librerías

Instálalas desde **Programa → Incluir librería → Administrar bibliotecas**:

- DHT sensor library (Adafruit)

## Antes de subir

Reemplaza `TU_WIFI` y `TU_CLAVE` por los de tu red (2,4 GHz).

## Código

Archivo: [`proyecto_13.ino`](proyecto_13.ino)

```cpp
// Proyecto 13: Clima en una página web
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

const char* RED = "TU_WIFI";
const char* CLAVE = "TU_CLAVE";
DHT dht(4, DHT11);   // DATA en D4
WebServer server(80);

void pagina() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  String html = "<meta http-equiv='refresh' content='5'>";
  html += "<meta name='viewport' content='width=device-width'>";
  html += "<h1>Clima en casa</h1>";
  html += "<h2>Temperatura: " + String(t, 1) + " &deg;C</h2>";
  html += "<h2>Humedad: " + String(h, 0) + " %</h2>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(RED, CLAVE);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println(WiFi.localIP());   // abre esta IP
  server.on("/", pagina);
  server.begin();
}

void loop() {
  server.handleClient();
}
```

## Cómo funciona

1. **Librerías.** WiFi, el servidor web y el sensor DHT.
2. **Red, sensor y servidor.** Tu WiFi y tu clave, el DHT11 en el pin 4 y un servidor en el puerto 80.
3. **Leer el sensor.** Cada vez que alguien abre la página se leen temperatura y humedad.
4. **Recarga automática.** Esta etiqueta hace que el navegador recargue la página cada 5 segundos.
5. **Armar y enviar.** Agregamos el título y los dos valores al HTML y se lo mandamos al navegador.
6. **Conectar e iniciar.** Se conecta al WiFi, muestra la IP y empieza a atender la página.
7. **Atender.** handleClient() responde cada vez que alguien entra a la IP.

## Errores comunes

- **La página muestra "nan"** El DHT11 no responde: revisa DATA en D4 y la alimentación.
- **No conecta al WiFi** Solo redes de 2,4 GHz. Revisa nombre y clave.
- **No abre desde otro lugar** La página solo funciona dentro de tu red WiFi.

## En el simulador

En Wokwi se usa un DHT22 y la red `Wokwi-GUEST`. Los cambios están comentados en [`wokwi/sketch.ino`](wokwi/sketch.ino).

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
