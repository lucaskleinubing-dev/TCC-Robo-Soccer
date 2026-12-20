
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define JOYSTICK_X A0
#define JOYSTICK_Y A1

#define BOTAO_D 5
#define BOTAO_B 3
#define BOTAO_A 2

struct Dados {
  int x;
  int y;
  bool botaoD;
  bool botaoB;
  bool botaoA;
};

Dados dados;

RF24 radio(9, 10);
const byte endereco[6] = "00001";

void setup() {
  Serial.begin(9600);

  pinMode(BOTAO_D, INPUT_PULLUP);
  pinMode(BOTAO_B, INPUT_PULLUP);
  pinMode(BOTAO_A, INPUT_PULLUP);

  if (!radio.begin()) {
    Serial.println("Erro ao iniciar o radio!");
    while (true);
  }

  radio.openWritingPipe(endereco);
  radio.setPALevel(RF24_PA_MAX);
  radio.setDataRate(RF24_250KBPS);
  radio.stopListening();
}

void loop() {

  dados.x = analogRead(JOYSTICK_X);
  dados.y = analogRead(JOYSTICK_Y);

  dados.botaoD = !digitalRead(BOTAO_D);
  dados.botaoB = !digitalRead(BOTAO_B);
  dados.botaoA = !digitalRead(BOTAO_A);

  bool enviado = radio.write(&dados, sizeof(dados));

  Serial.print("X: ");
  Serial.print(dados.x);

  Serial.print(" | Y: ");
  Serial.print(dados.y);

  Serial.print(" | D: ");
  Serial.print(dados.botaoD);

  Serial.print(" | B: ");
  Serial.print(dados.botaoB);

  Serial.print(" | A: ");
  Serial.print(dados.botaoA);

  Serial.print(" | Envio: ");
  Serial.println(enviado ? "OK" : "FALHOU");
}
