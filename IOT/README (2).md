# Ruangan Pintar: Wokwi / Web Simulator + MQTT + Node-RED

```
simulator.html  <-->  broker MQTT  <-->  Node-RED (dashboard + logika)
```

## Cara menjalankan
Perlu Node.js (versi 22 atau lebih baru) dan internet.

1. Pasang dan jalankan Node-RED:
   ```
   npm install -g node-red
   node-red
   ```
2. Buka http://localhost:1880, lalu menu ☰ > **Manage palette** > **Install** >
   pasang `@flowfuse/node-red-dashboard`.
3. Menu ☰ > **Import** > pilih `flows.json` > **Import** > klik **Deploy**.
4. Jalankan simulator: Wokwi (lihat bawah) atau `simulator.html` (klik **Hubungkan**).
5. Buka dashboard: http://localhost:1880/dashboard/ruangan

## Simulator Wokwi (ESP32)
1. Buka https://wokwi.com/projects/new/esp32.
2. Ganti isi `sketch.ino` dan `diagram.json` dengan isi file yang sama di sini.
3. Buka tab **Library Manager**, tambahkan `PubSubClient` dan `DHT sensor library for ESPx`.
4. Klik tombol **Play**. Tunggu sampai Serial Monitor menampilkan `OK` untuk WiFi dan MQTT.
5. Klik sensor DHT22, lalu geser suhunya ke 32 (LED biru/kipas menyala) atau 27 (mati).

Rangkaian: DHT22 di pin 15, LED kipas di pin 26, LED lampu di pin 27.
Jangan jalankan `simulator.html` bersamaan, karena data sensornya akan bercampur.

## Coba
- Geser suhu ke 32: kipas di simulator berputar. Turunkan ke 27: kipas mati.
- Nyalakan **Lampu** dari dashboard.
- Klik saklar **Kipas**: mode otomatis mati dan kipas dikendalikan manual.

## Topik MQTT (prefix `ruangan-demo-7391`)
| Topik | Arah | Isi |
|---|---|---|
| `.../sensor` | simulator → Node-RED | `{"suhu":27,"kelembapan":60}` |
| `.../kipas/set` | Node-RED → simulator | `ON` / `OFF` |
| `.../lampu/set` | Node-RED → simulator | `ON` / `OFF` |
| `.../status` | simulator → Node-RED | `online` / `offline` |

## Penting: broker publik
`broker.emqx.io` bisa dipakai siapa saja, jadi cocok untuk latihan saja.
Ganti prefix dengan nama unik di `simulator.html` dan di semua node MQTT pada Node-RED.

## Memakai Mosquitto lokal (opsional)
Tambahkan di `mosquitto.conf`:
```
listener 1883
listener 9001
protocol websockets
allow_anonymous true
```
Konfigurasi ini tanpa kata sandi, pakai hanya di jaringan tepercaya.
Jalankan `mosquitto -c mosquitto.conf`, ubah server di node broker Node-RED menjadi
`localhost`, dan isi broker di simulator dengan `ws://localhost:9001`.
