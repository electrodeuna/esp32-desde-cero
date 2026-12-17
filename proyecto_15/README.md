# Proyecto 15 · Riego automático

Un sensor mide la humedad de la tierra y, cuando está seca, el ESP32 activa un relé que enciende una mini bomba de agua.

**Nivel:** 3 · ESP32 conectado · **Tiempo:** 60 min · **Pines:** D32, D25, 3V3, VIN y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656817390618625](https://wokwi.com/projects/483656817390618625)

## Materiales

- ESP32 DevKit V1
- Sensor de humedad de suelo capacitivo
- Módulo relé de 5 V
- Mini bomba de 5 V y manguera
- Fuente externa de 5 V
- Cables dupont

## Conexiones

![Esquema de conexión](esquema.png)

- Sensor VCC → 3V3
- Sensor GND → GND
- Sensor AOUT → D32
- Relé IN → D25
- Relé VCC → VIN (5 V)
- Relé GND → GND
- Fuente +  → COM del relé
- NO del relé → Bomba +
- Bomba – → Fuente –

## Antes de subir

Ajusta `SECO` mirando los valores en el monitor serie. La bomba usa su propia fuente de 5 V, nunca 220 V.

## Código

Archivo: [`proyecto_15.ino`](proyecto_15.ino)

```cpp
// Proyecto 15: Riego automático
const int SENSOR = 32;   // D32
const int RELE = 25;     // D25
const int SECO = 2500;   // ajusta con tu tierra

void setup() {
  pinMode(RELE, OUTPUT);
  digitalWrite(RELE, HIGH);   // relé apagado
  Serial.begin(115200);
}

void loop() {
  int humedad = analogRead(SENSOR);   // seco = más alto
  Serial.println(humedad);
  if (humedad > SECO) {
    digitalWrite(RELE, LOW);    // bomba encendida
    delay(3000);                // riega 3 s
    digitalWrite(RELE, HIGH);   // bomba apagada
    delay(60000);               // espera 1 min
  }
  delay(1000);
}
```

## Cómo funciona

1. **Pines y umbral.** El sensor va en D32 y el relé en D25. SECO es el valor desde el cual la tierra se considera seca.
2. **Relé apagado al inicio.** Este módulo de relé se activa con LOW. Por eso arrancamos con HIGH: la bomba apagada.
3. **Medir la humedad.** El sensor capacitivo da un número más alto cuanto más seca está la tierra.
4. **Regar.** Si está seca, enciende la bomba 3 segundos y espera 1 minuto para que el agua se absorba.
5. **Volver a medir.** Mide una vez por segundo.

## Errores comunes

- **Riega todo el tiempo** Mira los valores en el monitor serie y ajusta SECO entre el de tierra seca y el de tierra húmeda.
- **El relé funciona al revés** Algunos módulos se activan con HIGH: invierte HIGH y LOW en el código.
- **La bomba no arranca** La bomba usa su propia fuente de 5 V. Revisa COM y NO del relé.

## En el simulador

En Wokwi el sensor de humedad es un potenciómetro deslizante y la bomba es un LED azul. Los cambios están comentados en [`wokwi/sketch.ino`](wokwi/sketch.ino).

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
