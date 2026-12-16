#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

// CONFIG. ALARME
const int ALARME_HORA = 12;
const int ALARME_MIN = 3;

// PINOS 

const byte PINO_LED = 8;
const byte PINO_BUZZER = 9;
const byte PINO_BOTAO = 2; 

// Controle do estado do alarme
bool alarmeAtivo = false;
int ultimoSegundo = -1;

void setup() {
  Serial.begin(9600);

  if (!rtc.begin()) {
    Serial.println("Modulo RTC nao encontrado!");
    while (1);
  }

  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  pinMode(PINO_LED, OUTPUT);
  pinMode(PINO_BUZZER, OUTPUT);
  pinMode(PINO_BOTAO, INPUT_PULLUP);
}

void loop() {
  DateTime agora = rtc.now();

  if (agora.second() != ultimoSegundo) {
    ultimoSegundo = agora.second();

    Serial.print(agora.day());
    Serial.print('/');
    Serial.print(agora.month());
    Serial.print('/');
    Serial.print(agora.year());
    Serial.print(" - ");
    Serial.print(agora.hour());
    Serial.print(':');
    Serial.print(agora.minute());
    Serial.print(':');
    Serial.println(agora.second());
  }

  if (agora.hour() == ALARME_HORA && agora.minute() == ALARME_MIN && agora.second() == 0) {
    alarmeAtivo = true;
  }

  if (alarmeAtivo) {

    // Primeiro BIP
    digitalWrite(PINO_LED, HIGH);
    tone(PINO_BUZZER, 2000);
    delay(100);
    digitalWrite(PINO_LED, LOW);
    noTone(PINO_BUZZER);
    delay(100);

    // BIP Duplo
    digitalWrite(PINO_LED, HIGH);
    tone(PINO_BUZZER, 2000);
    delay(100);
    digitalWrite(PINO_LED, LOW);
    noTone(PINO_BUZZER); 
    delay(300);

  } else {
    delay(1000);
  }

  if (digitalRead(PINO_BOTAO) == LOW) {
    alarmeAtivo = false;
    digitalWrite(PINO_LED, LOW);
    digitalWrite(PINO_BUZZER, LOW);
  }
}
