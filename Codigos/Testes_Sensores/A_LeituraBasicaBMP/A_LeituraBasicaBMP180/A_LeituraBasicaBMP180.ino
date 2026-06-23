/*
Codigo leitura de temperatura e pressão, simulando uma estação meteorologica.
Sensor: BMP180

- Bibliotecas:
Adafruit BMP085 Library: https://github.com/adafruit/Adafruit-BMP085-Library

O BMP180, além da temperatura, nos fornece a pressão atmosférica, permitindo 
estimar a altitude e prever mudanças no tempo.

Feito por: Mateus Motta | Programa Educação
*/

#include <Wire.h>
#include <Adafruit_BMP085.h>

// === Inicializações ===
// O BMP180 utiliza comunicação I2C. 
// No Arduino Uno: SDA -> A4 | SCL -> A5
Adafruit_BMP085 bmp;

void setup() {
  Serial.begin(9600);

  // Iniciando o sensor BMP180
  if (!bmp.begin()) {
    Serial.println("Sensor BMP180 não encontrado. Verifique as conexões!");
    while (1) {} // Trava o código caso o sensor não seja detectado
  }
}

void loop() {
  delay(5000); 

  float Temp = bmp.readTemperature();       // Leitura de Temperatura em ºC
  int Pressao = bmp.readPressure();         // Leitura de Pressão em Pa (Pascal)
  float Altitude = bmp.readAltitude();      // Altitude aproximada baseada na pressão

  // Exibição dos dados
  Serial.print("Temperatura: ");
  Serial.print(Temp);
  Serial.print(" ºC | ");

  Serial.print("Pressao: ");
  Serial.print(Pressao);
  Serial.print(" Pa | ");

  Serial.print("Alt. Aprox: ");
  Serial.print(Altitude);
  Serial.println(" m");
}