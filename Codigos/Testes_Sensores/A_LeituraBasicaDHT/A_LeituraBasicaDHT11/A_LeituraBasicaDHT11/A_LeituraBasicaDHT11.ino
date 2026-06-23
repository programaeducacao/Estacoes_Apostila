/*
Codigo leitura de temperatura e umidade, simulando uma estação meteorologica.
Sensor: DHT22

- Bibliotecas:
DHT sensor library: https://github.com/adafruit/DHT-sensor-library

Você pode realizar as primeiras leituras do sensor para se familiarizar com os dados e sensores.

Feito por: Mateus Motta | Programa Educação
*/

#include "DHT.h"

// === Definições ===

#define DHTPIN 7    //Selecione um pino digital
#define DHTTYPE DHT11   //Selecionando o sensor, caso esteja com o dht11 use: DHT11 


// === Inicializações ===
DHT dht(DHTPIN, DHTTYPE);


void setup() {
  Serial.begin(9600);

  dht.begin();   // Iniciando o DHT22
}

void loop() {
  delay(5000);  //Delay para o sensor estabilizar 

  float Umid = dht.readHumidity();           //Leitura de Umidade
  float Temp = dht.readTemperature();        //Leitura de Temperatura


  Serial.print("Temperatura: ");
  Serial.print(Temp);
  Serial.print("ºC | ");
  Serial.print("Umidade");
  Serial.print(Umid);
  Serial.println("% ");

}
