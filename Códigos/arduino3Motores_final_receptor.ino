
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define STEPX 2
#define DIRX 5

#define STEPY 3
#define DIRY 6

#define STEPZ 4
#define DIRZ 7

#define EN 8
#define PINO_A8 A8

#define TEMPO_MOVIMENTO 1200
#define TEMPO_ROTACAO 2000

struct Dados {
  int x;
  int y;
  bool botaoD;
  bool botaoB;
  bool botaoA;
};

Dados dados;

RF24 radio(48, 49);
const byte endereco[6] = "00001";

bool estadoA8 = LOW;
bool botaoAAnterior = LOW;

unsigned long ultimoRecebimento = 0;
const unsigned long tempoLimite = 500;

void setup() {
  Serial.begin(9600);

  pinMode(STEPX, OUTPUT);
  pinMode(DIRX, OUTPUT);

  pinMode(STEPY, OUTPUT);
  pinMode(DIRY, OUTPUT);

  pinMode(STEPZ, OUTPUT);
  pinMode(DIRZ, OUTPUT);

  pinMode(EN, OUTPUT);
  digitalWrite(EN, HIGH);

  pinMode(PINO_A8, OUTPUT);
  digitalWrite(PINO_A8, LOW);

  if (!radio.begin()) {
    Serial.println("Erro no modulo nRF24L01!");
    while (1);
  }

  radio.openReadingPipe(0, endereco);
  radio.setPALevel(RF24_PA_MAX);
  radio.setDataRate(RF24_250KBPS);
  radio.startListening();

  Serial.println("Sistema iniciado!");
}

void loop() {
  if (radio.available()) {
    radio.read(&dados, sizeof(dados));
    ultimoRecebimento = millis();

    if (dados.botaoA && !botaoAAnterior) {
      estadoA8 = !estadoA8;
      digitalWrite(PINO_A8, estadoA8);

      Serial.print("A8: ");
      Serial.println(estadoA8 ? "HIGH" : "LOW");
    }

    botaoAAnterior = dados.botaoA;
  }

  if (millis() - ultimoRecebimento > tempoLimite) {
    digitalWrite(EN, HIGH);
    return;
  }

  // Botao D
  if (dados.botaoD) {
    digitalWrite(DIRX, HIGH);
    digitalWrite(DIRY, LOW);
    digitalWrite(DIRZ, LOW);

    moverMotores(TEMPO_ROTACAO);
  }

  // Botao B
  else if (dados.botaoB) {
    digitalWrite(DIRX, LOW);
    digitalWrite(DIRY, HIGH);
    digitalWrite(DIRZ, HIGH);

    moverMotores(TEMPO_ROTACAO);
  }

  // Frente
  else if (dados.y > 520) {
    digitalWrite(DIRX, HIGH);
    digitalWrite(DIRY, HIGH);

    moverXY(TEMPO_MOVIMENTO);
  }

  // Tras
  else if (dados.y < 480) {
    digitalWrite(DIRX, LOW);
    digitalWrite(DIRY, LOW);

    moverXY(TEMPO_MOVIMENTO);
  }

  else {
    digitalWrite(EN, HIGH);
  }
}

void moverMotores(int intervalo) {
  digitalWrite(EN, LOW);

  digitalWrite(STEPX, HIGH);
  digitalWrite(STEPY, HIGH);
  digitalWrite(STEPZ, HIGH);

  delayMicroseconds(intervalo);

  digitalWrite(STEPX, LOW);
  digitalWrite(STEPY, LOW);
  digitalWrite(STEPZ, LOW);

  delayMicroseconds(intervalo);
}

void moverXY(int intervalo) {
  digitalWrite(EN, LOW);

  digitalWrite(STEPX, HIGH);
  digitalWrite(STEPY, HIGH);

  delayMicroseconds(intervalo);

  digitalWrite(STEPX, LOW);
  digitalWrite(STEPY, LOW);

  delayMicroseconds(intervalo);
}
