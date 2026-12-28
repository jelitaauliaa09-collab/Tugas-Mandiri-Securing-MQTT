# Sistem Deteksi Intensitas Cahaya Berbasis ESP32 dengan Secure MQTT dan LED Matrix 8x8

## 1. Identitas Mahasiswa

| Keterangan | Data |
| :--- | :--- |
| **Nama** | Jelita Aulia |
| **NIM** | 3312501021 |
| **Kelas** | IF3C-Pagi |
| **Program Studi** | D3 Teknik Informatika |
| **Institusi** | Politeknik Negeri Batam |
| **Mata Kuliah** | Pilihan 1 (IoT) |
| **Tugas** | Praktikum Mandiri - Secure MQTT |

## 2. Deskripsi Proyek

Proyek ini merupakan **proyek IoT mandiri** (bukan bagian dari PBL MaritimRFmonitor) yang mengimplementasikan sistem pemantauan intensitas cahaya berbasis **ESP32 DOIT DEVKIT V1**, sensor **LDR**, dan **LED Matrix 8x8 (MAX7219)** dengan komunikasi **MQTT yang diamankan** menggunakan broker privat **Mosquitto** dan autentikasi *username* serta *password*.

> **Catatan Kondisi Awal Repository:**  
> Sebelum pengerjaan ini dilakukan, workspace repository hanya berisi file `README.md` awal dan **belum terdapat kode maupun implementasi MQTT sebelumnya**. Oleh karena itu, implementasi perangkat lunak ESP32 beserta komunikasi MQTT diamankan disiapkan langsung pada repository ini dari awal (tidak mengklaim adanya modifikasi pada proyek MQTT sebelumnya). Proyek ini juga tidak menambahkan antarmuka website atau *frontend*.

## 3. Tujuan Proyek

1. Membaca nilai intensitas cahaya secara analog menggunakan sensor LDR.
2. Memproses nilai pembacaan analog menggunakan mikrokontroler ESP32.
3. Mengklasifikasikan kondisi pencahayaan menjadi `TERANG` atau `GELAP` berdasarkan nilai ambang (*threshold*).
4. Menampilkan simbol **matahari** (`TERANG`) atau **bulan sabit** (`GELAP`) pada LED Matrix 8x8 (sebagai output tambahan perangkat, bukan persyaratan keamanan MQTT).
5. Mengirimkan data nilai sensor dan status melalui protokol MQTT dalam format JSON.
6. Menggunakan broker privat **Mosquitto** (bukan broker publik sebagai broker akhir).
7. Mengamankan komunikasi MQTT dengan autentikasi *username* dan *password* (`allow_anonymous false`).
8. Menyediakan panduan pembuktian perbedaan akses broker sebelum dan sesudah komunikasi diamankan.

## 4. Komponen Hardware

- ESP32 DOIT DEVKIT V1
- Sensor LDR (*Light Dependent Resistor*) dan resistor pembagi tegangan (mis. 10 kΩ)
- LED Matrix 8x8 dengan driver MAX7219
- Breadboard
- Kabel jumper
- Kabel USB

> **Catatan Keamanan Rangkaian LDR:**  
> Gunakan rangkaian pembagi tegangan dengan sumber **3.3V** dari ESP32 (bukan 5V) agar tegangan output analog yang masuk ke **GPIO 34** tetap berada pada batas aman ESP32 (0 – 3.3V). Pin GPIO 34 termasuk kanal **ADC1** sehingga aman digunakan bersamaan dengan WiFi.

## 5. Software dan Library

- Visual Studio Code
- PlatformIO (Framework: Arduino, Board: `esp32doit-devkit-v1`)
- Library **`PubSubClient`** (`knolleary/PubSubClient@^2.8`)
- Library **`MD_MAX72XX`** (`majicdesigns/MD_MAX72XX@^3.5.1`)
- Mosquitto MQTT Broker
- MQTT Explorer

## 6. Struktur Proyek

