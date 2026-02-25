#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver();

#define SERVO_MIN  150
#define SERVO_MAX  600

// ---------- Servo Control ----------
void setServo(int channel, int angle) {
  int pulse = map(angle, 0, 180, SERVO_MIN, SERVO_MAX);
  pca.setPWM(channel, 0, pulse);
  Serial.print("Servo ");
  Serial.print(channel);
  Serial.print(" -> ");
  Serial.println(angle);
}

void openHand() {
  Serial.println("Opening hand...");
  for (int i = 0; i < 5; i++)
    setServo(i, 0);
}

void closeHand() {
  Serial.println("Closing hand...");
  for (int i = 0; i < 5; i++)
    setServo(i, 180);
}

void pinch() {
  Serial.println("Pinch gesture...");
  setServo(0, 180);  // thumb
  setServo(1, 180);  // index
  setServo(2, 0);
  setServo(3, 0);
  setServo(4, 0);
}

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);   // SDA, SCL

  pca.begin();
  pca.setPWMFreq(50);

  Serial.println("ESP32 Motor Controller Ready");
}

// ---------- Main Loop ----------
void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "OPEN")
      openHand();

    else if (cmd == "CLOSE")
      closeHand();

    else if (cmd == "PINCH")
      pinch();

    else
      Serial.println("Unknown command");
  }
}
