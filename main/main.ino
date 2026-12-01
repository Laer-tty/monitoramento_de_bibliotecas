#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

// Credenciais Wi-Fi
const char* ssid = ""; //Coloque sua rede wifi
const char* password = ""; //Coloque a senha da sua rede wifi

// Broker MQTT
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

// Tópicos MQTT
const char* topic_led = "kai/led";
const char* topic_sensores = "kai/sensores";

#define LED1_VERMELHO 19 // Cabine 1: Ocupada
#define LED2_VERDE    18 // Cabine 1: Livre
#define LED3_VERMELHO 21 // Cabine 2: Ocupada
#define LED4_VERDE    5  // Cabine 2: Livre

#define DHT_PIN 15
#define PIR1_PIN 22     
#define PIR2_PIN 4       
#define RUIDO_A0_PIN 34 
#define RUIDO_D0_PIN 27  

#define DHTTYPE DHT11

const unsigned long TEMPO_OCUPADO = 5000;

WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(DHT_PIN, DHTTYPE);

unsigned long lastReconnectAttempt = 0;
unsigned long lastPublish = 0;

// Controle de retenção de presença
unsigned long ultimoMovimento1 = 0;
unsigned long ultimoMovimento2 = 0;
bool cabine1Ocupada = false;
bool cabine2Ocupada = false;

int ultimoEstadoLog1 = -1;
int ultimoEstadoLog2 = -1;

int picoRuidoAnalogico = 0;
bool picoRuidoDigital = false;

bool conectarMQTT() {
  String clientId = "ESP32_" + String(random(0xffff), HEX);
  Serial.print("Conectando MQTT... ");

  if (client.connect(clientId.c_str())) {
    Serial.println("OK");
    client.subscribe(topic_led);
    return true;
  } else {
    Serial.print("Falha: ");
    Serial.println(client.state());
    return false;
  }
}

void conectarWiFi() {
  Serial.println("Conectando ao WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  unsigned long startAttemptTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(300);
    Serial.print(".");
  }

  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi conectado!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Falha WiFi. O loop tentará novamente.");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED1_VERMELHO, OUTPUT);
  pinMode(LED2_VERDE, OUTPUT);
  pinMode(LED3_VERMELHO, OUTPUT);
  pinMode(LED4_VERDE, OUTPUT);

  pinMode(PIR1_PIN, INPUT);
  pinMode(PIR2_PIN, INPUT);
  pinMode(RUIDO_D0_PIN, INPUT);

  dht.begin();
  delay(2000);

  conectarWiFi();
  client.setServer(mqtt_server, mqtt_port);
  client.setBufferSize(256);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.disconnect();
    WiFi.begin(ssid, password);
    delay(1000);
    return;
  }

  if (!client.connected()) {
    unsigned long now = millis();
    if (now - lastReconnectAttempt > 5000) {
      lastReconnectAttempt = now;
      if (conectarMQTT()) {
        lastReconnectAttempt = 0;
      }
    }
  } else {
    client.loop();
  }

  unsigned long agora = millis();

  int leituraA0 = analogRead(RUIDO_A0_PIN);
  if (leituraA0 > picoRuidoAnalogico) {
    picoRuidoAnalogico = leituraA0;
  }

  if (digitalRead(RUIDO_D0_PIN) == HIGH) {
    picoRuidoDigital = true;
  }

  // --- CABINE 1 ---
  if (digitalRead(PIR1_PIN) == HIGH) {
    ultimoMovimento1 = agora;
    cabine1Ocupada = true;
  } else if (cabine1Ocupada && (agora - ultimoMovimento1 >= TEMPO_OCUPADO)) {
    cabine1Ocupada = false;
  }

  if (cabine1Ocupada) {
    digitalWrite(LED1_VERMELHO, HIGH);
    digitalWrite(LED2_VERDE, LOW);
  } else {
    digitalWrite(LED1_VERMELHO, LOW);
    digitalWrite(LED2_VERDE, HIGH);
  }

  if ((int)cabine1Ocupada != ultimoEstadoLog1) {
    ultimoEstadoLog1 = (int)cabine1Ocupada;
    Serial.println(cabine1Ocupada ? "Cabine 1: OCUPADA" : "Cabine 1: LIVRE");
  }

  // --- CABINE 2 ---
  if (digitalRead(PIR2_PIN) == HIGH) {
    ultimoMovimento2 = agora;
    cabine2Ocupada = true;
  } else if (cabine2Ocupada && (agora - ultimoMovimento2 >= TEMPO_OCUPADO)) {
    cabine2Ocupada = false;
  }

  if (cabine2Ocupada) {
    digitalWrite(LED3_VERMELHO, HIGH);
    digitalWrite(LED4_VERDE, LOW);
  } else {
    digitalWrite(LED3_VERMELHO, LOW);
    digitalWrite(LED4_VERDE, HIGH);
  }

  if ((int)cabine2Ocupada != ultimoEstadoLog2) {
    ultimoEstadoLog2 = (int)cabine2Ocupada;
    Serial.println(cabine2Ocupada ? "Cabine 2: OCUPADA" : "Cabine 2: LIVRE");
  }

  if (agora - lastPublish > 2000) {
    lastPublish = agora;

    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    int nivelRuidoPercentual = map(picoRuidoAnalogico, 0, 4095, 0, 100);

    StaticJsonDocument<192> doc;

    if (isnan(temp) || isnan(hum)) {
      Serial.println("Aviso: falha na leitura do DHT11");
    } else {
      doc["temperatura"] = round(temp * 10) / 10.0;
      doc["umidade"] = round(hum * 10) / 10.0;
    }

    doc["movimento1"] = cabine1Ocupada ? 1 : 0;
    doc["movimento2"] = cabine2Ocupada ? 1 : 0;
    doc["ruido"] = nivelRuidoPercentual;
    doc["ruido_bruto"] = picoRuidoAnalogico;
    doc["alerta_ruido"] = picoRuidoDigital ? 1 : 0;

    char buffer[192];
    serializeJson(doc, buffer);

    if (client.connected()) {
      client.publish(topic_sensores, buffer);
    }

    Serial.println(buffer);

    picoRuidoAnalogico = 0;
    picoRuidoDigital = false;
  }
}
