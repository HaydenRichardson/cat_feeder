#include <Wire.h>
#include <RTClib.h>
#include <Servo.h>
#include <HX711.h>

RTC_DS3231 rtc;
Servo servo;
HX711 scale;

int DOUT = 2;
int CLK = 3;
int serv = 9;
bool triggered = false;
int maxweight = 10;
void setup() {
  Serial.begin(9600);
  Wire.begin();
  if (!rtc.begin()) {
    Serial.println("RTC not found");
    while (1);
  }
  servo.attach(serv);
  servo.write(70);
  delay(600);
  servo.detach();
  scale.begin(DOUT, CLK);
  scale.set_scale(63);
  scale.tare();
}

void loop() {
  long reading = -10000;
  if (scale.is_ready()) {
    reading = scale.get_units(10);
    Serial.println(reading);
  }
  DateTime now = rtc.now();
  if((now.hour() == 12 || now.hour() == 18) && !triggered){
    //check for filled
    if(reading < maxWeight){
        servo.attach(serv);
      servo.write(0);
      delay(5000);
      servo.write(70);
      delay(600);
      triggered = true;
      servo.detach();
    }
  }
  //Reset
  else if(now.hour() == 7 || now.hour() == 19){
    triggered = false;
  }
}
