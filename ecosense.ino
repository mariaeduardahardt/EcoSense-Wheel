#include <Arduino.h>
#include <Wire.h>
#include <SoftwareSerial.h>

float distancia = 0;

#define IN1 3
#define IN2 5
#define IN3 9
#define IN4 10
float getDistance(int trig,int echo){
    pinMode(trig,OUTPUT);
    digitalWrite(trig,LOW);
    delayMicroseconds(2);
    digitalWrite(trig,HIGH);
    delayMicroseconds(10);
    digitalWrite(trig,LOW);
    pinMode(echo, INPUT);
    return pulseIn(echo,HIGH,30000)/58.0;
}
String motor = "";
String direcao = "";
int velocidade, velocidadeA, velocidadeB;

void _delay(float seconds) {
  long endTime = millis() + seconds * 1000;
  while(millis() < endTime) _loop();
}

void setup() {
  pinMode(12,OUTPUT);
  while(1) {
      distancia = getDistance(2,4);
      if(distancia < 20){
        motor = "AB";
        direcao = "TRAS";
        velocidade = 100;

        if(motor == "A" && direcao == "FRENTE"){
         velocidadeA = velocidade;
         analogWrite(IN1, velocidadeA);
         analogWrite(IN2, 0);
        }
        if(motor == "A" && direcao == "TRAS"){
         velocidadeA = velocidade;
         analogWrite(IN1, 0);
         analogWrite(IN2, velocidadeA);
        }
        if(motor == "B" && direcao == "FRENTE"){
         velocidadeB = velocidade;
         analogWrite(IN3, velocidadeB);
         analogWrite(IN4, 0);
        }
        if(motor == "B" && direcao == "TRAS"){
         velocidadeB = velocidade;
         analogWrite(IN3, 0);
         analogWrite(IN4, velocidadeB);
        }
        if(motor == "AB" && direcao == "FRENTE"){
         analogWrite(IN1, velocidade);
         analogWrite(IN2, 0);
         analogWrite(IN3, velocidade);
         analogWrite(IN4, 0);
        }
        if(motor == "AB" && direcao == "TRAS"){
         analogWrite(IN1, 0);
         analogWrite(IN2, velocidade);
         analogWrite(IN3, 0);
         analogWrite(IN4, velocidade);
        }

      }else{
        motor = "AB";

        if(motor == "A"){
         analogWrite(IN1, 0);
         analogWrite(IN2, 0);
        }
        if(motor == "B"){
         analogWrite(IN3, 0);
         analogWrite(IN4, 0);
        }
        if(motor == "AB"){
         analogWrite(IN1, 0);
         analogWrite(IN2, 0);
         analogWrite(IN3, 0);
         analogWrite(IN4, 0);
        }
        tone(12,262,0.25*1000);
        delay(0.25*1000);
        _delay(0.3);

      }

      _loop();
  }

}

void _loop() {
}

void loop() {
  _loop();
}