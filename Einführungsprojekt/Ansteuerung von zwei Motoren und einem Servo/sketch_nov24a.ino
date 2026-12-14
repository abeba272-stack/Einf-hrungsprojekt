#include <ESP32Servo.h>                             // Erstes include im Sketch

int servoPin = 10;                                  // GPIO für den Servo

const int Motor_links_A_Pin = 4; // 4 = GPIO4       // Der Variablenname darf nicht verändert werden, der GPIO schon
const int Motor_links_B_Pin = 8; // 5 = GPIO1       // Der Variablenname darf nicht verändert werden, der GPIO schon
const int Motor_rechts_A_Pin = 3; // 6 = GPIO2      // (Violet blau) Der Variablenname darf nicht verändert werden, der GPIO schon
const int Motor_rechts_B_Pin = 2; // 7 = GPIO3      // Der Variablenname darf nicht verändert werden, der GPIO schon
const int bodensensor_A_Pin = 0;
const int bodensensor_B_Pin = 1;
const int RoteLED = 7;

#include "PWM.h"                                    // Einbinden der PWM.h-Datei 

Servo myservo;                                      // Die Instanz myservo erzeugen

ESP32PWM ledPWM;


void setup() 
{

  PWM_init();

  myservo.setPeriodHertz(50);      // Perioden-Dauer einstellen
  myservo.attach(servoPin);

  PWM_analogWrite(Motor_rechts_A_Pin,0);            // Beide Motoren auf Geschwindigkeit Null setzen 
  PWM_analogWrite(Motor_rechts_B_Pin,0);
  PWM_analogWrite(Motor_links_A_Pin,0);             //hi leute
  PWM_analogWrite(Motor_links_B_Pin,0);

  Serial.begin(115200);

  pinMode(RoteLED, OUTPUT);
  pinMode(bodensensor_A_Pin, INPUT);
  pinMode(bodensensor_B_Pin, INPUT);

}

void loop() 
{
  
  int sensorA = analogRead(bodensensor_A_Pin);
  int sensorB = analogRead(bodensensor_B_Pin);
  Serial.println(analogRead(bodensensor_A_Pin));
  Serial.println(analogRead(bodensensor_B_Pin));
  bool schwarzA = sensorA > 3000;
  bool schwarzB = sensorB > 3000;
  bool weissA = sensorA <= 2000;
  bool weissB = sensorB <= 2000;
  if (schwarzA || schwarzB){
      motor(Motor_links_A_Pin, Motor_links_B_Pin, false, 0);
      motor(Motor_rechts_A_Pin, Motor_rechts_B_Pin, false, 0);
  }else{
    motor(Motor_links_A_Pin, Motor_links_B_Pin, false, 150);
    motor(Motor_rechts_A_Pin, Motor_rechts_B_Pin, false, 150);
  }                                            //if schleife meine eier über den Boden
}


void korrektur(int seite){              // links = 2 rechts = 1
  while(analogRead(bodensensor_A_Pin) > 2000 || analogRead(bodensensor_B_Pin) > 2000){
    switch (seite){
      case 1:
        motor(Motor_links_A_Pin, Motor_links_B_Pin, true, 200);
        break;
      case 2:
        motor(Motor_rechts_A_Pin, Motor_rechts_B_Pin, true, 200);
      default:
        break;
    }
  }
}

void turnToLine(){
  while(analogRead(bodensensor_A_Pin) > 2000 && analogRead(bodensensor_B_Pin) > 2000){
    motor(Motor_links_A_Pin, Motor_links_B_Pin, true, 200);
  }
}

void turn(int winkel){                                                                          // noch genauer werden (200ms = 60grad)
  float millisekFuerEinenGrad = 3.33;
  float millisek = winkel * millisekFuerEinenGrad;
  motor(Motor_links_A_Pin, Motor_links_B_Pin, true, 200);
  motor(Motor_rechts_A_Pin, Motor_rechts_B_Pin, false, 200);

  delay(millisek);

  motor(Motor_links_A_Pin, Motor_links_B_Pin, true, 0);
  motor(Motor_rechts_A_Pin, Motor_rechts_B_Pin, true, 0);
}

void fahren() {
  motor(Motor_links_A_Pin, Motor_links_B_Pin, false, 150);
  motor(Motor_rechts_A_Pin, Motor_rechts_B_Pin, false, 150);
}

void motor(int pinA, int pinB, bool richtungVR, int temp) {     // true == vorwerts
  if (richtungVR) { PWM_analogWrite(pinA, temp);  PWM_analogWrite(pinB, 0); }
  else        { PWM_analogWrite(pinA, 0);  PWM_analogWrite(pinB, temp); }
}