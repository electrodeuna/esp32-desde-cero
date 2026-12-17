# Proyecto 11 · LED desde el celular

El ESP32 crea una página web en tu red WiFi con botones para encender y apagar un LED desde el navegador del celular.

**Nivel:** 3 · ESP32 conectado · **Tiempo:** 35 min · **Pines:** D2 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656668384789505](https://wokwi.com/projects/483656668384789505)

## Materiales

- ESP32 DevKit V1
- LED y resistencia 220 Ω
- Protoboard y cables
- Red WiFi de 2,4 GHz
- Celular en la misma red

## Conexiones

![Esquema de conexión](esquema.png)

- D2 → Resistencia 220 Ω
- Resistencia → LED pata larga (+)
- LED pata corta (–) → GND

## Antes de subir

Reemplaza `TU_WIFI` y `TU_CLAVE` por los de tu red (2,4 GHz).

## Código

Archivo: [`proyecto_11.ino`](proyecto_11.ino)

```cpp
// Proyecto 11: LED desde el celular
#include <WiFi.h>
#include <WebServer.h>

const char* RED = "TU_WIFI";
const char* CLAVE = "TU_CLAVE";
const int LED = 2;
WebServer server(80);

void pagina() {
  String html = "<meta name='viewport' content='width=device-width'>";
  html += "<h1>Mi ESP32</h1>";
  html += "<a href='/on'><button>ENCENDER</button></a> ";
  html += "<a href='/off'><button>APAGAR</button></a>";
  server.send(200, "text/html", html);
}
void encender() { digitalWrite(LED, HIGH); pagina(); }
void apagar() { digitalWrite(LED, LOW); pagina(); }

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(115200);
  WiFi.begin(RED, CLAVE);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println(WiFi.localIP());   // abre esta IP
  server.on("/", pagina);
  server.on("/on", encender);
  server.on("/off", apagar);
  server.begin();
}

void loop() {
  server.handleClient();
}
```

## Cómo funciona

1. **Librerías.** WiFi conecta el ESP32 a tu red y WebServer le permite mostrar una página web.
2. **Datos de la red.** Escribe el nombre y la clave de tu WiFi. El servidor atiende en el puerto 80, el de las páginas web.
3. **La página.** Armamos el HTML con un título y dos botones. Cada botón lleva a una dirección: /on o /off.
4. **Encender y apagar.** Cada función cambia el LED y vuelve a mostrar la página.
5. **Conectarse al WiFi.** Espera hasta conectarse y muestra la IP en el monitor serie: esa dirección la abres en el celular.
6. **Asignar direcciones.** Le decimos al servidor qué función ejecutar en cada dirección y lo iniciamos.
7. **Atender pedidos.** handleClient() revisa todo el tiempo si alguien abrió la página o tocó un botón.

## Errores comunes

- **No se conecta al WiFi** El ESP32 solo usa redes de 2,4 GHz. Revisa nombre y clave, con mayúsculas.
- **La página no abre** El celular tiene que estar en la misma red WiFi que el ESP32.
- **No aparece la IP** Abre el monitor serie a 115200 y presiona EN para reiniciar la placa.

## En el simulador

En Wokwi el WiFi es la red `Wokwi-GUEST`. Los cambios están comentados en [`wokwi/sketch.ino`](wokwi/sketch.ino).

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