```text
Tugas-Mandiri-Securing-MQTT/
├── include/
│   ├── sensor.h            # Konfigurasi pin LDR, threshold, logika arah, dan deklarasi sensor
│   ├── display.h           # Konfigurasi pin MAX7219, tipe modul, dan deklarasi tampilan
│   ├── mqtt_handler.h      # Konfigurasi topic MQTT, interval kirim, dan deklarasi MQTT
│   ├── secrets.h           # Kredensial asli (diabaikan oleh Git / .gitignore)
│   └── secrets.example.h   # Template kredensial placeholder (aman untuk GitHub)
├── src/
│   ├── main.cpp            # Program utama (tanpa kredensial)
│   ├── sensor.cpp          # Pembacaan rata-rata ADC LDR & klasifikasi TERANG/GELAP
│   ├── display.cpp         # Pola bitmap matahari/bulan pada LED Matrix MAX7219
│   └── mqtt_handler.cpp    # Koneksi WiFi, autentikasi MQTT, dan publish JSON
├── mosquitto/
│   └── mosquitto.conf      # Konfigurasi broker privat Mosquitto
├── platformio.ini          # Konfigurasi PlatformIO dan dependensi library
├── .gitignore              # Mengecualikan secrets.h, passwd, dan artefak build
└── README.md               # Dokumentasi proyek
```

## 7. Arsitektur Sistem

```mermaid
flowchart LR
    LDR["Sensor LDR (GPIO 34)"] --> ESP["ESP32 DOIT DEVKIT V1"]
    ESP --> MATRIX["LED Matrix 8x8 MAX7219 (DIN 23, CLK 18, CS 5)"]
    ESP -- "MQTT + Auth (Port 1883)" --> BROKER["Broker Privat Mosquitto (allow_anonymous false)"]
    BROKER -- "Subscribe (Auth)" --> EXPLORER["MQTT Explorer / mosquitto_sub"]
```

## 8. Alur Kerja

1. Sensor LDR membaca perubahan intensitas cahaya dalam bentuk tegangan analog.
2. ESP32 membaca nilai ADC 12-bit (rata-rata dari 10 sampel) melalui GPIO 34.
3. ESP32 mengklasifikasikan nilai menjadi `TERANG` atau `GELAP` sesuai `LIGHT_THRESHOLD`.
4. LED Matrix 8x8 menampilkan simbol matahari (`TERANG`) atau bulan sabit (`GELAP`).
5. ESP32 mengirimkan payload JSON ke topic `sensor/cahaya/data` setiap 2 detik.
6. Broker Mosquitto memvalidasi *username* dan *password* sebelum menerima pesan.
7. MQTT Explorer atau `mosquitto_sub` (dengan kredensial valid) digunakan untuk memantau pesan.

Contoh payload JSON (angka hanya contoh):

```json
{
  "nilai_cahaya": 850,
  "status": "TERANG"
}
```

## 9. Konfigurasi GPIO dan Parameter

| Komponen | Pin Modul | Pin ESP32 | Lokasi Pengaturan |
| :--- | :--- | :--- | :--- |
| Sensor LDR (pembagi tegangan) | Analog Out | `GPIO 34` | `LDR_PIN` di [include/sensor.h](include/sensor.h) |
| LED Matrix MAX7219 | `DIN` | `GPIO 23` | `MATRIX_DIN_PIN` di [include/display.h](include/display.h) |
| LED Matrix MAX7219 | `CLK` | `GPIO 18` | `MATRIX_CLK_PIN` di [include/display.h](include/display.h) |
| LED Matrix MAX7219 | `CS` | `GPIO 5` | `MATRIX_CS_PIN` di [include/display.h](include/display.h) |

Parameter yang mudah dikalibrasi saat praktikum:

- **`LIGHT_THRESHOLD`** (default `2000`, rentang ADC `0–4095`) di [include/sensor.h](include/sensor.h).
- **`LDR_INVERT_LOGIC`** (default `true`: nilai rendah = `TERANG` / matahari, nilai tinggi = `GELAP` / bulan, sesuai rangkaian LDR ke GND dan resistor tetap ke 3.3V atau modul LDR umum; ubah ke `false` jika LDR dipasang ke 3.3V dan resistor tetap ke GND) di [include/sensor.h](include/sensor.h).
- **`MATRIX_HW_TYPE`** (default `MD_MAX72XX::FC16_HW`) di [include/display.h](include/display.h), dapat diganti ke `GENERIC_HW`, `PAROLA_HW`, atau `ICSTATION_HW` bila simbol tampak terputar/terbalik.
- **`MQTT_TOPIC_DATA`** (default `sensor/cahaya/data`) dan **`MQTT_PUBLISH_INTERVAL_MS`** (default `2000` ms) di [include/mqtt_handler.h](include/mqtt_handler.h).

