#include <Servo.h>
#include <Wire.h>
//#include <LiquidCrystal_I2C.h>

//LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16 column and 2 rows

const int trigPin = 4;
const int echoPin = 3;


Servo radarServo;  // Pin 5
Servo kolServo;    // Pin 6


long duration;
int distance;


void setup() {
 // Wire.begin();
//  lcd.init();  // initialize the lcd
 // lcd.backlight();
 // lcd.home("Merhaba Uzay")
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  radarServo.attach(5);
  kolServo.attach(6);

  radarServo.write(20);
  kolServo.write(100);

  delay(200);

}


void loop() {
  for (int i = 20; i <= 180; i++) {
    radarServo.write(i);
    delay(30);
    distance = calDist();
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
    if (distance <= 20) {
      for (int i = 100; i > 40; i--) {
        kolServo.write(i);
        delay(20);
      }
      for (int i = 40; i < 100; i++) {
        kolServo.write(i);
        delay(20);
      }
    }
  }

  for (int i = 180; i > 20; i--) {
    radarServo.write(i);
    delay(30);
    distance = calDist();
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
    if (distance <= 20) {
      for (int i = 100; i > 40; i--) {
        kolServo.write(i);
        delay(20);
      }
      for (int i = 40; i < 100; i++) {
        kolServo.write(i);
        delay(20);
      }
    }
  }
}

int calDist() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);


  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);


  duration = pulseIn(echoPin, HIGH);


  distance = duration * 0.034 / 2;


  return distance;
}
