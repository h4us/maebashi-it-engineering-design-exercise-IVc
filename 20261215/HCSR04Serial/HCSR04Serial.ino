#include "Arduino.h"

class USonicSensor {
 private:
  uint8_t _trig;
  uint8_t _echo;

 public:
  void begin(uint8_t trig = 2, uint8_t echo = 3) {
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
unsigned long timer;

void setup() {
  Serial.begin(115200);

  timer = millis();
  ussens.begin();
}

void loop() {
  unsigned long now= millis();

  if (now - timer >= 33) { // ~30fps
    float dist = ussens.getDistance();

    Serial.println(int(dist));

    timer = now;
  }
}
