/*
Codigo leitura de temperatura e pressão, simulando uma estação meteorologica.
Sensor: BMP280 

- Bibliotecas:
Adafruit BMP280 Library: https://github.com/adafruit/Adafruit_BMP280_Library

Diferente do DHT22, o BMP280 utiliza o protocolo I2C. Ele é muito comum em projetos
de drones e balões meteorológicos por sua melhoria na precisão de pressão e altitude.

Feito por: Mateus Motta | Programa Educação
*/

#include <Wire.h>
#include <Adafruit_BMP280.h>

// === Inicializações ===
// No Arduino Uno: SDA -> A4 | SCL -> A5
Adafruit_BMP280 bmp; 

void setup() {
  Serial.begin(9600);

  // Iniciando o sensor BMP280
  // O endereço 0x76 é o padrão para a maioria dos módulos BMP280 
  if (!bmp.begin(0x76)) {
    Serial.println("Sensor BMP280 não encontrado.");
    while (1); 
  }
}

void loop() {
  delay(5000); // Delay de 5 segundos para facilitar a visualização

  float Temp = bmp.readTemperature();       // Leitura de Temperatura (ºC)
  float Pressao = bmp.readPressure() / 100; // Pressão em hPa (Hectopascal)
  float Altitude = bmp.readAltitude(1013.25); // Altitude baseada no nível do mar local

  // Exibição dos dados no Monitor Serial
  Serial.print("Temperatura: ");
  Serial.print(Temp);
  Serial.print(" ºC | ");

  Serial.print("Pressao: ");
  Serial.print(Pressao);
  Serial.print(" hPa | ");

  Serial.print("Alt. Aprox: ");
  Serial.print(Altitude);
  Serial.println(" m");
}