## 10. Konfigurasi Broker Privat Mosquitto

File konfigurasi tersedia pada [mosquitto/mosquitto.conf](mosquitto/mosquitto.conf) sesuai modul praktikum:

```conf
listener 1883

listener 9001
protocol websockets

allow_anonymous false
password_file passwd
```

> **Catatan:** Pada lingkungan laptop saat file ini dibuat, `mosquitto.exe` belum ditemukan di `PATH` maupun di `C:\Program Files\mosquitto\`. Pastikan Eclipse Mosquitto sudah terpasang sebelum menjalankan perintah di bawah ini.

### Langkah Menyiapkan User dan Menjalankan Broker

1. Buka terminal dan masuk ke folder `mosquitto/` di dalam proyek ini.
2. Buat file password dan akun MQTT pertama (`user1`):

   ```bash
   mosquitto_passwd -c passwd user1
   ```

   Masukkan password yang diinginkan saat diminta. Jangan commit file `passwd` ke GitHub (sudah diabaikan oleh `.gitignore`).

3. Sesuaikan nilai `password_file` di `mosquitto/mosquitto.conf` dengan lokasi sebenarnya file `passwd` apabila broker dijalankan dari direktori kerja selain folder `mosquitto/` (gunakan path absolut jika diperlukan).
4. Jalankan broker Mosquitto secara verbose:

   ```bash
   mosquitto -c mosquitto.conf -v
   ```

5. Cek alamat IPv4 laptop pada jaringan WiFi yang sama dengan ESP32 menggunakan perintah `ipconfig` (Windows) dan pastikan port **1883** diizinkan pada Windows Defender Firewall untuk jaringan privat (*Private Network*).

## 11. Pengelolaan Kredensial

- Template konfigurasi tersedia di [include/secrets.example.h](include/secrets.example.h) (hanya berisi placeholder).
- File kredensial asli disimpan di **`include/secrets.h`**, yang memuat:
  - `WIFI_SSID`
  - `WIFI_PASSWORD`
  - `MQTT_BROKER_IP`
  - `MQTT_BROKER_PORT` (`1883`)
  - `MQTT_USERNAME` (`user1`)
  - `MQTT_PASSWORD`
  - `MQTT_CLIENT_ID`
- `include/secrets.h` dan `mosquitto/passwd` (serta `passwd`) telah dimasukkan ke [.gitignore](.gitignore) sehingga kredensial asli dan hash password tidak ikut terunggah ke GitHub.
- Kredensial **tidak** dituliskan secara langsung di dalam [src/main.cpp](src/main.cpp).

## 12. Cara Menjalankan Sistem

1. **Siapkan Mosquitto Broker:** Ikuti Bagian 10 untuk membuat file `passwd` dan menjalankan `mosquitto -c mosquitto.conf -v`.
2. **Isi Kredensial Lokal:** Jika `include/secrets.h` belum ada, salin dari `include/secrets.example.h`. Isi `WIFI_SSID`, `WIFI_PASSWORD`, `MQTT_BROKER_IP` (IP laptop), `MQTT_USERNAME`, dan `MQTT_PASSWORD` sesuai konfigurasi broker.
3. **Build & Upload Firmware:** Buka folder proyek ini di VS Code (PlatformIO), hubungkan ESP32 melalui USB, lalu jalankan **Build** (`pio run`) dan **Upload** (`pio run -t upload`).

   > **Catatan Path Non-ASCII di Windows (`ドキュメント`):**  
   > Kompiler `xtensa-esp32-elf-g++` (GCC 8.4) tidak mendukung karakter non-ASCII pada path file sementara PlatformIO. Jika muncul error `Invalid argument` pada file `.tmp`, jalankan build/upload melalui pemetaan drive sementara (ASCII) dari PowerShell:
   >
   > ```powershell
   > subst X: "C:\Users\JEJE\OneDrive\ドキュメント\GitHub\Tugas-Mandiri-Securing-MQTT"
   > & "$env:USERPROFILE\.platformio\penv\Scripts\pio.exe" run -d X:\
   > subst X: /D
   > ```
   >
   > Alternatif lain: salin atau *clone* proyek ke folder tanpa karakter non-ASCII (mis. `C:\Projects\Tugas-Mandiri-Securing-MQTT`) saat proses *build/upload*.

4. **Pantau Serial Monitor:** Jalankan Serial Monitor pada baud rate **`115200`** untuk memeriksa nilai ADC LDR, kalibrasi `LIGHT_THRESHOLD`, serta status koneksi WiFi dan autentikasi MQTT.
5. **Pantau via MQTT Explorer:**
   - Host: `<IP_LAPTOP>`
   - Port: `1883`
   - Username: `user1`
   - Password: `<PASSWORD_MQTT>`
   - Subscribe topic: `sensor/cahaya/#`

