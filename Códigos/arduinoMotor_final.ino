#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define STEPY 3
#define DIRY 6
#define STEPX 2
#define DIRX 5

#define STEPZ 4
#define DIRZ 7
#define STEPA 62
#define DIRA 63

#define EN 8

struct Dados {
  int x;
  int y;
  bool botaoD;
  bool botaoB;
  bool botaoA; 
};

Dados dados;

int delayFaster = 850;
int delayPerTick = 1300;
int delayPerTickRotate = 2000;

RF24 radio(48, 49);

const byte endereco[6] = "00001";

void setup() {

  pinMode(STEPY, OUTPUT);
  pinMode(DIRY, OUTPUT);

  pinMode(STEPX, OUTPUT);
  pinMode(DIRX, OUTPUT);

  pinMode(STEPZ, OUTPUT);
  pinMode(DIRZ, OUTPUT);

  pinMode(STEPA, OUTPUT);
  pinMode(DIRA, OUTPUT);

  pinMode(EN, OUTPUT);
  digitalWrite(EN, HIGH);

  radio.begin();
  radio.openReadingPipe(0, endereco);
  radio.setPALevel(RF24_PA_MAX);
  radio.startListening();
}

void loop() {
  if (radio.available()) {

    radio.read(&dados, sizeof(dados));
  }

  if (dados.botaoD) {

  digitalWrite(EN, LOW);

  digitalWrite(DIRX, LOW);
  digitalWrite(DIRY, LOW);

  digitalWrite(DIRZ, LOW);
  digitalWrite(DIRA, LOW);

  digitalWrite(STEPX, HIGH);
  digitalWrite(STEPY, HIGH);
  digitalWrite(STEPZ, HIGH);
  digitalWrite(STEPA, HIGH);

  delayMicroseconds(delayPerTickRotate);

  digitalWrite(STEPX, LOW);
  digitalWrite(STEPY, LOW);
  digitalWrite(STEPZ, LOW);
  digitalWrite(STEPA, LOW);

  delayMicroseconds(delayPerTickRotate);
  
  return;
  }

  if (dados.botaoB) {

  digitalWrite(EN, LOW);

  digitalWrite(DIRX, HIGH);
  digitalWrite(DIRY, HIGH);

  digitalWrite(DIRZ, HIGH);
  digitalWrite(DIRA, HIGH);

  digitalWrite(STEPX, HIGH);
  digitalWrite(STEPY, HIGH);
  digitalWrite(STEPZ, HIGH);
  digitalWrite(STEPA, HIGH);

  delayMicroseconds(delayPerTickRotate);

  digitalWrite(STEPX, LOW);
  digitalWrite(STEPY, LOW);
  digitalWrite(STEPZ, LOW);
  digitalWrite(STEPA, LOW);

  delayMicroseconds(delayPerTickRotate);

  return;
  }

  if (dados.botaoA) {

  digitalWrite(EN, LOW);

  digitalWrite(DIRA, HIGH);
  digitalWrite(DIRZ, LOW);

  digitalWrite(STEPA, HIGH);
  digitalWrite(STEPZ, HIGH);

  delayMicroseconds(delayFaster);

  digitalWrite(STEPA, LOW);
  digitalWrite(STEPZ, LOW);

  delayMicroseconds(delayFaster);
  }

  if (dados.x < 495 || dados.x > 535 || dados.y < 480 || dados.y > 520) {
    digitalWrite(EN, LOW);   // habilita
  } else {
    digitalWrite(EN, HIGH);  // desabilita
  }

if (dados.x < 495 && dados.y > 480 && dados.y < 520) {

  digitalWrite(DIRX, HIGH);
  digitalWrite(DIRY, LOW);

  digitalWrite(STEPX, HIGH);
  digitalWrite(STEPY, HIGH);

  delayMicroseconds(delayPerTick);

  digitalWrite(STEPX, LOW);
  digitalWrite(STEPY, LOW);

  delayMicroseconds(delayPerTick);
}

if (dados.x > 535 && dados.y > 480 && dados.y < 520) {

  digitalWrite(DIRX, LOW);
  digitalWrite(DIRY, HIGH);

  digitalWrite(STEPX, HIGH);
  digitalWrite(STEPY, HIGH);

  delayMicroseconds(delayPerTick);

  digitalWrite(STEPX, LOW);
  digitalWrite(STEPY, LOW);

  delayMicroseconds(delayPerTick);
}

if (dados.x > 495 && dados.x < 535 && dados.y < 480) {

  digitalWrite(DIRA, LOW);
  digitalWrite(DIRZ, HIGH);

  digitalWrite(STEPA, HIGH);
  digitalWrite(STEPZ, HIGH);

  delayMicroseconds(delayPerTick);

  digitalWrite(STEPA, LOW);
  digitalWrite(STEPZ, LOW);

  delayMicroseconds(delayPerTick);
}

if (dados.x > 495 && dados.x < 535 && dados.y > 520) {

  digitalWrite(DIRA, HIGH);
  digitalWrite(DIRZ, LOW);

  digitalWrite(STEPA, HIGH);
  digitalWrite(STEPZ, HIGH);

  delayMicroseconds(delayPerTick);

  digitalWrite(STEPA, LOW);
  digitalWrite(STEPZ, LOW);

  delayMicroseconds(delayPerTick);
}

if (dados.x > 535 && dados.y > 520) {

  digitalWrite(DIRA, HIGH);
  digitalWrite(DIRX, LOW);

  digitalWrite(DIRZ, LOW);
  digitalWrite(DIRY, HIGH);

  digitalWrite(STEPA, HIGH);
  digitalWrite(STEPX, HIGH);
  digitalWrite(STEPZ, HIGH);
  digitalWrite(STEPY, HIGH);

  delayMicroseconds(delayPerTick);

  digitalWrite(STEPA, LOW);
  digitalWrite(STEPX, LOW);
  digitalWrite(STEPZ, LOW);
  digitalWrite(STEPY, LOW);

  delayMicroseconds(delayPerTick);
}

if (dados.x < 495 && dados.y < 480) {

  digitalWrite(DIRA, LOW);
  digitalWrite(DIRX, HIGH);

  digitalWrite(DIRZ, HIGH);
  digitalWrite(DIRY, LOW);

  digitalWrite(STEPA, HIGH);
  digitalWrite(STEPX, HIGH);
  digitalWrite(STEPZ, HIGH);
  digitalWrite(STEPY, HIGH);

  delayMicroseconds(delayPerTick);

  digitalWrite(STEPA, LOW);
  digitalWrite(STEPX, LOW);
  digitalWrite(STEPZ, LOW);
  digitalWrite(STEPY, LOW);

  delayMicroseconds(delayPerTick);
}

if (dados.x > 535 && dados.y < 480) {

  digitalWrite(DIRA, LOW);
  digitalWrite(DIRY, HIGH);

  digitalWrite(DIRZ, HIGH);
  digitalWrite(DIRX, LOW);

  digitalWrite(STEPA, HIGH);
  digitalWrite(STEPY, HIGH);
  digitalWrite(STEPZ, HIGH);
  digitalWrite(STEPX, HIGH);

  delayMicroseconds(delayPerTick);

  digitalWrite(STEPA, LOW);
  digitalWrite(STEPY, LOW);
  digitalWrite(STEPZ, LOW);
  digitalWrite(STEPX, LOW);

  delayMicroseconds(delayPerTick);
}

if (dados.x < 495 && dados.y > 520) {

  digitalWrite(DIRA, HIGH);
  digitalWrite(DIRY, LOW);

  digitalWrite(DIRZ, LOW);
  digitalWrite(DIRX, HIGH);

  digitalWrite(STEPA, HIGH);
  digitalWrite(STEPY, HIGH);
  digitalWrite(STEPZ, HIGH);
  digitalWrite(STEPX, HIGH);

  delayMicroseconds(delayPerTick);

  digitalWrite(STEPA, LOW);
  digitalWrite(STEPY, LOW);
  digitalWrite(STEPZ, LOW);
  digitalWrite(STEPX, LOW);

  delayMicroseconds(delayPerTick);
}
}