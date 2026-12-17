# Proyecto 10 · Mini estación de clima OLED

Une el sensor DHT11 con una pantalla OLED y crea un dispositivo que muestra el clima sin computadora.

**Nivel:** 2 · Sensores y actuadores · **Tiempo:** 40 min · **Pines:** D21, D22, D4, 3V3 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656637592297473](https://wokwi.com/projects/483656637592297473)

## Materiales

- ESP32 DevKit V1
- Pantalla OLED 0,96" I2C (SSD1306)
- Módulo DHT11
- Protoboard
- Cables dupont

## Conexiones

![Esquema de conexión](esquema.png)

- OLED SCL → D22
- OLED SDA → D21
- OLED VCC → 3V3
- OLED GND → GND
- DHT11 OUT → D4
- DHT11 + → 3V3
- DHT11 – → GND

## Librerías

Instálalas desde **Programa → Incluir librería → Administrar bibliotecas**:

- DHT sensor library (Adafruit)
- Adafruit SSD1306
- Adafruit GFX Library

## Código

Archivo: [`proyecto_10.ino`](proyecto_10.ino)

```cpp
// Proyecto 10: Mini estación de clima OLED
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

Adafruit_SSD1306 pantalla(128, 64, &Wire, -1);
DHT dht(4, DHT11);   // DATA en D4

void setup() {
  dht.begin();
  pantalla.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  pantalla.setTextColor(SSD1306_WHITE);
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  pantalla.clearDisplay();
  pantalla.setTextSize(1);
  pantalla.setCursor(0, 0);
  pantalla.print("Mi estacion de clima");
  pantalla.setTextSize(2);
  pantalla.setCursor(0, 20);
  pantalla.print(t, 1);
  pantalla.print(" C");
  pantalla.setCursor(0, 44);
  pantalla.print(h, 0);
  pantalla.print(" %");
  pantalla.display();
  delay(2000);
}
```

## Cómo funciona

1. **Librerías.** Wire maneja el bus I2C, Adafruit_GFX y SSD1306 dibujan en la pantalla, y DHT lee el sensor.
2. **Pantalla y sensor.** Una pantalla de 128 × 64 píxeles y el DHT11 en el pin 4.
3. **Iniciar.** Arrancamos el sensor y la pantalla en la dirección 0x3C, con texto blanco.
4. **Leer y borrar.** Leemos temperatura y humedad y borramos lo que había en pantalla.
5. **Título.** Texto chico (tamaño 1) en la esquina de arriba a la izquierda.
6. **Los valores.** Texto grande (tamaño 2): temperatura con un decimal y humedad sin decimales, cada una en su renglón.
7. **Mostrar.** display() manda todo a la pantalla. Se actualiza cada 2 segundos.

## Errores comunes

- **La pantalla queda negra** Prueba la dirección 0x3D en lugar de 0x3C y revisa SDA en D21 y SCL en D22.
- **Muestra "nan"** El DHT11 no responde: revisa el cable de DATA a D4.
- **Error con Adafruit_SSD1306.h** Instala "Adafruit SSD1306" y "Adafruit GFX Library".

## En el simulador

En Wokwi se usa un DHT22, que se conecta igual que el DHT11. Los cambios están comentados en [`wokwi/sketch.ino`](wokwi/sketch.ino).

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
