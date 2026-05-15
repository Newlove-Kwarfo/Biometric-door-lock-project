int button = 2;   //pin of the first button
int LED = 3;   //pin of the GREEND LED
#include<Servo.h> //include the servo library
Servo servo;  //create a servo object
int pos =90;  //initial position of the servo

void  setup() {
  // put your setup code here, to run once:
  servo.attach(9);  //pin  used by the servo
  pinMode(button, INPUT_PULLUP); //define first button as  input pullup
  /*
  INPUT_PULLUP send to arduino LOW signal, so, when you press  the button, you send a LOW signal to arduino
  */
  pinMode(LED, OUTPUT); 
}

void loop() {
  // put your main code here, to run repeatedly:
  if (digitalRead(button) ==  LOW) { //if Value read of the button ==LOW:
    pos--;  //increases the value  of the "pos" variable each time the push button of the left is pressed
    delay(5); //5 milliseconds of delay
    digitalWrite(LED, HIGH);
    servo.write(pos); //servo goes to variable pos
    delay(5000);
    servo.write(0);
    digitalWrite(LED, LOW);
  }
}