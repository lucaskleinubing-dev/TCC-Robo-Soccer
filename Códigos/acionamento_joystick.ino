#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10);

const byte endereco[6] = "00001";

#define X A0
#define Y A1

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

void setup() {
  Serial.begin(9600);

  pinMode(BOTAO_A, INPUT_PULLUP);
  pinMode(BOTAO_D, INPUT_PULLUP);
  pinMode(BOTAO_B, INPUT_PULLUP);

  radio.begin();
  radio.openWritingPipe(endereco);
  radio.setPALevel(RF24_PA_MAX);
  radio.stopListening();
}

void loop() {
  dados.x = analogRead(X);
  dados.y = analogRead(Y);


// LOW = pressionado
  dados.botaoD = (digitalRead(BOTAO_D) == LOW);
  dados.botaoB = (digitalRead(BOTAO_B) == LOW);
  dados.botaoA = (digitalRead(BOTAO_A) == LOW);

  radio.write(&dados, sizeof(dados));

  Serial.print("X: "); Serial.print(dados.x);
  Serial.print(" Y: "); Serial.print(dados.y);
  Serial.print(" BotaoD: "); Serial.println(dados.botaoD);
  Serial.print(" BotaoB: "); Serial.println(dados.botaoB);
  Serial.print(" BotaoA: "); Serial.println(dados.botaoA);

  delay(100);
}
