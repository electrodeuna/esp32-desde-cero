# Proyecto 06 · Termómetro digital

Con un sensor DHT11 el ESP32 lee la temperatura y la humedad del ambiente.

**Nivel:** 2 · Sensores y actuadores · **Tiempo:** 25 min · **Pines:** D4, 3V3 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656310899984385](https://wokwi.com/projects/483656310899984385)

## Materiales

- ESP32 DevKit V1
- Módulo DHT11 de 3 pines
- Cables dupont
- Cable USB de datos

## Conexiones

![Esquema de conexión](esquema.png)

- DHT11 + → 3V3
- DHT11 OUT → D4
- DHT11 – → GND

## Librerías

Instálalas desde **Programa → Incluir librería → Administrar bibliotecas**:

- DHT sensor library (Adafruit)

## Código

Archivo: [`proyecto_06.ino`](proyecto_06.ino)

```cpp
// Proyecto 06: Termómetro digital
#include <DHT.h>

DHT dht(4, DHT11);   // DATA en D4

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    Serial.println("Error leyendo el DHT11");
  } else {
    Serial.print("Temperatura: ");
    Serial.print(t);
    Serial.print(" °C  Humedad: ");
    Serial.print(h);
    Serial.println(" %");
  }
  delay(2000);
}
```

## Cómo funciona

1. **Librería y sensor.** Incluimos la librería del DHT y creamos el sensor: datos en el pin 4, modelo DHT11.
2. **Arrancar.** Se abre el monitor serie y se inicia el sensor.
3. **Leer.** readTemperature() devuelve grados Celsius y readHumidity(), el porcentaje de humedad.
4. **Detectar errores.** isnan() avisa si el sensor no respondió ("no es un número"). En ese caso mostramos un mensaje.
5. **Mostrar.** Si la lectura es buena, imprimimos temperatura y humedad en una sola línea.
6. **Cada 2 segundos.** El DHT11 no puede leer más rápido que una vez por segundo.

## Errores comunes

- **"Error leyendo el DHT11"** Revisa el cable de DATA a D4 y que el módulo esté alimentado con 3V3 y GND.
- **Error: DHT.h no existe** Instala la librería "DHT sensor library" de Adafruit desde el Gestor de librerías.
- **Caracteres raros en el monitor** Pon el monitor serie en 115200 baudios.

## En el simulador

En Wokwi se usa un DHT22, que se conecta igual que el DHT11. Los cambios están comentados en [`wokwi/sketch.ino`](wokwi/sketch.ino).

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
