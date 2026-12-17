# SMART-ROOM-IAKN

Prototipe sistem kontrol pencahayaan otomatis ruangan (*Smart Room*) berbasis **ESP32** dengan pemantauan kondisi cahaya, deteksi gerakan, notifikasi buzzer, dan tampilan status pada LCD I2C 16x2.

## Komponen & Konfigurasi Pin ESP32

| Komponen / Fungsi | Pin ESP32 | Keterangan |
| :--- | :--- | :--- |
| **PIR Sensor** (Gerakan) | `GPIO 27` | Input digital (dengan filter/debounce & pemanasan 30 detik) |
| **Potensiometer** (Batas Gelap) | `GPIO 34` | Input analog (12-bit) |
| **LDR Sensor** (Cahaya) | `GPIO 35` | Input analog (12-bit, mendukung `LDR_TERBALIK`) |
| **Buzzer** | `GPIO 25` | Output aktif saat deteksi gerakan baru |
| **LED / Lampu** | `GPIO 26` | Output nyala saat gelap + ada gerakan / masa tahan 10 detik |
| **LCD I2C 16x2** | `SDA: GPIO 21`, `SCL: GPIO 22` | Alamat I2C `0x27` |

## Library yang Dibutuhkan
* `Wire.h` (bawaan)
* `LiquidCrystal_I2C.h`

## Cara Menggunakan
1. Buka file `smart_room.ino` di Arduino IDE.
2. Pilih *board* **ESP32** dan *port* yang sesuai.
3. Sesuaikan `LDR_TERBALIK` jika diperlukan sesuai karakter modul LDR.
4. *Compile* dan *upload* kode ke ESP32, lalu buka *Serial Monitor* di baud rate `115200` untuk melihat log.