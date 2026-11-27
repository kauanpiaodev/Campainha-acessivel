
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

#define NOTA_C5 523
#define NOTA_E5 659
#define NOTA_G5 784
#define NOTA_C6 1047

const char* BOT_TOKEN = " ";
const char* CHAT_ID   = " ";

const int botao = 4;
const int ledWifi = 2;
const int ledEnvio = 14;
const int buzzer = 18;

volatile bool botao_apertado = false;
volatile unsigned long ultimo_tempo = 0;

void IRAM_ATTR handleBotao() {
  unsigned long agora = millis();

  if (agora - ultimo_tempo > 200) {
    botao_apertado = true;
    ultimo_tempo = agora;
  }
}

struct Nota {
  int freq;  // 0 = pausa
  int dur;   // duração em ms
};

const Nota melodia[] = {
  {NOTA_E5, 150},
  {NOTA_G5, 150},
  {NOTA_C6, 300},
  {0,       100}, 
  {NOTA_G5, 150},
  {NOTA_E5, 150},
  {NOTA_C5, 400}
};

void tocarMelodia() {
  for (const Nota& n : melodia) {
    if (n.freq > 0) tone(buzzer, n.freq);
    delay(n.dur);
    noTone(buzzer);
    delay(30);  // pequeno respiro entre as notas
  }
}

bool enviarTelegram(const String& texto) {
  WiFiClientSecure client;
  client.setInsecure();  // não valida o certificado (ok para testes)

  HTTPClient http;
  String url = String("https://api.telegram.org/bot") + BOT_TOKEN + "/sendMessage";

  if (!http.begin(client, url)) {
    Serial.println("Falha ao iniciar conexão");
    return false;
  }

  http.addHeader("Content-Type", "application/json");

  String payload = "{\"chat_id\":\"" + String(CHAT_ID) + "\","
                   "\"text\":\"" + texto + "\"}";

  int httpCode = http.POST(payload);

  if (httpCode > 0) {
    Serial.print("Código HTTP: ");
    Serial.println(httpCode);
    Serial.println(http.getString());
  } else {
    Serial.print("Erro HTTP: ");
    Serial.println(http.errorToString(httpCode));
  }

  http.end();
  return httpCode == 200;
}

void beep(int freq, int duracaoMs) {
  tone(buzzer, freq);
  delay(duracaoMs);
  noTone(buzzer);
}

void setup() {
  Serial.begin(115200);

  pinMode(botao, INPUT);
  pinMode(ledWifi, OUTPUT);
  pinMode(ledEnvio, OUTPUT);
  pinMode(buzzer, OUTPUT);

  WiFi.begin("Wokwi-GUEST", "");

  attachInterrupt(digitalPinToInterrupt(botao), handleBotao, RISING);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    if (digitalRead(ledWifi) == digitalRead(ledEnvio) || (digitalRead(ledWifi) == LOW && digitalRead(ledEnvio) == HIGH)) {
      digitalWrite(ledWifi, HIGH);
      digitalWrite(ledEnvio, LOW);
    } else if (digitalRead(ledWifi) == HIGH && digitalRead(ledEnvio) == LOW) {
      digitalWrite(ledWifi, LOW);
      digitalWrite(ledEnvio, HIGH);
    }
    delay(300);
  } else {
    digitalWrite(ledWifi, HIGH);
  }

  if (botao_apertado) {
    noInterrupts();
    botao_apertado = false;
    interrupts();

    tocarMelodia();

    if (WiFi.status() == WL_CONNECTED) {
      digitalWrite(ledEnvio, LOW);
      Serial.println("Pressionou o botão!");

      digitalWrite(ledEnvio, HIGH);

      if (enviarTelegram("🔔 Campainha acionada! Tem alguém na porta.")) {
        Serial.println("Mensagem enviada ao Telegram!");
      } else {
        Serial.println("Falha ao enviar ao Telegram.");
      }

      digitalWrite(ledEnvio, LOW);
    } else {
      Serial.println("Botão pressionado, porém sem internet conectada!");
    }
  }

  delay(100);
}
