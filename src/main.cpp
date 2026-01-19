#include <ESP8266WiFi.h>
#include <PubSubClient.h>
// --- ตั้งค่า WiFi ---
const char* ssid = "S25 FE ของ PP";          // ชื่อ WiFi
const char* password = "00000000";  // รหัสผ่าน WiFi
// --- ตั้งค่า MQTT Broker (ตัวอย่างใช้ Public Broker) ---
const char* mqtt_server = "broker.hivemq.com"; 
const int mqtt_port = 1883;
const char* topic_sub = "iot/room1/led";      // Topic ที่ใช้รอรับคำสั่ง
WiFiClient espClient;
PubSubClient client(espClient);

const int ledPin = 5; // ขา D1
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}
// ฟังก์ชัน Callback เมื่อได้รับข้อความจาก MQTT
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
 
  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);

  // ตรวจสอบข้อความเพื่อควบคุม LED
  if (message == "ON") {
    digitalWrite(ledPin, HIGH); // เปิดไฟ
    Serial.println("LED is NOW ON");
  } else if (message == "OFF") {
    digitalWrite(ledPin, LOW);  // ปิดไฟ
    Serial.println("LED is NOW OFF");
  }
}

void reconnect() {
  // วนลูปจนกว่าจะเชื่อมต่อ MQTT ได้
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // สร้าง Client ID แบบสุ่ม
    String clientId = "ESP8266Client-";
    clientId += String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      // เมื่อเชื่อมต่อสำเร็จ ให้ Subscribe ที่ Topic
      client.subscribe(topic_sub);
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}



void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}