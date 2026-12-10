#include <ESP32Servo.h>
 
Servo myservo;
 
//inputs 
const int adcPin_1 = 1;
const int adcPin_2 = 2;
const int buttonPin_1 = 41;
const int buttonPin_2 = 42;
const int buttonPin_3 = 38;
const int buttonPin_4 = 37;

 
const int sendInterval = 30;  // ms between data lines
 
//outputs
const int ledPin1 = 4;
const int ledPin2 = 5;
const int ledPin3 = 6;
const int fanLeft = 7;
int fanLeftSpeed = 0;
const int fanRight = 8;
int fanRightSpeed = 0;
 
// ButtonState is set to off
bool buttonState_1 = 0;
bool buttonState_2 = 0;
bool buttonState_3 = 0;
bool buttonState_4 = 0;
bool linkAlive = 0;
 
// assigns a value to the ADC POT
int adcRead_1 = 0;
int adcRead_2 = 0;
int inByte = 0;
 
//servos
int servo1Pos = 0;
int servo1Pin = 40;
int servo2Pos = 0;
int servo2Pin = 39;
 
const int pwm_frequency = 25000; // SET THE PWM FREQUENCY TO RECOMMENDED 25KHZ
const int pwm_resolution = 8;    // SET PWM RESOLUTION

 
char unityString [40];
 
int lineLen = 0;
 
 
char currentMode = 'M';          // 'F' = FireMode, 'M' = MenuMode, boots in menu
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
  digitalWrite(ledPin1, 0);
  digitalWrite(ledPin2, 0);
  digitalWrite(ledPin3, 0);  // turn LED OFF
  analogReadResolution(10);  // set ADC range of 0 to 1023
  Serial.begin(115200);      // open serial port at 115200bps
  Serial.setTimeout(20);
  ESP32PWM::allocateTimer(0);
  myservo.setPeriodHertz(50);
  myservo.attach(servo1Pin, 500, 2500);
  myservo.writeMicroseconds(1500);       // start at the centre
  
}
 
void loop() 
{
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
}
 
if(millis() - lastSendTime >= sendInterval)
  {
      lastSendTime = millis();
      adcRead_1 = analogRead(adcPin_1); //read pot 1
      adcRead_2 = analogRead(adcPin_2); //read pot 2
      buttonState_1 = !digitalRead(buttonPin_1);  //read button 1
      buttonState_2 = !digitalRead(buttonPin_2);
      buttonState_3 = !digitalRead(buttonPin_3); 
      buttonState_4 = !digitalRead(buttonPin_4); 
      Serial.print(buttonState_1);  //send 1st value
      Serial.print(',');            //send comma ASCII char to separate values
      Serial.print(buttonState_2);  //send 2nd value
      Serial.print(',');            //send comma ASCII char to separate values
      Serial.print(buttonState_3);  //send 3nd value
      Serial.print(',');            //send comma ASCII char to separate values
      Serial.print(buttonState_4);  //send 4nd value
      Serial.print(',');            //send comma ASCII char to separate values
      Serial.print(adcRead_1);      //send 5rd value
      Serial.print(',');            //send comma ASCII char to separate values
      Serial.print(adcRead_2);      //send 6th value
      Serial.print('\n');           //send newline ASCII char to frame end of message
  }
}
 
void handleLine()
{
  char first = unityString[0];
 
  if (first == 'L')
  {
    inByte = unityString[1];   // 0 to 3
    recieveNumber();
  }
  else if (first >= '0' && first <= '9')
  {
    int a, b, c, d;
    if (sscanf(unityString, "%d,%d,%d,%d", &a, &b, &c, &d) == 4)
    {
      servo1Pos = constrain(a, 0, 180);
      servo2Pos = constrain(b, 0, 180);
      
      fanLeftSpeed = constrain(c, 0, 100);
      fanRightSpeed = constrain(d, 0, 100);
      setFanSpeed();
      myservo.write(servo1Pos);
      linkAlive = true;
      lastUpdateTime = millis();
    }
  }
}
 
void setFanSpeed()
{
  int c = 0;
  if (fanLeftSpeed == 0)
      {
        c = 0;
      }
      else
      {
        c = map(fanLeftSpeed,1, 100, 51, 255);
      } 
      ledcWrite(fanLeft, c);
  if (fanRightSpeed == 0)
      {
        c = 0;
      }
      else
      {
        c = map(fanRightSpeed,1, 100, 51, 255);
      } 
      ledcWrite(fanRight, c);
}
void recieveNumber()
{
      if(inByte == '1')
        {
          digitalWrite(ledPin1, HIGH);
          digitalWrite(ledPin2, LOW);
          digitalWrite(ledPin3, LOW);
        }
      else if(inByte == '2')
        {
          digitalWrite(ledPin1, HIGH);
          digitalWrite(ledPin2, HIGH);
          digitalWrite(ledPin3, LOW);
        }
      else if(inByte == '3')
        {
          digitalWrite(ledPin1, HIGH);
          digitalWrite(ledPin2, HIGH);
          digitalWrite(ledPin3, HIGH);
        }
      else if(inByte == '0')
        {
          digitalWrite(ledPin1, LOW);
          digitalWrite(ledPin2, LOW);
          digitalWrite(ledPin3, LOW);
        }
}