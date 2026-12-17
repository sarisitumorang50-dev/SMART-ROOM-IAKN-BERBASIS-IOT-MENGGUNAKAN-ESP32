# SMART-ROOM-IAKN-BERBASIS-IOT-MENGGUNAKAN-ESP32


Prototipe sistem kontrol pencahayaan otomatis ruangan (*Smart Room*) berbasis ESP32 dengan pemantauan kondisi cahaya, deteksi gerakan, notifikasi buzzer, dan tampilan status pada LCD I2C 16x2.

## 1. Deskripsi Project

**SMART-ROOM-IAKN** merupakan prototipe sistem pencahayaan otomatis ruangan berbasis mikrokontroler ESP32 yang mengombinasikan sensor gerak PIR, sensor cahaya LDR, dan potensiometer sebagai pengatur ambang batas gelap.

Sistem bekerja secara *non-blocking* menggunakan `millis()` untuk membaca sensor, menerapkan *debounce* PIR dan histeresis cahaya agar tidak terjadi kedipan berulang, mengontrol lampu/LED beserta durasi tahan nyala, membunyikan buzzer saat deteksi gerakan baru, serta menampilkan status sistem ke LCD I2C 16x2 dan Serial Monitor.

## 2. Tujuan Project

- Mengotomatisasi penyalaan lampu ruangan berdasarkan kondisi cahaya dan keberadaan/gerakan manusia.
- Menyediakan pengaturan ambang batas intensitas cahaya secara fleksibel menggunakan potensiometer.
- Mengurangi *false trigger* dan kedipan lampu melalui *debounce* sinyal PIR, pemanasan awal PIR, serta histeresis pembacaan cahaya.
- Memberikan indikator suara singkat menggunakan buzzer saat gerakan baru terdeteksi.
- Menampilkan informasi status ruangan secara langsung pada LCD I2C 16x2 dan Serial Monitor.

## 3. Komponen Hardware

| Komponen / Fungsi | Pin ESP32 | Keterangan |
| :--- | :--- | :--- |
| **ESP32** | — | Mikrokontroler utama pengendali sensor, aktuator, dan tampilan |
| **PIR Sensor (Gerakan)** | `GPIO 27` | Input digital (dengan filter/*debounce* 200 ms & pemanasan 30 detik) |
| **Potensiometer (Batas Gelap)** | `GPIO 34` | Input analog (12-bit, nilai `0–4095` sebagai ambang batas cahaya) |
| **LDR Sensor (Cahaya)** | `GPIO 35` | Input analog (12-bit, mendukung opsi `LDR_TERBALIK`) |
| **Buzzer** | `GPIO 25` | Output aktif saat deteksi gerakan baru (durasi 500 ms) |
| **LED / Lampu** | `GPIO 26` | Output nyala saat kondisi gelap + ada gerakan / masa tahan (*hold*) 10 detik |
| **LCD I2C 16x2** | SDA: `GPIO 21`, SCL: `GPIO 22` | Tampilan status 2 baris (alamat I2C default `0x27`) |
| **Kabel Jumper & Breadboard** | — | Media penghubung dan *prototyping* rangkaian |

## 4. Software dan Teknologi

- **Arduino IDE** dengan dukungan *board* **ESP32**
- **Bahasa pemrograman C/C++** (Arduino framework)
- **`Wire.h`** (library bawaan untuk komunikasi I2C)
- **`LiquidCrystal_I2C.h`** (library untuk mengendalikan LCD I2C)

## 5. Fitur Sistem

1. **Pemanasan awal sensor PIR** selama 30 detik saat *startup* dengan indikator pada LCD.
2. **Filter *debounce* PIR** (`200 ms`) untuk meredam gangguan sinyal sesaat.
3. **Pengaturan ambang batas cahaya *real-time*** melalui potensiometer serta dukungan mode `LDR_TERBALIK` dan histeresis (`100`) agar perpindahan status `TERANG` / `GELAP` stabil.
4. **Kontrol lampu otomatis dengan *hold time*** (`10000 ms` / 10 detik) setelah gerakan terakhir terdeteksi selama ruangan masih dalam kondisi gelap.
5. **Notifikasi buzzer** selama `500 ms` ketika mendeteksi gerakan baru (`motionDetected && !prevMotion`).
6. **Monitoring lokal** melalui LCD I2C 16x2 dan log detail pada Serial Monitor (`115200` baud).

## 6. File Project

- `Project_UAS_IOT_2.ino` : File program utama untuk ESP32.

## 7. Identitas Project

| Atribut | Keterangan |
| :--- | :--- |
| **Nama Project** | Smart Room Lighting System (`SMART-ROOM-IAKN`) |
| **Kelompok** | 2 |
| **Platform** | ESP32 |
| **Bidang** | Internet of Things (IoT) / Embedded Systems |

## 8. Cara Menggunakan

1. Buka file `smart_room.ino` di **Arduino IDE**.
2. Pilih *board* **ESP32** dan *port* COM yang sesuai.
3. Sesuaikan konstanta bila diperlukan (seperti `LCD_ADDR` jika alamat modul I2C bukan `0x27`, atau `LDR_TERBALIK` sesuai karakter modul LDR).
4. *Compile* dan *upload* kode ke ESP32, lalu buka **Serial Monitor** di *baud rate* `115200` untuk memantau log status sistem.