## 13. Pengujian Sebelum Diamankan (Broker Publik)

Sesuai modul praktikum, pengujian ini dilakukan menggunakan broker publik yang dipakai pada implementasi MQTT sebelumnya:

1. Hubungkan perangkat ESP32 ke broker publik tanpa autentikasi dan kirimkan data pada topic yang sama.
2. Dari perangkat lain, lakukan *subscribe* ke topic yang sama tanpa *username* dan *password*.
3. Amati dan dokumentasikan apakah pihak lain dapat membaca pesan yang dikirimkan.

> **Status:** *Belum diuji.* Workspace ini sebelumnya belum memiliki kode maupun alamat broker publik. Jangan mengisi hasil pengujian sebelum pengujian benar-benar dilakukan.

## 14. Pengujian Sesudah Diamankan (Broker Privat Mosquitto)

Pastikan broker Mosquitto sedang berjalan (`mosquitto -c mosquitto.conf -v`) dan ESP32 sedang mengirim data ke `sensor/cahaya/data`.

### A. Pengujian Tanpa Username dan Password

```bash
mosquitto_sub -h <IP> -t "sensor/cahaya/#" -v
```

- **Hasil yang diharapkan:** Koneksi ditolak oleh broker karena `allow_anonymous false` (contoh pesan: *Connection error: Connection Refused: not authorised.*).

### B. Pengujian Dengan Username dan Password

```bash
mosquitto_sub -h <IP> -u user1 -P <PASSWORD> -t "sensor/cahaya/#" -v
```

- **Hasil yang diharapkan:** Koneksi berhasil dan pesan JSON dari topic `sensor/cahaya/data` dapat diterima secara berkala.

## 15. Dokumentasi Hasil Pengujian

> Seluruh pengujian perangkat keras dan broker langsung belum dilaksanakan karena akan dilakukan secara langsung di laboratorium menggunakan ESP32 dan broker Mosquitto. Lengkapi tabel dan lampirkan tangkapan layar setelah pengujian selesai.

| No | Skenario Pengujian | Status | Bukti / Catatan |
| :---: | :--- | :--- | :--- |
| 1 | Kompilasi firmware PlatformIO (`pio run`) | **Berhasil** | `RAM: 13.8% (45112/327680 B)`, `Flash: 58.3% (764073/1310720 B)` menggunakan `subst X:` karena path mengandung karakter non-ASCII `ドキュメント` |
| 2 | Pembacaan sensor LDR & klasifikasi `TERANG`/`GELAP` di ESP32 | Belum diuji | Lakukan di laboratorium via Serial Monitor |
| 3 | Tampilan simbol matahari & bulan pada LED Matrix 8x8 | Belum diuji | Lakukan di laboratorium |
| 4 | Sebelum diamankan: *subscribe* tanpa autentikasi di broker publik | Belum diuji | Broker publik sebelumnya tidak tersedia di workspace |
| 5 | Sesudah diamankan: `mosquitto_sub` tanpa kredensial | Belum diuji | Simpan screenshot terminal penolakan koneksi |
| 6 | Sesudah diamankan: `mosquitto_sub` dengan `-u user1 -P <PASSWORD>` | Belum diuji | Simpan screenshot terminal pesan diterima |
| 7 | Pemantauan data melalui MQTT Explorer | Belum diuji | Simpan screenshot MQTT Explorer |
