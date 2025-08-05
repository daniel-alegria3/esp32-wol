#include <WiFi.h>
#include <WebServer.h>
#include <ESPping.h>
#include <webui.h>

/* ESP32 WIFI-NIC MAC: 08:B6:1F:B8:9A:A8 */

#define PWRBTN_PIN 4
// #define PWRLED_PIN 7

WebServer server(80);
void handle_root();
void handle_ping();
void handle_press_pwrbtn();

const char* ssid = "MOVISTAR-WIFI6-2920";
const char* password = "CA!19216811onwifi";
const char* target_ip = "192.168.1.69";

bool processing_press = false;
unsigned long processing_press_timer = 0;
const unsigned long processing_press_check_interval = 1100;

bool pwrbtn_pressed = false;
unsigned long pwrbtn_pressed_timer = 0;
const unsigned long pwrbtn_pressed_duration = 1500;
IPAddress target;

void setup() {
  pinMode(PWRBTN_PIN, OUTPUT);
  digitalWrite(PWRBTN_PIN, LOW);

  // TODO: implement PWRLED_PIN, (include conditionals in 'handle_ping()' for 'processing_press')
  // pinMode(PWRLED_PIN, INPUT);
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("[INFO] Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("[INFO] WiFi connected!");

  Serial.print("[INFO] Target IP set to: ");
  Serial.println(target_ip);

  server.on("/press_pwrbtn", handle_press_pwrbtn);
  server.on("/ping_server", handle_ping);
  server.on("/", handle_root);
  server.begin();
}

unsigned long info_start_time = 0;

unsigned long DELETE_THIS_TEMP_COUNTER = 0;
void loop() {
  server.handleClient();

  /*
  if (millis() - info_start_time >= 5000) {
    Serial.print("[INFO] ESP32 WIFI-NIC IP address: ");
    Serial.println(WiFi.localIP());
    Serial.print("[INFO] ESP32 WIFI-NIC MAC Address: ");
    Serial.println(WiFi.macAddress());
    info_start_time = millis();
  }
  */

  if (processing_press && (millis() - processing_press_timer >= processing_press_check_interval)) {
    // int server_on = digitalRead(PWRLED_PIN);
    // if (server_on == LOW) {
    if (DELETE_THIS_TEMP_COUNTER > 35) {
      processing_press = false;
      DELETE_THIS_TEMP_COUNTER = 0;
    }
    DELETE_THIS_TEMP_COUNTER++;
    processing_press_timer = millis();
  }

  if (pwrbtn_pressed && (millis() - pwrbtn_pressed_timer >= pwrbtn_pressed_duration)) {
    digitalWrite(PWRBTN_PIN, LOW);
    pwrbtn_pressed = false;
    Serial.println("[INFO] LED automatically turned OFF");
  }
}


void handle_root() {
  server.send(200, "text/html", webui_html);
}

void handle_ping() {
  bool success = Ping.ping(target_ip, 1);
  float avg_time = Ping.averageTime();

  if (success)
    processing_press = false;

  String response = "{";
  response += "\"ip\":\"" + String(target_ip) + "\",";
  response += "\"reachable\":" + String(success ? "true" : "false") + ",";
  if (success) {
    response += "\"avg_time\":" + String(avg_time) + ",";
  }
  response += "\"processing_press\":" + String(processing_press ? "true" : "false");
  response += "}";

  server.send(200, "application/json", response);
}

void handle_press_pwrbtn() {
  digitalWrite(PWRBTN_PIN, HIGH);
  pwrbtn_pressed = true;
  pwrbtn_pressed_timer = millis();

  String response = "{\"status\":\"success\", \"message\":\"Pressed the power button.\"}";
  server.send(200, "application/json", response);

  Serial.println("[INFO] Pressed the power button.");

  processing_press = true;
  processing_press_timer = millis();
}

