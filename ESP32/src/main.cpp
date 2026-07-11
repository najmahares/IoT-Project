#include <WiFi.h>
#include <WebServer.h>
WebServer najmaServer(80);

const char*SSID= "ANITAB LAB";
const char*Pass="Akirachix@2011";

String page(){
return "<!DOCTYPE html>"
"<html lang='en'>"
"<head>"
"<meta charset='UTF-8'>"
"<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
"<title>Configure your network</title>"
"</head>"

"<style>"
"h2 {"
"color:#1565c0;"
"font-family: 'Helvetica Neue', Arial, sans-serif;"
"}"
"body {"
"color:#1565c0;"
"font-family: 'Helvetica Neue', Arial, sans-serif;"
"background-color:#bbdefb;"
"}"
"</style>"

"<body>"
"<header>"
"<a href= '/on'>On</a>"
"<h2>Welcome to The World of Wifi</h2>"
"<p>Instant connectivity at the touch of your fingertips.</p>"
"</header>"
"<article>"
"<form>"
"<label for ='username'> Username:</label>"
"<input type='text' id='username' name='username' placeholder='Enter your name'>"
"<label for ='email'> Email:</label>"
"<input type='email' id='email' name='email' placeholder='you@example.com'>"
"<br>"
"<button type ='submit'>Sign up</button>"
"</form>"
"</article>"
"</body>"
"</html>";

}

void handleRoot(){
najmaServer.send(200, "text/html", page());
}

void handleMe(){
digitalWrite (2, HIGH);
najmaServer.sendHeader("location", "/");
najmaServer.send(303);
}

void setup() {
Serial.begin(115200);
WiFi.mode(WIFI_STA);
WiFi.begin(SSID, Pass);
pinMode (2, OUTPUT);

while(
WiFi.status ()
!= WL_CONNECTED
){
Serial.println("connecting");
delay(1000);
}
Serial.println("connected");
Serial.print(WiFi.localIP());

najmaServer.on("/", handleRoot);
najmaServer.begin();

najmaServer.on("/on",handleMe);

}

void loop() {
najmaServer.handleClient();
}