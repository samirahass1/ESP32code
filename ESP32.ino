#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// PCA9685 object
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40);

// EMG input pin
const int EMG_PIN = 34;

// servo channels
const int THUMB  = 0;
const int INDEX  = 1;
const int MIDDLE = 2;
const int RING   = 3;
const int PINKY  = 4;

// servo pulse limits
#define SERVO_OPEN 150
#define SERVO_CLOSE 600

// EMG thresholds
int EMG_REST = 200;
int EMG_MAX  = 650;

void setup()
{
  Serial.begin(115200);

  pinMode(EMG_PIN, INPUT);

  // start I2C
  Wire.begin(21,22);

  // start PCA9685
  pca.begin();
  pca.setPWMFreq(50);

  Serial.println("EMG Control System Started");
}

void setFinger(int channel, int pulse)
{
  pca.setPWM(channel, 0, pulse);
}

void setHand(int pulse)
{
  setFinger(THUMB, pulse);
  setFinger(INDEX, pulse);
  setFinger(MIDDLE, pulse);
  setFinger(RING, pulse);
  setFinger(PINKY, pulse);
}

int readEMG()
{
  int total = 0;

  // simple smoothing
  for(int i=0;i<10;i++)
  {
    total += analogRead(EMG_PIN);
  }

  return total/10;
}

void loop()
{
  int emgValue = readEMG();

  Serial.print("EMG: ");
  Serial.println(emgValue);

  int servoPulse;

  if(emgValue < EMG_REST)
  {
    servoPulse = SERVO_OPEN;
  }
  else if(emgValue > EMG_MAX)
  {
    servoPulse = SERVO_CLOSE;
  }
  else
  {
    servoPulse = map(emgValue, EMG_REST, EMG_MAX, SERVO_OPEN, SERVO_CLOSE);
  }

  setHand(servoPulse);

  delay(20);
}
