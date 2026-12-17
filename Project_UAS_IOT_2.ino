#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// =====================================
// KONFIGURASI LCD I2C
// =====================================
const uint8_t LCD_ADDR = 0x27;
const uint8_t LCD_COLS = 16;
const uint8_t LCD_ROWS = 2;

const int SDA_PIN = 21;
const int SCL_PIN = 22;

LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

// =====================================
// PIN ESP32
// =====================================
const int PIR_PIN    = 27;
const int POT_PIN    = 34;
const int LDR_PIN    = 35;
const int BUZZER_PIN = 25;
const int LED_PIN    = 26;

// =====================================
// LOGIKA & PENGATURAN SISTEM
// =====================================
// Ubah ke true jika nilai LDR kecil saat gelap
const bool LDR_TERBALIK = false;

const int ADC_MAX       = 4095;
const int HISTERESIS    = 100;
const int PIR_ACTIVE    = HIGH;
const int LED_ON        = HIGH;
const int LED_OFF       = LOW;
const int BUZZER_ON     = HIGH;
const int BUZZER_OFF    = LOW;

// =====================================
// PENGATURAN WAKTU (ms)
// =====================================
const unsigned long SENSOR_INTERVAL = 100;
const unsigned long LCD_INTERVAL    = 250;
const unsigned long SERIAL_INTERVAL = 500;
const unsigned long FILTER_PIR      = 200;
const unsigned long DURASI_BUZZER   = 500;
const unsigned long PEMANASAN_PIR   = 30000;
const unsigned long DURASI_LAMPU    = 10000;

// =====================================
// TIMER
// =====================================
unsigned long lastSensorRead  = 0;
unsigned long lastLCDUpdate   = 0;
unsigned long lastSerialPrint = 0;
unsigned long lastPIRChange   = 0;
unsigned long lastMotionTime  = 0;
unsigned long buzzerStartTime = 0;

// =====================================
// STATUS SENSOR & AKTUATOR
// =====================================
int nilaiLDR   = 0;
int nilaiPOT   = 0;
int nilaiCahaya = 0;
int batasGelap = 1500;
int rawPIR     = LOW;

bool motionDetected = false;
bool prevMotion     = false;
bool roomDark       = false;
bool lampOn         = false;
bool buzzerActive   = false;

// =====================================
// PEMBACAAN & FILTER PIR
// =====================================
void updatePIR(unsigned long now) {
  int reading = digitalRead(PIR_PIN);

  if (reading != rawPIR) {
    rawPIR = reading;
    lastPIRChange = now;
  }

  if ((now - lastPIRChange) >= FILTER_PIR) {
    motionDetected = (rawPIR == PIR_ACTIVE);
  }

  if (motionDetected) {
    lastMotionTime = now;
  }
}

// =====================================
// PEMBACAAN CAHAYA & AMBANG BATAS
// =====================================
void updateLightStatus() {
  nilaiLDR = analogRead(LDR_PIN);
  nilaiPOT = analogRead(POT_PIN);
  batasGelap = nilaiPOT;

  nilaiCahaya = LDR_TERBALIK ? (ADC_MAX - nilaiLDR) : nilaiLDR;

  if (nilaiCahaya > batasGelap + HISTERESIS) {
    roomDark = true;
  } else if (nilaiCahaya < batasGelap - HISTERESIS) {
    roomDark = false;
  }
}

// =====================================
// KONTROL LAMPU & BUZZER
// =====================================
void updateLamp(unsigned long now) {
  bool holdActive = (lastMotionTime != 0) && ((now - lastMotionTime) < DURASI_LAMPU);
  lampOn = roomDark && (motionDetected || holdActive);

  digitalWrite(LED_PIN, lampOn ? LED_ON : LED_OFF);
}

void updateBuzzer(unsigned long now) {
  if (motionDetected && !prevMotion) {
    digitalWrite(BUZZER_PIN, BUZZER_ON);
    buzzerActive = true;
    buzzerStartTime = now;
  }

  if (buzzerActive && ((now - buzzerStartTime) >= DURASI_BUZZER)) {
    digitalWrite(BUZZER_PIN, BUZZER_OFF);
    buzzerActive = false;
  }

  prevMotion = motionDetected;
}

// =====================================
// TAMPILAN LCD & SERIAL MONITOR
// =====================================
void updateLCD() {
  lcd.setCursor(0, 0);
  lcd.print(roomDark ? "Cahaya: GELAP   " : "Cahaya: TERANG  ");

  lcd.setCursor(0, 1);
  lcd.print(motionDetected ? "PIR:1 " : "PIR:0 ");
  lcd.print("Lampu:");
  lcd.print(lampOn ? "ON  " : "OFF ");
}

void printStatus() {
  Serial.println();
  Serial.println("===== SMART ROOM SYSTEM =====");
  Serial.print("LDR Raw: ");      Serial.println(nilaiLDR);
  Serial.print("Cahaya: ");       Serial.println(nilaiCahaya);
  Serial.print("Batas (POT): ");  Serial.println(batasGelap);
  Serial.print("Status Cahaya: "); Serial.println(roomDark ? "GELAP" : "TERANG");
  Serial.print("Gerakan PIR: ");  Serial.println(motionDetected ? "TERDETEKSI" : "TIDAK");
  Serial.print("Lampu: ");        Serial.println(lampOn ? "ON" : "OFF");
  Serial.print("Buzzer: ");       Serial.println(buzzerActive ? "ON" : "OFF");
  Serial.println("=============================");
}

// =====================================
// INISIALISASI PERANGKAT KERAS
// =====================================
void initHardware() {
  pinMode(PIR_PIN, INPUT);
  pinMode(POT_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  analogReadResolution(12);

  digitalWrite(LED_PIN, LED_OFF);
  digitalWrite(BUZZER_PIN, BUZZER_OFF);

  // Tes LED awal
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PIN, LED_ON);
    delay(200);
    digitalWrite(LED_PIN, LED_OFF);
    delay(200);
  }

  Wire.begin(SDA_PIN, SCL_PIN);
  lcd.init();
  lcd.backlight();
}

void warmupPIR() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("PIR PEMANASAN");
  lcd.setCursor(0, 1);
  lcd.print("Tunggu 30 detik");

  unsigned long startWarmup = millis();
  while ((millis() - startWarmup) < PEMANASAN_PIR) {
    delay(100);
  }

  rawPIR = digitalRead(PIR_PIN);
  motionDetected = (rawPIR == PIR_ACTIVE);
  prevMotion = motionDetected;

  if (motionDetected) {
    lastMotionTime = millis();
  }
  lastPIRChange = millis();
}

// =====================================
// SETUP & LOOP
// =====================================
void setup() {
  Serial.begin(115200);
  delay(1000);

  initHardware();

  lcd.setCursor(0, 0);
  lcd.print("SMART LIGHTING");
  lcd.setCursor(0, 1);
  lcd.print("Sistem Dimulai");
  Serial.println("SMART ROOM ESP32 STARTING");
  delay(1500);

  warmupPIR();

  lcd.clear();
  Serial.println("SMART ROOM READY");
}

void loop() {
  unsigned long now = millis();

  if ((now - lastSensorRead) >= SENSOR_INTERVAL) {
    lastSensorRead = now;
    updatePIR(now);
    updateLightStatus();
    updateLamp(now);
    updateBuzzer(now);
  }

  if ((now - lastLCDUpdate) >= LCD_INTERVAL) {
    lastLCDUpdate = now;
    updateLCD();
  }

  if ((now - lastSerialPrint) >= SERIAL_INTERVAL) {
    lastSerialPrint = now;
    printStatus();
  }
}
