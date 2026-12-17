# Proyecto 14 · Alarma IoT con Telegram

Cuando el sensor PIR detecta movimiento, el ESP32 te envía un mensaje por Telegram, estés donde estés.

**Nivel:** 3 · ESP32 conectado · **Tiempo:** 45 min · **Pines:** D27, VIN y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656779074599937](https://wokwi.com/projects/483656779074599937)

## Materiales

- ESP32 DevKit V1
- Sensor PIR HC-SR501
- Cables dupont
- Red WiFi y app Telegram

## Conexiones

![Esquema de conexión](esquema.png)

- PIR + → VIN (5 V)
- PIR OUT → D27
- PIR – → GND

## Librerías

Instálalas desde **Programa → Incluir librería → Administrar bibliotecas**:

- UniversalTelegramBot
- ArduinoJson

## Antes de subir

Reemplaza `TU_WIFI`, `TU_CLAVE`, `TOKEN_DE_BOTFATHER` y `TU_CHAT_ID`.

## Código

Archivo: [`proyecto_14.ino`](proyecto_14.ino)

```cpp
// Proyecto 14: Alarma IoT con Telegram
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

const char* RED = "TU_WIFI";
const char* CLAVE = "TU_CLAVE";
#define TOKEN "TOKEN_DE_BOTFATHER"
#define CHAT_ID "TU_CHAT_ID"
const int PIR = 27;   // D27

WiFiClientSecure cliente;
UniversalTelegramBot bot(TOKEN, cliente);

void setup() {
  pinMode(PIR, INPUT);
  Serial.begin(115200);
  WiFi.begin(RED, CLAVE);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  cliente.setCACert(TELEGRAM_CERTIFICATE_ROOT);
  bot.sendMessage(CHAT_ID, "Alarma activada", "");
}

void loop() {
  if (digitalRead(PIR) == HIGH) {
    bot.sendMessage(CHAT_ID, "¡Movimiento detectado!", "");
    delay(10000);   // evita mensajes repetidos
  }
}
```

## Cómo funciona

1. **Librerías.** WiFi, una conexión segura (HTTPS) y la librería que habla con Telegram.
2. **Tus datos.** Red y clave WiFi, el token que te dio BotFather y tu chat ID. El PIR va en D27.
3. **Cliente y bot.** Creamos la conexión segura y el bot con tu token.
4. **Conectar.** El PIR queda como entrada y el ESP32 se conecta al WiFi.
5. **Primer mensaje.** Cargamos el certificado de Telegram y el bot avisa "Alarma activada".
6. **Detectar y avisar.** Si el PIR detecta movimiento, te llega un mensaje. Espera 10 s para no mandar muchos seguidos.

## Errores comunes

- **No llega ningún mensaje** Revisa el token y el chat ID, y escríbele primero un mensaje a tu bot.
- **Error de compilación** Instala "UniversalTelegramBot" y "ArduinoJson" desde el Gestor de librerías.
- **Llegan mensajes sin parar** Espera que el PIR se calibre y baja su sensibilidad con la perilla.

## En el simulador

El envío a Telegram necesita tu token, así que en el simulador sirve para ver el armado y el código. Los cambios están comentados en [`wokwi/sketch.ino`](wokwi/sketch.ino).

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
