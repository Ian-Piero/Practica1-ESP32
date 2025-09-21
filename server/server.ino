#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "paco";
const char* pass = "987654321";
WebServer server(80);

void handleRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html lang="es">
  <head>
    <meta charset="UTF-8">
    <title>ESP32 WebServer</title>
    <style>
      body {
        background: linear-gradient(135deg, #74ebd5 0%, #ACB6E5 100%);
        font-family: Arial, sans-serif;
        text-align: center;
        color: #333;
        margin: 0;
        padding: 0;
      }
      header {
        background: #333;
        color: #fff;
        padding: 20px;
        font-size: 24px;
        font-weight: bold;
      }
      main {
        margin-top: 50px;
      }
      .card {
        background: #fff;
        border-radius: 12px;
        box-shadow: 0 4px 8px rgba(0,0,0,0.2);
        display: inline-block;
        padding: 30px;
        max-width: 400px;
      }
      .card h1 {
        margin: 0;
        color: #2c3e50;
      }
      .card p {
        font-size: 18px;
        margin: 10px 0;
      }
      footer {
        margin-top: 50px;
        background: #222;
        color: #bbb;
        padding: 15px;
        font-size: 14px;
      }
    </style>
  </head>
  <body>
    <header>Servidor Web ESP32</header>
    <main>
      <div class="card">
        <h1>👋 Hola!</h1>
        <p>Soy <strong>Ian Piero Yana Cuno</strong></p>
        <p>Código: <strong>200865</strong></p>
        <p>Esta página es servida desde mi ESP32 🚀</p>
      </div>
    </main>
    <footer>
      &copy; 2025 Proyecto ESP32 - Todos los derechos reservados
    </footer>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, pass);

  Serial.print("Conectando a WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado a la red WiFi!");
  Serial.print("IP del ESP32: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
}
