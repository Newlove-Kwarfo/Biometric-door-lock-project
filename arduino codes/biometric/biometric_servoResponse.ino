#include <Servo.h>

Servo lockServo;
const int buttonPin = 2;
int buttonState = 0;

void setup() {
  lockServo.attach(9); // Servo signal on D9
  pinMode(buttonPin, INPUT);
  lockServo.write(0); // Locked position
}

void loop() {
  buttonState = digitalRead(buttonPin);
  
  if (buttonState == HIGH) {
    lockServo.write(90); // Unlock position
    delay(5000);         // Keep unlocked for 5 seconds
    lockServo.write(0);  // Lock again
  }
}
