#include <WiFi.h>
#include <PubSubClient.h>

// --- KONFIGURASI WIFI ---
const char* ssid = "******";
const char* password = "*****";

// --- KONFIGURASI MQTT ---
const char* mqtt_server = "broker.emqx.io"; // Broker Publik Gratis
const char* topic_led = "esp32/led/kontrol"; // Nama "ruangan" obrolan

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(9600);
  pinMode(4, OUTPUT); // Pin LED bawaan ESP32

  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback); // Fungsi yang jalan kalau ada pesan masuk
}

void setup_wifi() {
  delay(10);
  Serial.println("Menyambung ke WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung!");
}

// FUNGSI INI JALAN SAAT MQTTX MENGIRIM PESAN
void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Pesan masuk [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);

  if (message == "ON") {
    digitalWrite(4, HIGH); // Nyalakan LED
  } else if (message == "OFF") {
    digitalWrite(4, LOW);  // Matikan LED
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan ke MQTT...");
    if (client.connect("ESP32Client_NamaUnikKamu")) { // Ganti NamaUnikKamu bebas
      Serial.println("Terhubung!");
      client.subscribe(topic_led); // Berlangganan ke topik LED
    } else {
      Serial.print("Gagal, rc=");
      Serial.print(client.state());
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop(); // Menjaga koneksi tetap hidup
}