4/*
  Auto Target Launcher - FINAL v2
  Adds rotary calibration (reverse / offset) and aims at the centre of
  the detected object instead of the last scan angle.

  Wiring:
    HC-SR04  TRIG -> 3, ECHO -> 2
    Rotary servo -> 9, Up/Down servo -> 10, Radar servo -> 11
    Relay IN -> 4
    (Optional) arm switch between pin 5 and GND

  Calibrate ROTARY_REVERSE / ROTARY_OFFSET using launcher_hardware_test.ino.
*/

#include <Servo.h>

Servo rotaryServo;
Servo armServo;
Servo radarServo;

// ---------------- Pins ----------------
#define TRIG_PIN        3
#define ECHO_PIN        2
#define IGNITION_PIN    4
#define ARM_SWITCH_PIN  5

#define ROTARY_PIN      9
#define ARM_PIN         10
#define RADAR_PIN       11

// ---------------- Options ----------------
#define USE_ARM_SWITCH   0   // 1 = need switch (pin 5 to GND) to fire
#define RELAY_ACTIVE_LOW 1   // flip if the relay behaves backwards
#define DEBUG_SERIAL     1   // 1 = print to Serial Monitor (9600 baud)

// ---------------- Rotary calibration ----------------
#define ROTARY_REVERSE   0   // 1 = launcher turns the opposite way to the radar
#define ROTARY_OFFSET    0   // degrees added after mapping (+/-) to line up "straight ahead"

#if RELAY_ACTIVE_LOW
  #define RELAY_ON  LOW
  #define RELAY_OFF HIGH
#else
  #define RELAY_ON  HIGH
  #define RELAY_OFF LOW
#endif

// ---------------- Parameters ----------------
#define TARGET_MIN_CM   10
#define TARGET_MAX_CM   50
#define CONFIRM_HITS    3
#define FIRE_TIME       1000   // ms

#define ROTARY_INITIAL  90
#define ARM_INITIAL     0
#define ARM_FIRE_POS    60

#define RADAR_MIN       20
#define RADAR_MAX       160
#define RADAR_STEP      2
#define SETTLE_MS       15
// ---------------- State ----------------
int radarAngle = RADAR_MIN;
int radarDir   = 1;
int hits       = 0;

int rotaryFromRadar(int a)
{
  int r = ROTARY_REVERSE ? (180 - a) : a;
  r += ROTARY_OFFSET;
  return constrain(r, 0, 180);
}

float readDistanceCm()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(4);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 6000);
  return duration * 0.034 / 2.0;
}

bool isArmed()
{
#if USE_ARM_SWITCH
  return digitalRead(ARM_SWITCH_PIN) == LOW;
#else
  return true;
#endif
}

void engage(int scanAngle)
{
  // Detection is confirmed a couple of steps after the object was first
  // seen, so step back to the middle of the object.
  int targetAngle = constrain(scanAngle - radarDir * RADAR_STEP * (CONFIRM_HITS - 1) / 2,
                              RADAR_MIN, RADAR_MAX);
  int rotaryAngle = rotaryFromRadar(targetAngle);

#if DEBUG_SERIAL
  Serial.print("TARGET radar=");
  Serial.print(targetAngle);
  Serial.print("  rotary=");
  Serial.println(rotaryAngle);
#endif

  rotaryServo.write(rotaryAngle);
  rotaryServo.attach(ROTARY_PIN);
  delay(900);

  armServo.write(ARM_FIRE_POS);
  armServo.attach(ARM_PIN);
  delay(1200);

  if (isArmed())
  {
    digitalWrite(IGNITION_PIN, RELAY_ON);
    delay(FIRE_TIME);
    digitalWrite(IGNITION_PIN, RELAY_OFF);
  }

  while (true);
}

void setup()
{
#if DEBUG_SERIAL
  Serial.begin(9600);
#endif

  digitalWrite(IGNITION_PIN, RELAY_OFF);
  pinMode(IGNITION_PIN, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(ARM_SWITCH_PIN, INPUT_PULLUP);

  rotaryServo.write(ROTARY_INITIAL);
  armServo.write(ARM_INITIAL);
  radarServo.write(RADAR_MIN);
  rotaryServo.attach(ROTARY_PIN);
  armServo.attach(ARM_PIN);
  radarServo.attach(RADAR_PIN);

  delay(2000);

  // Release to stop jitter while scanning.
  // If the arm sags when detached, delete the armServo.detach() line.
  rotaryServo.detach();
  armServo.detach();
}

void loop()
{
  radarServo.write(radarAngle);
  delay(SETTLE_MS);

  float d = readDistanceCm();

#if DEBUG_SERIAL
  Serial.print(radarAngle);
  Serial.print(" deg  ");
  Serial.print(d);
  Serial.println(" cm");
#endif

  if (d >= TARGET_MIN_CM && d <= TARGET_MAX_CM) hits++;
  else hits = 0;

  if (hits >= CONFIRM_HITS && isArmed())
  {
    engage(radarAngle);
  }

  radarAngle += radarDir * RADAR_STEP;
  if (radarAngle >= RADAR_MAX) { radarAngle = RADAR_MAX; radarDir = -1; hits = 0; }
  if (radarAngle <= RADAR_MIN) { radarAngle = RADAR_MIN; radarDir =  1; hits = 0; }
}