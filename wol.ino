/* ESP32 WIFI-NIC MAC: 08:B6:1F:B8:9A:A8 */

#include <WiFi.h>
#include <WebServer.h>
#include <ESPping.h>
#include <webui.h>

#define PWRBTN_PIN 4
// #define PWRLED_PIN 7

WebServer server(80);
void handle_root();
void handle_query();
void handle_pwrbtn();

const char* ssid = "MOVISTAR-WIFI6-2920";
const char* password = "CA!19216811onwifi";
const char* target_ip = "192.168.1.69";

String debug;

/// Variables
bool server_was_on = false;

bool processing_press = false;
unsigned long processing_press_timer = 0;
const unsigned long processing_press_check_interval = 1500;

bool pwrbtn_pressed = false;
unsigned long pwrbtn_pressed_timer = 0;
const unsigned long pwrbtn_pressed_duration = 1500;

/// Entry points
void setup() {
  // pinMode(PWRLED_PIN, INPUT);
  pinMode(PWRBTN_PIN, OUTPUT);
  digitalWrite(PWRBTN_PIN, LOW);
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

  server.on("/", handle_root);
  server.on("/query_server", handle_query);
  server.on("/press_pwrbtn", handle_pwrbtn);
  server.begin();

  // substract check interval to execute check in loop() immediately
  processing_press = true;
  processing_press_timer = millis() - processing_press_check_interval;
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
    // if (digitalRead(PWRLED_PIN) == LOW) {
    if (DELETE_THIS_TEMP_COUNTER > 30) {
      processing_press = false;
      server_was_on = false;
      debug = "timer up (pwrled off); " + String(server_was_on);
      DELETE_THIS_TEMP_COUNTER = 0;
    } else if (Ping.ping(target_ip, 1)) {
      processing_press = false;
      server_was_on = true;
      debug = "ping successful; " + String(server_was_on);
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

/// Functions
void handle_root() {
  server.send(200, "text/html", webui_html);
}

void handle_query() {
  String status;

  if (processing_press) {
    status = (server_was_on) ? "turning-off" : "turning-on";
  } else {
    status = (server_was_on) ? "on" : "off";
  }

  String response = "{";
  response += "\"ip\":\"" + String(target_ip) + "\",";
  response += "\"debug\":\"" + debug + "\",";
  response += "\"status\":\"" + status + "\"";
  response += "}";

  server.send(200, "application/json", response);
}

void handle_pwrbtn() {
  digitalWrite(PWRBTN_PIN, HIGH);
  pwrbtn_pressed = true;
  pwrbtn_pressed_timer = millis();

  //[ Add duration so that processing test executes roughly after pwrbtn finished being pressed
  processing_press = true;
  processing_press_timer = pwrbtn_pressed_timer + pwrbtn_pressed_duration + 1;
  //]

  String response = "{\"status\":\"success\", \"message\":\"Pressed the power button.\"}";
  server.send(200, "application/json", response);

  Serial.println("[INFO] Pressed the power button.");
}

