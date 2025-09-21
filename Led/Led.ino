// Prueba de varios pines para identificar LED integrado o usar externo
int pins[] = {2, 4, 5, 12, 13, 14, 15, 21, 22, 23, 25, 26, 27, 32, 33};
int np = sizeof(pins)/sizeof(pins[0]);

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("Scan pines: empezando...");
  for (int i=0;i<np;i++) pinMode(pins[i], OUTPUT);
}

void loop() {
  for (int i=0;i<np;i++){
    int p = pins[i];
    Serial.printf("Toggle pin %d\n", p);
    digitalWrite(p, HIGH);
    delay(300);
    digitalWrite(p, LOW);
    delay(100);
  }
  Serial.println("---- ciclo completo ----");
  delay(500);
}
