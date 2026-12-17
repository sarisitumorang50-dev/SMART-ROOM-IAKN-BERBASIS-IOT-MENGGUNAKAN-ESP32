#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== PIN =====
const int PIR_PIN    = 27;
const int POT_PIN    = 34;
const int LDR_PIN    = 35;
const int BUZZER_PIN = 25;
const int LED_PIN    = 26;

// ===== PENGATURAN =====
// Ubah ke true jika nilai LDR KECIL saat gelap (sesuai rangkaian/modul Anda)
const bool LDR_TERBALIK = false;

int nilaiLDR = 0;
int nilaiPOT = 0;
int batasGelap = 1500;
int statusPIR = LOW;

bool ruanganGelap = false;
bool adaGerakan = false;
bool statusLampu = false;
bool gerakanSebelumnya = false;
bool buzzerAktif = false;

// ===== WAKTU =====
unsigned long waktuBuzzer = 0;
unsigned long waktuPIR = 0;
unsigned long waktuSerial = 0;
unsigned long waktuLCD = 0;
unsigned long waktuGerakanTerakhir = 0;

const unsigned long FILTER_PIR     = 200;
const unsigned long DURASI_BUZZER  = 500;
const unsigned long PEMANASAN_PIR  = 30000;
const unsigned long DURASI_LAMPU   = 10000;  // lampu tetap nyala 10 detik
const int HISTERESIS = 100;                  // mencegah LED berkedip di batas

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(PIR_PIN, INPUT);
  pinMode(POT_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  analogReadResolution(12);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Tes LED: kedip 3x. Jika tidak berkedip = masalah wiring/polaritas
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART LIGHTING");
  lcd.setCursor(0, 1);
  lcd.print("Sistem Dimulai");
  Serial.println("SMART ROOM ESP32 - PIR pemanasan");
  delay(1500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("PIR PEMANASAN");
  lcd.setCursor(0, 1);
  lcd.print("Tunggu 30 detik");

  unsigned long mulaiPemanasan = millis();
  while (millis() - mulaiPemanasan < PEMANASAN_PIR) {
    delay(100);
  }

  statusPIR = digitalRead(PIR_PIN);
  gerakanSebelumnya = (statusPIR == HIGH);
  if (gerakanSebelumnya) {
    waktuGerakanTerakhir = millis();
  }
  waktuPIR = millis();

  lcd.clear();
  Serial.println("SMART ROOM READY");
}

void loop() {
  unsigned long sekarang = millis();

  // 1. BACA SENSOR
  nilaiLDR = analogRead(LDR_PIN);
  nilaiPOT = analogRead(POT_PIN);
  batasGelap = nilaiPOT;   // potensiometer = pengatur batas gelap

  // 2. FILTER PIR (debounce non-blocking)
  int pembacaanPIR = digitalRead(PIR_PIN);
  if (pembacaanPIR != statusPIR) {
    if (sekarang - waktuPIR >= FILTER_PIR) {
      statusPIR = pembacaanPIR;
      waktuPIR = sekarang;
    }
  } else {
    waktuPIR = sekarang;
  }
  adaGerakan = (statusPIR == HIGH);

  if (adaGerakan) {
    waktuGerakanTerakhir = sekarang;
  }

  // 3. KONDISI CAHAYA (dengan histeresis)
  int nilaiCahaya = LDR_TERBALIK ? (4095 - nilaiLDR) : nilaiLDR;

  if (nilaiCahaya > batasGelap + HISTERESIS) {
    ruanganGelap = true;
  } else if (nilaiCahaya < batasGelap - HISTERESIS) {
    ruanganGelap = false;
  }

  // 4. KONTROL LED: gelap DAN (ada gerakan ATAU masih dalam masa tahan)
  bool masihAktif = (waktuGerakanTerakhir != 0) &&
                    (sekarang - waktuGerakanTerakhir < DURASI_LAMPU);
  statusLampu = ruanganGelap && (adaGerakan || masihAktif);
  digitalWrite(LED_PIN, statusLampu ? HIGH : LOW);

  // 5. KONTROL BUZZER (aktif saat mulai terdeteksi gerakan baru)
  if (adaGerakan && !gerakanSebelumnya) {
    digitalWrite(BUZZER_PIN, HIGH);
    buzzerAktif = true;
    waktuBuzzer = sekarang;
  }
  if (buzzerAktif && (sekarang - waktuBuzzer >= DURASI_BUZZER)) {
    digitalWrite(BUZZER_PIN, LOW);
    buzzerAktif = false;
  }
  gerakanSebelumnya = adaGerakan;

  // 6. LCD (pad spasi agar tidak ada sisa karakter lama)
  if (sekarang - waktuLCD >= 250) {
    waktuLCD = sekarang;
    lcd.setCursor(0, 0);
    lcd.print(ruanganGelap ? "Cahaya: GELAP   " : "Cahaya: TERANG  ");
    lcd.setCursor(0, 1);
    lcd.print(adaGerakan ? "PIR:1 " : "PIR:0 ");
    lcd.print("Lampu:");
    lcd.print(statusLampu ? "ON  " : "OFF ");
  }

  // 7. SERIAL
  if (sekarang - waktuSerial >= 500) {
    waktuSerial = sekarang;
    Serial.println("===== SMART ROOM =====");
    Serial.print("LDR: ");            Serial.print(nilaiLDR);
    Serial.print(" | Cahaya: ");       Serial.print(nilaiCahaya);
    Serial.print(" | Batas(POT): ");   Serial.println(batasGelap);
    Serial.print("PIR: ");            Serial.println(statusPIR);
    Serial.print("Gelap: ");          Serial.println(ruanganGelap ? "YA" : "TIDAK");
    Serial.print("Lampu: ");          Serial.println(statusLampu ? "ON" : "OFF");
    Serial.print("Buzzer: ");         Serial.println(buzzerAktif ? "ON" : "OFF");
  }
}
