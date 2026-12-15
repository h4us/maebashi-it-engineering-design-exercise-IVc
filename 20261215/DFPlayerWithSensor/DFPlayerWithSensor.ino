#include "Arduino.h"
#include "DFRobotDFPlayerMini.h"

#if (defined(ARDUINO_AVR_UNO) || defined(ESP8266))   // Using a soft serial port
#include <SoftwareSerial.h>
SoftwareSerial softSerial(4, 5);
#define FPSerial softSerial
#else
#define FPSerial Serial1
#endif

DFRobotDFPlayerMini myDFPlayer;
void printDetail(uint8_t type, int value);

class USonicSensor {
 private:
  uint8_t _trig;
  uint8_t _echo;

 public:
  void begin(uint8_t trig = 3, uint8_t echo = 2) {
    _trig = trig;
    _echo = echo;
    pinMode(_trig, OUTPUT);
    pinMode(_echo, INPUT);
  };
  float getDuration() {
    digitalWrite(_trig, LOW);
    delayMicroseconds(2);
    digitalWrite(_trig, HIGH);
    delayMicroseconds(10);
    digitalWrite(_trig, LOW);

    float duration = pulseIn(_echo, HIGH);

    return duration;
  };
  float getDistance() {
    float Distance = getDuration() * 0.34 / 2;
    if (Distance > 4500.00) {
      return 4500.00;
    } else {
      return Distance;
    }
  };
};

USonicSensor ussens;
bool playing = false;
unsigned long timer;

void setup() {
#if (defined ESP32)
  FPSerial.begin(9600, SERIAL_8N1, D3, D2);
#else
  FPSerial.begin(9600);
#endif

  Serial.begin(115200);

  Serial.println();
  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));

  if (!myDFPlayer.begin(FPSerial, true, true)) {  //Use serial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while(true){
      delay(0); // Code to compatible with ESP8266 watch dog.
    }
  }
  Serial.println(F("DFPlayer Mini online."));

  myDFPlayer.volume(15);  //Set volume value. From 0 to 30

  timer = millis();
  ussens.begin();
}

void loop() {
  unsigned long _now = millis();

  if (_now - timer > 66) { // ~15fps
    float dist = ussens.getDistance();

    if (dist < 300) {
      if (!playing) {
        myDFPlayer.play();
        myDFPlayer.enableLoop();
        playing = true;
      }

      myDFPlayer.volume(map(long(dist), 300, 20, 5, 30));
    } else {
      if (playing) {
        myDFPlayer.stop();
        playing = false;
      }
    }

    timer = _now;
  }
}
