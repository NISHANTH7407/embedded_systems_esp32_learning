#include <WiFi.h>
#include <WebServer.h>

// Replace with your hotspot name and password
const char* ssid = "Nishanth";
const char* password = "mnpr7407";

#define TRIG_PIN 5
#define ECHO_PIN 18

WebServer server(80);

float getDistance() {
  // Fake value for testing
  return 25.5;
}

void handleRoot() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 Distance</title>
<style>
body{
  font-family: Arial;
  text-align: center;
  margin-top: 50px;
}
#distance{
  font-size: 50px;
  color: blue;
}
</style>
</head>
<body>

<h1>Ultrasonic Distance</h1>

<div id="distance">Loading...</div>

<script>
setInterval(() => {
  fetch('/distance')
  .then(response => response.text())
  .then(data => {
    document.getElementById("distance").innerHTML = data + " cm";
  });
}, 500);
</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}

void handleDistance() {
  float d = getDistance();
  server.send(200, "text/plain", String(d, 1));
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 Started");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.print("Connecting to WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/distance", handleDistance);

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}

// #include <Arduino.h>

// void setup() {
//   Serial.begin(115200);
//   delay(2000);

//   Serial.println();
//   Serial.println("ESP32 is alive!");
// }

// void loop() {
//   Serial.println("Hello");
//   delay(1000);
// }