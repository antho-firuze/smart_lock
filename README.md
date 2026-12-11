# 🔐 Smart Lock System

Sistem kunci pintar berbasis mikrokontroler yang dikembangkan menggunakan **PlatformIO**. Proyek ini dirancang untuk mengelola kontrol akses pintu secara otomatis, aman, dan terintegrasi.

---

## 📋 Daftar Isi
- [Fitur Utama](#-fitur-utama)
- [Arsitektur & Struktur Proyek](#-arsitektur--struktur-proyek)
- [Persyaratan Perangkat Keras](#-persyaratan-perangkat-keras)
- [Instalasi & Penggunaan](#-instalasi--penggunaan)
- [Konfigurasi](#-konfigurasi)
- [Kontribusi](#-kontribusi)
- [Lisensi](#-lisensi)

---

## ✨ Fitur Utama
- **Kontrol Akses Otomatis:** Penguncian dan pembukaan kunci pintu secara elektronik *(sesuaikan dengan metode Anda: RFID, PIN Keypad, Sidik Jari, Bluetooth, atau Wi-Fi/IoT)*.
- **Manajemen Data Lokal:** Penyimpanan konfigurasi dan aset sistem di direktori `data/` *(misalnya menggunakan SPIFFS / LittleFS)*.
- **Struktur Modular:** Pemisahan kode sumber, pustaka kustom, dan *header* untuk kemudahan pemeliharaan dan pengujian.

---

## 📂 Arsitektur & Struktur Proyek

Proyek ini mengikuti struktur standar ekosistem **PlatformIO**:

```text
smart_lock/
├── data/               # Aset web, file konfigurasi JSON, atau sistem file (SPIFFS/LittleFS)
├── include/            # File header proyek (.h) dan definisi pin
├── lib/                # Pustaka (library) privat atau kustom khusus proyek
├── src/                # Kode sumber utama aplikasi (main.cpp, dll.)
├── test/               # Unit test dan pengujian perangkat keras
├── .gitignore          # Daftar file yang diabaikan oleh Git
└── platformio.ini      # Konfigurasi environment, board, dan dependensi PlatformIO
```

---

## 🛠️ Persyaratan Perangkat Keras
*(Sesuaikan daftar komponen di bawah ini dengan rangkaian aktual Anda)*
- **Mikrokontroler:** ESP32 / ESP8266 / Arduino *(cek `platformio.ini`)*
- **Aktuator:** Solenoid Door Lock 12V + Modul Relay 1-Channel
- **Input Akses:** Modul RFID RC522 / Keypad Matrix 4x4 / Sensor Sidik Jari
- **Catu Daya:** Adaptor DC 12V & Step-Down Converter (Buck Converter) ke 5V/3.3V

---

## 🚀 Instalasi & Penggunaan

### 1. Prasyarat Perangkat Lunak
- [Visual Studio Code](https://code.visualstudio.com/)
- Ekstensi [PlatformIO IDE](https://platformio.org/install/ide?install=vscode)

### 2. Langkah Menjalankan Proyek
1. **Clone repositori ini:**
   ```bash
   git clone [https://github.com/antho-firuze/smart_lock.git](https://github.com/antho-firuze/smart_lock.git)
   cd smart_lock
   ```
2. **Buka di VS Code:**
   Buka folder `smart_lock` melalui VS Code. PlatformIO akan secara otomatis mengunduh *toolchain* dan dependensi yang terdaftar di `platformio.ini`.
3. **Upload Filesystem (Opsional, jika menggunakan folder `data/`):**
   Jalankan perintah berikut melalui terminal PlatformIO untuk mengunggah isi folder `data/`:
   ```bash
   pio run --target uploadfs
   ```
4. **Build & Upload Firmware:**
   Hubungkan mikrokontroler ke komputer melalui kabel USB, lalu jalankan:
   ```bash
   pio run --target upload
   ```
5. **Pantau Serial Monitor:**
   ```bash
   pio device monitor
   ```

---

## ⚙️ Konfigurasi
Sebelum melakukan *upload*, pastikan pengaturan berikut sudah disesuaikan di file konfigurasi Anda (di dalam `include/` atau `data/`):
- **Mapping Pin GPIO:** Sesuaikan definisi pin relay, sensor, dan indikator LED.
- **Kredensial Jaringan (jika berbasis IoT):** Atur SSID Wi-Fi, password, atau kredensial broker MQTT/API.

---

## 🤝 Kontribusi
Kontribusi selalu terbuka untuk pengembangan proyek ini:
1. *Fork* repositori ini.
2. Buat *branch* fitur baru (`git checkout -b fitur-baru`).
3. *Commit* perubahan Anda (`git commit -m 'Menambahkan fitur X'`).
4. *Push* ke *branch* tersebut (`git push origin fitur-baru`).
5. Buat **Pull Request**.

---

## 📄 Lisensi
Proyek ini dikembangkan oleh [Ahmad Hertanto](https://github.com/antho-firuze). Silakan tambahkan file `LICENSE` (misalnya lisensi MIT) untuk mengatur hak distribusi dan penggunaan kode.
