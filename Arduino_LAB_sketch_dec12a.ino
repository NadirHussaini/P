void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // Start with LED off (active-low)
}

void loop() {
  digitalWrite(LED_BUILTIN, LOW); // Turn built-in green LED ON
  delay(1000);
  digitalWrite(LED_BUILTIN, HIGH); // Turn built-in green LED OFF
  delay(1000);
}
