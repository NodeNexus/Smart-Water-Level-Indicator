/*
 * ESP8266 water level indicator
 * Prints the tank level and sounds an alarm when it is nearly full.
 */
const uint8_t TRIG_PIN = D5;
const uint8_t ECHO_PIN = D6;  // through a 1k/2k divider, the HC-SR04 answers at 5 V
const uint8_t BUZZER_PIN = D7, LED_PIN = D8;

const float EMPTY_CM = 100, FULL_CM = 10;       // sensor to water
const float ALARM_PCT = 90, CLEAR_PCT = 85;     // the gap stops ripples from toggling the alarm
const unsigned long BEEP_FOR_MS = 60000;        // then only the LED stays on

float level = NAN;
bool alarmOn = false;
unsigned long alarmSince = 0;

// Percent full, or NAN when no echo comes back. An unplugged sensor must not look like a full tank.
float readLevel() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  const unsigned long echo = pulseIn(ECHO_PIN, HIGH, 25000);
  if (echo == 0) return NAN;
  const float distance = echo * 0.0343f / 2;
  return constrain((EMPTY_CM - distance) / (EMPTY_CM - FULL_CM) * 100.0f, 0.0f, 100.0f);
}

void updateLevel() {
  static uint8_t misses = 0;
  const float reading = readLevel();
  if (isnan(reading)) {
    if (misses < 3) misses++;
    if (misses == 3) level = NAN;
  } else {
    misses = 0;
    level = isnan(level) ? reading : level + (reading - level) * 0.5f;
  }

  if (!alarmOn && level >= ALARM_PCT) {
    alarmOn = true;
    alarmSince = millis();
  } else if (alarmOn && !(level >= CLEAR_PCT)) {
    alarmOn = false;
  }

  if (isnan(level)) Serial.println("No echo. Check the sensor.");
  else Serial.printf("%.0f %% full%s\n", level, alarmOn ? ", ALARM" : "");
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  static unsigned long lastCheck = 0;
  const unsigned long now = millis();
  if (now - lastCheck >= 500) {
    lastCheck = now;
    updateLevel();
  }
  const bool beep = alarmOn && now - alarmSince < BEEP_FOR_MS && now % 1000 < 200;
  const bool faultBlink = isnan(level) && now % 2000 < 100;
  digitalWrite(BUZZER_PIN, beep ? HIGH : LOW);
  digitalWrite(LED_PIN, alarmOn || faultBlink ? HIGH : LOW);
  delay(5);
}
