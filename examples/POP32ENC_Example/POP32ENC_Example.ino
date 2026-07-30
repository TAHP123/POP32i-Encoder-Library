#include <POP32ENC.h>

void setup() {
  Serial.begin(115200);

  // Initialize encoders (use logical index 0-8, 22, or 23)
  encoder(0);   // PA0
  encoder(1);   // PA1
  encoder(22);  // digital pin 22
}

void loop() {
  Serial.print("Enc0: ");
  Serial.print(readEnc(0));
  Serial.print("  Enc1: ");
  Serial.print(readEnc(1));
  Serial.print("  Enc22: ");
  Serial.println(readEnc(22));

  delay(200);
}
