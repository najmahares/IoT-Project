#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"

WebServer myServ(80);

const char* SSID = SECRET_SSID;
const char* pass = SECRET_PASS;

int interval = 1000; 

String page() {
  String webPage = "";
  webPage += R"raw(
<!DOCTYPE html>
<html lang='en'>
<head>
    <meta charset='UTF-8'>
    <meta name='viewport' content='width=device-width, initial-scale=1.0'>
    <title>Network Setup Interface</title>
    <style>
        body {
            color: #1565c0;
            font-family: 'Helvetica Neue', Arial, sans-serif;
            background-color: #bbdefb;
            text-align: center;
            padding: 20px;
        }
        .box {
            background: white;
            padding: 20px;
            margin: 15px auto;
            max-width: 450px;
            border-radius: 8px;
            
        }
        button {
            background: #1565c0;
            color: white;
            border: none;
            padding: 10px 15px;
            border-radius: 4px;
            cursor: pointer;
        }
    </style>
</head>
<body>
    <h2>ESP32 Dashboard</h2>
    <a href='/on'><button>Toggle LED</button></a>
    
    <div class='box'>
        <h3> Available Networks</h3>
        <form action='/scan' method='POST'>
            <button type='submit'>Scan</button>
        </form>
        <br>
  )raw";
  int networkCount = WiFi.scanComplete();
  
  if (networkCount == 0) {
    webPage += "<p>No active wifi found.</p>";
  } else if (networkCount == -1) {
    webPage += "<p>Ready to scan...</p>";
  } else {
    for (int i = 0; i < networkCount; ++i) {
      webPage += "<p>" + String(i + 1) + ". <strong>" + WiFi.SSID(i) + "</strong> (" + String(WiFi.RSSI(i)) + " dBm) ";
      webPage += "<form action='/connect' method='POST' style='display:inline;'>";
      webPage += "<input type='hidden' name='target' value='" + WiFi.SSID(i) + "'>";
      webPage += "<input type='text' name='wifi_pass' placeholder='Enter WiFi Password' style='margin-right:5px; padding:3px;'>";
      webPage += "<button type='submit' style='background:#43a047; padding:4px 8px;'>Join</button>";
      webPage += "</form></p>";
    }
  }

  
  
  webPage += R"raw(
    </div>

    <div class='box'>
        <h3>Adjust the time</h3>
  )raw";
  
  webPage += "<p>Speed: " + String(interval) + " ms</p>";
  
  webPage += R"raw(
        <form action='/delay' method='POST'>
            <label for='delay'>Enter Milliseconds: </label><br><br>
            <input type='number' name='delay' placeholder='e.g. 500' required><br><br>
            <button type='submit'>Save</button>
        </form>
    </div>
</body>
</html>
  )raw";

  return webPage;
}


void handleRoot() {
  myServ.send(200, "text/html", page());
}

void handleMe() {
  digitalWrite(2, !digitalRead(2)); 
  myServ.sendHeader("Location", "/");
  myServ.send(303);
}

void handleScan() {
  WiFi.scanNetworks(true); 
  myServ.sendHeader("Location", "/");
  myServ.send(303);
}

void handleDelay() {
  if (myServ.hasArg("delay")) {
    interval = myServ.arg("delay").toInt();
  }
  myServ.sendHeader("Location", "/");
  myServ.send(303);
}

void handleConnection() {
  
  if (myServ.hasArg("target") && myServ.hasArg("wifi_pass")) {
    String chosenSSID = myServ.arg("target");
    String typedPassword = myServ.arg("wifi_pass"); // Grab the typed password
    
    Serial.println("Connecting to: " + chosenSSID + " using password: " + typedPassword);
    myServ.send(200, "text/html", "<h3>Connecting to " + chosenSSID + "... Please monitor serial view.</h3>");
    delay(2000);
    
    WiFi.disconnect();
    WiFi.begin(chosenSSID.c_str(), typedPassword.c_str()); 
  } else {
    myServ.sendHeader("Location", "/");
    myServ.send(303);
  }
}


void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, pass);
  pinMode(2, OUTPUT);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting...");
    delay(1000);
  }
  Serial.println("Success!");
  Serial.print(WiFi.localIP());

  myServ.on("/", handleRoot);
  myServ.on("/on", handleMe);
  myServ.on("/scan", HTTP_POST, handleScan);
  myServ.on("/set-delay", HTTP_POST, handleDelay);
  myServ.on("/connect-target", HTTP_POST, handleConnection);
  myServ.begin();
}

void loop() {
  myServ.handleClient();

  static unsigned long previousTime = 0;
  if (millis() - previousTime >= (unsigned long)interval) {
    previousTime = millis();
    digitalWrite(2, !digitalRead(2));
  }
}
