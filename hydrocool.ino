// Bibliotecas: DHT sensor library (Adafruit) + Ultrasonic

#include <DHT.h>
#include <Ultrasonic.h>

const int MOTORES[2] = {3, 4};
const int PIN_NEVOA = 10;
const int PIN_TRIG = 7;
const int PIN_ECHO = 8;

DHT dht(13, DHT22);
Ultrasonic ultrasonic(PIN_TRIG, PIN_ECHO);

const int DIST_CM = 9;
const float TEMP_VENT = 21.0;
const float TEMP_NEVOA = 21.0;
const float UMID_NEVOA = 74.0;

bool nevoaLigada = false;

void clicar(int vezes) {
  for (int i = 0; i < vezes; i++) {
    digitalWrite(PIN_NEVOA, HIGH);
    delay(150);

    digitalWrite(PIN_NEVOA, LOW);
    delay(500);
  }
}

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 2; i++) {
    pinMode(MOTORES[i], OUTPUT);
    digitalWrite(MOTORES[i], LOW);
  }

  pinMode(PIN_NEVOA, OUTPUT);
  digitalWrite(PIN_NEVOA, LOW);

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  dht.begin();
}

void loop() {
  long d = ultrasonic.read();
  float t = dht.readTemperature();
  float u = dht.readHumidity();

  bool pessoa = (d > 0 && d < DIST_CM);

  bool ventilador = pessoa;
  bool nevoa = pessoa;

  if (nevoa && !nevoaLigada) {
    Serial.println("ENVIANDO COMANDO PARA LIGAR NEVOA");

    clicar(2);
    nevoaLigada = true;

    for (int i = 0; i < 2; i++) {
      digitalWrite(MOTORES[i], HIGH);
    }

    Serial.println("NEVOA LIGADA");
    delay(5000);
  }

  if (!nevoa && nevoaLigada) {
    Serial.println("ENVIANDO COMANDO PARA DESLIGAR NEVOA");

    clicar(2);
    nevoaLigada = false;

    for (int i = 0; i < 2; i++) {
      digitalWrite(MOTORES[i], LOW);
    }

    Serial.println("NEVOA DESLIGADA");
  }

  Serial.print("Distancia: ");
  Serial.print(d);

  Serial.print(" cm | Temperatura: ");
  Serial.print(t);

  Serial.print(" C | Umidade: ");
  Serial.print(u);

  Serial.print(" % | Ventilador: ");
  Serial.print(ventilador ? "LIGADO" : "DESLIGADO");

  Serial.print(" | Nevoa: ");
  Serial.println(nevoaLigada ? "LIGADA" : "DESLIGADA");

  delay(2000);
}

