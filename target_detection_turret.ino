#include <Servo.h>

Servo radarServo;      // D4
Servo aimServo;        // D12
Servo triggerServo;    // D9

#define TRIG 2
#define ECHO 7

float bestDistance;
int bestAngle;

void setup() {
  Serial.begin(9600);

  radarServo.attach(4);
  aimServo.attach(12);
  triggerServo.attach(9);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  aimServo.write(0);
  triggerServo.write(90);

  delay(1000);
}

float getDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0)
    return 999;

  return duration * 0.0343 / 2.0;
}

float averageDistance() {

  float total = 0;

  for (int i = 0; i < 5; i++) {
    total += getDistance();
    delay(5);
  }

  return total / 5.0;
}

void loop() {

  bestDistance = 999;
  bestAngle = -1;

  // Scan from 0° to 180°
  for (int angle = 0; angle <= 180; angle += 2) {

    radarServo.write(angle);

    delay(70);          // wait for servo

    float d = averageDistance();

    Serial.print("Angle: ");
    Serial.print(angle);
    Serial.print("  Distance: ");
    Serial.println(d);

    if (d < bestDistance && d <= 40) {
      bestDistance = d;
      bestAngle = angle;
    }
  }

  if (bestAngle != -1) {

    Serial.print("Target Angle = ");
    Serial.println(bestAngle);

    // Keep radar at detected angle
    radarServo.write(bestAngle);

    delay(500);

    // Move D12 to detected angle
    for (int i = 0; i <= bestAngle; i++) {
      aimServo.write(i);
      delay(15);
    }

    delay(500);

    // Trigger D9
    for (int i = 90; i <= 180; i++) {
      triggerServo.write(i);
      delay(15);
    }

    while (1); // Stop forever
  }

  delay(500);
}