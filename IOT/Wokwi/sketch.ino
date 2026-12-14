#include <WiFi.h>
#include <PubSubClient.h>
#include <DHTesp.h>

const char* BROKER = "broker.emqx.io";
#define PREFIX "ruangan-demo-7391"   // harus sama dengan topik di Node-RED

const int PIN_DHT = 15;
const int PIN_KIPAS = 26;   // LED biru sebagai kipas
const int PIN_LAMPU = 27;   // LED kuning sebagai lampu

WiFiClient wifi;
PubSubClient mqtt(wifi);
DHTesp dht;
unsigned long terakhirKirim = 0;

void terimaPesan(char* topik, byte* isi, unsigned int panjang) {
  bool nyala = (panjang == 2 && memcmp(isi, "ON", 2) == 0);
  int pin = strstr(topik, "/kipas/") ? PIN_KIPAS : PIN_LAMPU;
  digitalWrite(pin, nyala);
  Serial.printf("TERIMA %s %s\n", topik, nyala ? "ON" : "OFF");
}

void hubungkanMqtt() {
  while (!mqtt.connected()) {
    String id = "esp32-" + String(esp_random(), HEX);
    Serial.print("Menghubungkan MQTT... ");
    // Argumen setelah ID: pesan otomatis "offline" bila perangkat terputus
    if (mqtt.connect(id.c_str(), PREFIX "/status", 0, true, "offline")) {
      Serial.println("OK");
      mqtt.publish(PREFIX "/status", "online", true);
      mqtt.subscribe(PREFIX "/kipas/set");
      mqtt.subscribe(PREFIX "/lampu/set");
    } else {
      Serial.printf("gagal (rc=%d), coba lagi\n", mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_KIPAS, OUTPUT);
  pinMode(PIN_LAMPU, OUTPUT);
  dht.setup(PIN_DHT, DHTesp::DHT22);

  WiFi.begin("Wokwi-GUEST", "", 6);
  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }
  Serial.println(" OK");

  mqtt.setServer(BROKER, 1883);
  mqtt.setCallback(terimaPesan);
}

void loop() {
  if (!mqtt.connected()) hubungkanMqtt();
  mqtt.loop();

  if (millis() - terakhirKirim >= 2000) {
    terakhirKirim = millis();
    TempAndHumidity d = dht.getTempAndHumidity();
    if (dht.getStatus() != DHTesp::ERROR_NONE) return;

    char pesan[64];
    snprintf(pesan, sizeof(pesan), "{\"suhu\":%.1f,\"kelembapan\":%.1f}", d.temperature, d.humidity);
    mqtt.publish(PREFIX "/sensor", pesan);
    Serial.printf("KIRIM  %s\n", pesan);
  }
}
