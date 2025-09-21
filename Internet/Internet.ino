#include <WiFi.h>

const char* ssid = "paco";
const char* password = "987654321";

void setup() {
  Serial.begin(115200);
  delay(1000);

  bool encontrado = false;
  while (!encontrado) {
    Serial.println("Escaneando redes...");
    int n = WiFi.scanNetworks();
    for (int i = 0; i < n; i++) {
      String nombre = WiFi.SSID(i);
      int rssi = WiFi.RSSI(i);
      Serial.printf("%d: %s (RSSI %d)\n", i+1, nombre.c_str(), rssi);
      if (nombre == ssid) {
        encontrado = true;
      }
    }
    if (!encontrado) {
      Serial.println("⚠️ No se encontró la red 'paco', reintentando en 3s...");
      delay(3000);
    }
  }

  Serial.println("✅ Red encontrada. Conectando...");
  WiFi.begin(ssid, password);

  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 20) {
    delay(1000);
    Serial.print(".");
    intentos++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ Conectado correctamente!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n❌ No se pudo conectar.");
  }
}

void loop() {}
