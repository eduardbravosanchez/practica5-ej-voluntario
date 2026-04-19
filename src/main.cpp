#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <WebServer.h>

// Configuración OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Configuración Wi-Fi (Modo Punto de Acceso)
const char* ssid = "ESP32_Pulsioximetro";
const char* password = "password123";
WebServer server(80);

// Variables de salud (Simuladas para el ejercicio)
int bpm = 75;
int spo2 = 98;

// --- PAGINA WEB (HTML/CSS) ---
String getHTML() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1' charset='UTF-8'>";
  html += "<style>body{font-family:Arial; text-align:center; background:#f4f4f4;}";
  html += ".card{background:white; padding:20px; margin:20px; border-radius:15px; box-shadow: 0 4px 8px 0 rgba(0,0,0,0.2);}";
  html += "h1{color:#e74c3c;} .valor{font-size:40px; font-weight:bold; color:#2c3e50;}</style>";
  html += "<script>setInterval(function(){location.reload();}, 3000);</script>"; // Auto-refresh cada 3s
  html += "</head><body>";
  html += "<h1>Monitor de Salud S3</h1>";
  html += "<div class='card'><h2>Frecuencia Cardíaca</h2><div class='valor'>" + String(bpm) + " BPM</div></div>";
  html += "<div class='card'><h2>Oxígeno (SpO2)</h2><div class='valor'>" + String(spo2) + " %</div></div>";
  html += "</body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", getHTML());
}

void setup() {
  Serial.begin(115200);
  Wire.begin(9, 8); // SDA=9, SCL=8

  // Inicializar OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED error");
    for(;;);
  }

  // Configurar Wi-Fi
  Serial.print("Creando red Wi-Fi...");
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("IP del servidor: ");
  Serial.println(IP);

  server.on("/", handleRoot);
  server.begin();

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  server.handleClient(); // Gestionar peticiones web

  // Simular variación de datos
  bpm = 70 + (millis() / 1000) % 20; 
  spo2 = 95 + (millis() / 5000) % 5;

  // Actualizar OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("MONITOR WIFI ACTIVO");
  display.println("Conecta a: ESP32_Pulsioximetro");
  
  display.drawLine(0, 18, 128, 18, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 25);
  display.print("BPM: "); display.println(bpm);
  display.setCursor(0, 45);
  display.print("SpO2: "); display.print(spo2); display.println("%");

  display.display();
  delay(100);
}