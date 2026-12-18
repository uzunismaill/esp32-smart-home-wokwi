#include <DHT.h>

// --- ESP32 PIN TANIMLAMALARI ---
#define MQ2_PIN       34    // Analog giris (ADC1)
#define DHT_PIN       4     // DHT22 Data pini
#define TRIG_PIN      5     // HC-SR04 Trig
#define ECHO_PIN      18    // HC-SR04 Echo
#define PIR_PIN       19    // PIR Hareket sensoru OUT
#define RELAY_PIN     23    // Role modulu IN
#define BUZZER_PIN    25    // Buzzer (+)

#define DHT_TYPE      DHT22
DHT dht(DHT_PIN, DHT_TYPE);

// --- ESIK DEGERLERI (ESP32 12-bit ADC: 0-4095) ---
int GAS_THRESHOLD         = 1200;  // Sigara dumani icin baslangic esigi (Seri Monitor'e gore ayarla)
const float DIST_ALARM_CM = 25.0;  // Bu mesafenin altinda yakinlik uyarisi
const bool RELAY_ACTIVE_LOW = false; // Wokwi rolesi genellikle HIGH ile tetiklenir (fizikselde cogu LOW)

// --- ZAMANLAMA ---
unsigned long lastSensorRead = 0;
const unsigned long SENSOR_INTERVAL = 1500;

float lastHumidity = 0.0;
float lastTemp = 0.0;
int lastGasValue = 0;
float lastDistanceCm = 0.0;
bool motionDetected = false;

void setRelay(bool state) {
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, state ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PIN, state ? HIGH : LOW);
  }
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) return -1.0;
  return (duration * 0.0343f) / 2.0f;
}

void fireAlarmTone() {
  for (int i = 0; i < 3; i++) {
    tone(BUZZER_PIN, 2400, 120);
    delay(160);
    tone(BUZZER_PIN, 1800, 120);
    delay(160);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(MQ2_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  setRelay(false);
  noTone(BUZZER_PIN);

  dht.begin();

  Serial.println("ESP32 Akilli Ev Sensor Sistemi (Wokwi) baslatildi...");
}

void loop() {
  // PIR hareket sensoru anlik okunur
  motionDetected = (digitalRead(PIR_PIN) == HIGH);

  unsigned long now = millis();
  if (now - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = now;

    lastGasValue = analogRead(MQ2_PIN); // 0 - 4095 arasi
    lastDistanceCm = readDistanceCm();

    float h = dht.readHumidity();
    float t = dht.readTemperature();
    if (!isnan(h) && !isnan(t)) {
      lastHumidity = h;
      lastTemp = t;
    }

    Serial.print("Duman(MQ2): ");
    Serial.print(lastGasValue);
    Serial.print(" | Nem: ");
    Serial.print(lastHumidity, 1);
    Serial.print("% | Isi: ");
    Serial.print(lastTemp, 1);
    Serial.print("C | Mesafe: ");
    if (lastDistanceCm < 0) {
      Serial.print("N/A");
    } else {
      Serial.print(lastDistanceCm, 1);
      Serial.print(" cm");
    }
    Serial.print(" | Hareket: ");
    Serial.println(motionDetected ? "VAR" : "YOK");
  }

  bool smokeAlarm = (lastGasValue >= GAS_THRESHOLD);
  bool tempAlarm  = (lastTemp >= 55.0f);
  bool fireOrSmoke = smokeAlarm || tempAlarm;
  bool proximityAlert = (lastDistanceCm > 0 && lastDistanceCm <= DIST_ALARM_CM);

  // --- ROLE & ALARM MANTIGI ---
  if (fireOrSmoke) {
    setRelay(true);
    Serial.println("ALARM: DUMAN / YANGIN TESPIT EDILDI!");
    fireAlarmTone();
  } else {
    setRelay(motionDetected);

    if (proximityAlert) {
      tone(BUZZER_PIN, 1200, 150);
      delay(250);
    } else if (motionDetected) {
      tone(BUZZER_PIN, 900, 60);
      delay(300);
    } else {
      noTone(BUZZER_PIN);
    }
  }
}
