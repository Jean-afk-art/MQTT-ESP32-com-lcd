#include <WiFi.h>
#include <PubSubClient.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

const char *SSID = "SENAI EDUCACIONAL";
const char *SENHA = "info@134";

const char *BROKER = "54.211.154.89"; // IP publico da maquina
const int PORTA = 1883;
const char *TOPICO_SUB = "Senai134/topico";

const int PINO_RGB = 48;

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

void sequenciaRgb()
{
  int atraso = 180;

  rgbLedWrite(PINO_RGB, 255, 0, 0);     // Vermelho
  delay(atraso);

  rgbLedWrite(PINO_RGB, 255, 120, 0);   // Laranja
  delay(atraso);

  rgbLedWrite(PINO_RGB, 255, 255, 0);   // Amarelo
  delay(atraso);

  rgbLedWrite(PINO_RGB, 0, 255, 0);     // Verde
  delay(atraso);

  rgbLedWrite(PINO_RGB, 0, 255, 255);   // Ciano
  delay(atraso);

  rgbLedWrite(PINO_RGB, 0, 0, 255);     // Azul
  delay(atraso);

  rgbLedWrite(PINO_RGB, 180, 0, 255);   // Roxo
  delay(atraso);

  rgbLedWrite(PINO_RGB, 255, 0, 140);   // Rosa / Magenta
  delay(atraso);

  rgbLedWrite(PINO_RGB, 0, 255, 180);   // Cor final após a sequência
  delay(atraso);

  rgbLedWrite(PINO_RGB, 0, 0, 0); // Apaga
}

void setup_wifi()
{
  WiFi.begin(SSID, SENHA);

  // ANIMAÇÃO BOLADA CASEIRA
  while (WiFi.status() != WL_CONNECTED) {
    lcd.setCursor(0, 1);
    lcd.print("     Conectando     ");
    delay(500);

    lcd.setCursor(0, 1);
    lcd.print("    #Conectando#    ");
    delay(500);

    lcd.setCursor(0, 1);
    lcd.print("   ##Conectando##   ");
    delay(500);

    lcd.setCursor(0, 1);
    lcd.print("  ###Conectando###  ");
    delay(500);

    lcd.setCursor(0, 1);
    lcd.print(" ####Conectando#### ");
    delay(500);

    lcd.setCursor(0, 1);
    lcd.print("#####Conectando#####");
    delay(500);

    Serial.print("#");
  }

  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("==WIFI CONECTADO!===");
  delay(1500);
}

void reconectar()
{
  while (!mqtt.connected())
  {
    Serial.print("Tentando conexão MQTT...");
    lcd.setCursor(0, 1);
    lcd.print("Conectando Broker...");

    String clientId = "ESP32-Receptor-" + String((uint32_t)ESP.getEfuseMac(), HEX);

    if (mqtt.connect(clientId.c_str()))
    {
      Serial.println("Conectado ao Broker MQTT!");

      lcd.setCursor(0, 1);
      lcd.print("Broker Conectado!   ");
      delay(1000);

      lcd.clear();
      lcd.setCursor(0, 1);
      lcd.print("Aguardando mensagens");

      mqtt.subscribe(TOPICO_SUB);
    }
    else
    {
      Serial.print("Falha, rc=");
      Serial.print(mqtt.state());
      Serial.println(" Tentando novamente...");

      lcd.setCursor(0, 1);
      lcd.print("Falha MQTT. Retentando");
      delay(5000);
    }
  }
}

void callback(char *topic, byte *payload, unsigned int length)
{
  if (strcmp(topic, TOPICO_SUB) != 0 || length == 0)
  {
    return;
  }

  Serial.println("-----------------------");
  Serial.println("Nova mensagem recebida!");

  String mensagem = "";
  for (unsigned int i = 0; i < length; i++)
  {
    mensagem += (char)payload[i];
  }
  mensagem.trim();

  if (mensagem.length() == 0)
  {
    return;
  }

  Serial.println("Mensagem: " + mensagem);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("NOVA MENSAGEM:");

  for (int linha = 1; linha <= 3; linha++)
  {
    int inicio = (linha - 1) * 20;
    if (inicio >= (int)mensagem.length()) break;

    String parte = mensagem.substring(inicio, inicio + 20);
    lcd.setCursor(0, linha);
    lcd.print(parte);
  }

  sequenciaRgb();
}

void setup()
{
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();

  rgbLedWrite(PINO_RGB, 0, 0, 0);

  delay(1000);

  setup_wifi();

  mqtt.setServer(BROKER, PORTA);
  mqtt.setCallback(callback);
}

void loop()
{
  if (!mqtt.connected())
  {
    reconectar();
  }
  mqtt.loop();
}