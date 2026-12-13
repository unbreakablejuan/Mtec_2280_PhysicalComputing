#include <ESP32Servo.h>

Servo myservo;

// inputs
const int adcPin_1 = 1;
const int adcPin_2 = 2;
const int buttonPin_1 = 39;   // left
const int buttonPin_2 = 40;   // right
const int buttonPin_3 = 42;   // interact
const int buttonPin_4 = 41;   // fire

const int sendInterval = 30;  // ms between data lines

// outputs
const int ledPin1 = 0;        // LED inside button 1
const int ledPin2 = 35;        // LED inside button 2
const int ledPin3 = 36;        // LED inside button 3
const int ledPin4 = 37;        // LED inside button 4 (PLACEHOLDER, set your pin)
const int fanLeft = 48;
int fanLeftSpeed = 0;
const int fanRight = 45;
int fanRightSpeed = 0;

// button state, 0 is off
bool buttonState_1 = 0;
bool buttonState_2 = 0;
bool buttonState_3 = 0;
bool buttonState_4 = 0;
bool linkAlive = 0;

// pot readings
int adcRead_1 = 0;
int adcRead_2 = 0;

// servos
int servo1Pos = 0;
int servo1Pin = 21;
int servo2Pos = 0;
int servo2Pin = 47;

const int pwm_frequency = 25000; // 25 kHz, the recommended fan PWM frequency
const int pwm_resolution = 8;    // duty range 0 to 255

char unityString[40];            // the line that comes from Unity
int lineLen = 0;

unsigned long lastSendTime = 0;  // millis() at the last data line
unsigned long lastUpdateTime = 0;

void setup()
{
  pinMode(buttonPin_1, INPUT_PULLUP);
  pinMode(buttonPin_2, INPUT_PULLUP);
  pinMode(buttonPin_3, INPUT_PULLUP);
  pinMode(buttonPin_4, INPUT_PULLUP);

  ledcAttach(fanLeft, pwm_frequency, pwm_resolution);
  ledcWrite(fanLeft, 0);
  ledcAttach(fanRight, pwm_frequency, pwm_resolution);
  ledcWrite(fanRight, 0);

  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
  pinMode(ledPin3, OUTPUT);
  pinMode(ledPin4, OUTPUT);
  setLeds(0, 0, 0, 0);

  analogReadResolution(10);  // ADC range of 0 to 1023
  Serial.begin(115200);
  Serial.setTimeout(20);

  ESP32PWM::allocateTimer(0);
  myservo.setPeriodHertz(50);
  myservo.attach(servo1Pin, 500, 2500);
  myservo.writeMicroseconds(1500);  // start at the centre
}

void loop()
{
  // Collect a line from Unity, one character at a time
  while (Serial.available())
  {
    char c = Serial.read();
    if (c == '\n')
    {
      unityString[lineLen] = 0;
      handleLine();
      lineLen = 0;
    }
    else if (c != '\r' && lineLen < 39)
    {
      unityString[lineLen++] = c;
    }
  }

  // Failsafe: if Unity stops talking, go to a safe state
  if (linkAlive && millis() - lastUpdateTime > 500)
  {
    linkAlive = false;
    servo1Pos = 90;
    myservo.write(servo1Pos);
    fanLeftSpeed = 0;
    fanRightSpeed = 0;
    setFanSpeed();
    setLeds(0, 0, 0, 0);
  }

  // Send the buttons and pots to Unity
  if (millis() - lastSendTime >= sendInterval)
  {
    lastSendTime = millis();
    adcRead_1 = analogRead(adcPin_1);
    adcRead_2 = analogRead(adcPin_2);
    buttonState_1 = !digitalRead(buttonPin_1);
    buttonState_2 = !digitalRead(buttonPin_2);
    buttonState_3 = !digitalRead(buttonPin_3);
    buttonState_4 = !digitalRead(buttonPin_4);
    Serial.print(buttonState_1);
    Serial.print(',');
    Serial.print(buttonState_2);
    Serial.print(',');
    Serial.print(buttonState_3);
    Serial.print(',');
    Serial.print(buttonState_4);
    Serial.print(',');
    Serial.print(adcRead_1);
    Serial.print(',');
    Serial.print(adcRead_2);
    Serial.print('\n');
  }
}

// Line from Unity: servo1,servo2,fanLeft,fanRight,led1,led2,led3,led4
void handleLine()
{
  char first = unityString[0];

  if (first >= '0' && first <= '9')
  {
    int a, b, c, d, e, f, g, h;
    if (sscanf(unityString, "%d,%d,%d,%d,%d,%d,%d,%d", &a, &b, &c, &d, &e, &f, &g, &h) == 8)
    {
      servo1Pos = constrain(a, 0, 180);
      servo2Pos = constrain(b, 0, 180);
      fanLeftSpeed = constrain(c, 0, 100);
      fanRightSpeed = constrain(d, 0, 100);

      myservo.write(servo1Pos);
      setFanSpeed();
      setLeds(e, f, g, h);

      linkAlive = true;
      lastUpdateTime = millis();
    }
  }
}

// 0 percent is fully off, 1 to 100 maps to duty 51 to 255 (the fan's 20 percent floor)
int fanDuty(int speed)
{
  if (speed <= 0) return 0;
  return map(speed, 1, 100, 51, 255);
}

void setFanSpeed()
{
  ledcWrite(fanLeft, fanDuty(fanLeftSpeed));
  ledcWrite(fanRight, fanDuty(fanRightSpeed));
}

void setLeds(int led1, int led2, int led3, int led4)
{
  digitalWrite(ledPin1, led1 == 1 ? HIGH : LOW);
  digitalWrite(ledPin2, led2 == 1 ? HIGH : LOW);
  digitalWrite(ledPin3, led3 == 1 ? HIGH : LOW);
  digitalWrite(ledPin4, led4 == 1 ? HIGH : LOW);
}