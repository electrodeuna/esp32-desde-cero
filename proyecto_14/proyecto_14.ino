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
