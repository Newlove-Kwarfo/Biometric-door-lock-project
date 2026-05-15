#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>
#include <Servo.h>

Servo servo;
int pos = 90;
const int LED = 4;

// SoftwareSerial pins for UNO (change if using hardware serial)
SoftwareSerial mySerial(2, 3); // RX, TX
Adafruit_Fingerprint finger(&mySerial);

void setup() {
  Serial.begin(9600);     // Monitor
  finger.begin(57600);    // Fingerprint baud rate

  if (finger.verifyPassword()) {
    Serial.println("Found fingerprint sensor!");
  } else {
    Serial.println("Fingerprint sensor not found :(");
    while (1) { delay(1); }
  }

  servo.attach(9);
  pinMode(LED, OUTPUT);
  servo.write(pos);
}

void loop() {
  // Attempt to scan fingerprint
  if (getFingerprintID() >= 0) {
    Serial.println("Fingerprint recognized!");
    pos--;             // step servo (like button press)
    servo.write(pos);
    digitalWrite(LED, HIGH);
    delay(5000);
    servo.write(0);
    digitalWrite(LED, LOW);
  }
}

// Returns fingerprint ID or -1 if no match
int getFingerprintID() {
  if (finger.getImage() != FINGERPRINT_OK) return -1;
  if (finger.image2Tz() != FINGERPRINT_OK) return -1;
  if (finger.fingerFastSearch() != FINGERPRINT_OK) return -1;
  return finger.fingerID;
}
