/*
Codigo leitura de temperatura e umidade e armazenamento local (SD Card), simulando uma estação meteorologica.
Sensor: DHT22

- Bibliotecas:
DHT sensor library: https://github.com/adafruit/DHT-sensor-library
Adafruit BMP280 Library: https://github.com/adafruit/Adafruit_BMP280_Library
SD.h

Primeiro teste para montar uma estação!

Feito por: Mateus Motta | Programa Educação
*/
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_BMP280.h>
#include <DHT.h>

// === DEFINIÇÕES DE PINOS ===
#define SD_CS_PIN 4      // Pino CS (Chip Select) do módulo SD
#define DHTPIN 2         // Pino de dados do DHT22
#define DHTTYPE DHT22    // Define o modelo do sensor DHT

// === OBJETOS DOS SENSORES ===
DHT dht(DHTPIN, DHTTYPE);
Adafruit_BMP280 bmp; // Usa I2C padrão (SDA, SCL)

// === CONTROLE DE TEMPO ===
unsigned long tempoAnterior = 0;
const long intervalo = 60000; // 1 minuto (60.000 milissegundos)

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando sistema...");

  // Inicializa o DHT22
  dht.begin();

  // Inicializa o BMP280
  // Nota: Alguns módulos BMP280 chineses usam o endereço 0x76, outros 0x77
  if (!bmp.begin(0x76)) { 
    Serial.println("Falha ao iniciar o sensor BMP280! Verifique as conexões.");
    while (1); // Trava a execução se falhar
  }

  // Inicializa o Cartão SD
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("Falha ao iniciar o Cartão SD!");
    while (1);
  }
  Serial.println("Cartão SD iniciado com sucesso.");

  // Cria o cabeçalho no arquivo CSV (se for a primeira vez)
  File dataFile = SD.open("clima.csv", FILE_WRITE);
  if (dataFile) {
    dataFile.println("Tempo_Ativo(ms),Temp_BMP(C),Pressao(hPa),Umid_DHT(%)");
    dataFile.close();
  }
}

void loop() {
  unsigned long tempoAtual = millis();

  // Verifica se passou 1 minuto (60000 ms)
  if (tempoAtual - tempoAnterior >= intervalo) {
    tempoAnterior = tempoAtual;

    // === 1. LER DADOS DOS SENSORES ===
    float temp_bmp = bmp.readTemperature();
    float pressao = bmp.readPressure() / 100.0; // Converte Pa para hPa
    float umidade = dht.readHumidity();

    // Tratamento de erro básico para o DHT (que às vezes falha na leitura)
    if (isnan(umidade)) {
      Serial.println("Falha na leitura do DHT22!");
      umidade = 0.0; // Zera para não quebrar o log
    }

    // === 2. EXIBIR NO MONITOR SERIAL ===
    Serial.print("Temp BMP: "); Serial.print(temp_bmp); Serial.print(" °C | ");
    Serial.print("Pressão: "); Serial.print(pressao); Serial.print(" hPa | ");
    Serial.print("Umid DHT: "); Serial.print(umidade); Serial.println(" %");

    // === 3. SALVAR NO CARTÃO SD ===
    File dataFile = SD.open("clima.csv", FILE_WRITE);
    
    if (dataFile) {
      dataFile.print(tempoAtual);
      dataFile.print(",");
      dataFile.print(temp_bmp);
      dataFile.print(",");
      dataFile.print(pressao);
      dataFile.print(",");
      dataFile.println(umidade); // println na última variável para pular linha
      
      dataFile.close();
      Serial.println("-> Dados salvos no SD com sucesso.");
    } else {
      Serial.println("-> ERRO: Não foi possível abrir o arquivo clima.csv!");
    }
  }
}