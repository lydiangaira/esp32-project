#include <WiFi.h>
#include <WebServer.h>

WebServer myServer(80); 
const char * SSID = "ANITAB LAB";
const char * pass = "Akirachix@2011";
const int ledpin = 2;

String page(){
  return
  "<!DOCTYPE html>"
  "<html lang='en'>" 
  "<head>"
  "<meta charset='UTF-8'>"
  "<title> Mavazi Hub </title>"
  "<style>"
  "body {"
            "font-family: sans-serif;"
            "background-color: #f7f9fa;"
            "color: #2d3748;"
            "margin: 0;"
            "padding: 40px 20px;"
        "}"
        ".dashboard {"
            "display: flex;"
            "flex-direction: column;"
            "gap: 20px;"
            "max-width: 500px;"
            "margin: 0 auto;"
        "}"
        ".card1, .card2, .card3 {"
            "padding: 24px;"
            "border-radius: 12px;"
            "box-shadow: 0 2px 8px rgba(0,0,0,0.04);"
        "}"
        ".card1 {"
            "background-color: #fee2e2;" 
        "}"
        ".card2 {"
            "background-color: #e0f2fe;" 
        "}"
        ".card3 {"
            "background-color: #fef08a;" 
        "}"
        "h2 {"
            "margin: 0 0 8px 0;"
            "font-size: 1.4rem;"
        "}"
        "p {"
            "margin: 0;"
            "opacity: 0.8;"
        "}"
    "</style>"
"</head>"
"<body>"
    "<div class='dashboard'>"
        "<div class='card1'>"
            "<h2>Ladies' Section</h2>"
            "<p>Specially curated for you<span class='status'></span></p>"
        "</div>"
        
        "<div class='card2'>"
            "<h2>Men's Section</h2>"
            "<p>Look good, feel good!</p>"
        "</div>"
        
        "<div class='card3'>"
            "<h2>Kids' Section</h2>"
            "<p>Makes your kids look chic and classy</p>"
        "</div>"
    "</div>"
"</body>"
"</html>";
}

void handleRoot (){
  myServer.send(200, "text/html", page());
}

void handleMe (){
  digitalWrite(ledpin, HIGH);
  myServer.sendHeader("Location", "/"); 
  myServer.send(303, "text/plain", "");  
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, pass);
  pinMode(ledpin, OUTPUT); 

  while(WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(1000);
  }
  Serial.println("\nConnected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  myServer.on("/", handleRoot);  
  myServer.on("/me", handleMe);   
  
  myServer.begin();
}

void loop() {
  myServer.handleClient();
}
