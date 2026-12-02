/*
  AI RECYCLING VISION STATION - LEDs - MIS Project 11
  Board: Arduino Uno.  3 LEDs, each through a 220 ohm resistor to GND:
     Paper  LED -> D9      Plastic LED -> D10      Metal LED -> D11
  (long LED leg -> pin, short leg -> 220 ohm resistor -> GND)

  Serial 115200 baud. The web page sends ONE letter:
     P = paper    L = plastic    M = metal    N = not sure (all LEDs off)
  Safety default: if nothing arrives for 5 seconds, all LEDs switch off.
*/
const byte LED_P = 9, LED_L = 10, LED_M = 11;
unsigned long lastMsg = 0;

void showLabel(char c) {
  digitalWrite(LED_P, c == 'P');
  digitalWrite(LED_L, c == 'L');
  digitalWrite(LED_M, c == 'M');
}

void setup() {
  pinMode(LED_P, OUTPUT); pinMode(LED_L, OUTPUT); pinMode(LED_M, OUTPUT);
  Serial.begin(115200);
  const char order[3] = {'P', 'L', 'M'};
  for (byte i = 0; i < 3; i++) { showLabel(order[i]); delay(250); }  // start-up test: each LED once
  showLabel('N');
  Serial.println(F("# READY recycling LEDs. Send P, L, M or N."));
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'P' || c == 'L' || c == 'M' || c == 'N') { showLabel(c); lastMsg = millis(); Serial.print(F("# LED ")); Serial.println(c); }
  }
  if (lastMsg && millis() - lastMsg > 5000) { showLabel('N'); lastMsg = 0; }
}
