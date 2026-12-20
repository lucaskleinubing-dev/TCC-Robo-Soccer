#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

struct Dados {
  int x;
  int y;
};

Dados dados;

RF24 radio(48, 49);

const byte endereco[6] = "00001";

void setup() {

  Serial.begin(115200);

  pinMode(13, OUTPUT);

  radio.begin();
  radio.openReadingPipe(0, endereco);
  radio.setPALevel(RF24_PA_MAX);
  radio.startListening();

  Serial.println("Receptor iniciado...");
}

void loop() {

  if (radio.available()) {

    radio.read(&dados, sizeof(dados));

    Serial.print("Recebido -> X: ");
    Serial.print(dados.x);
    Serial.print(" | Y: ");
    Serial.println(dados.y);

    if (dados.x < 495 || dados.x > 535 || dados.y < 480 || dados.y > 520) {
      digitalWrite(13, HIGH);
    } else {
      digitalWrite(13, LOW);
    }

  } else {
    Serial.println("Aguardando dados...");
  }

  delay(200);
}