#define LDR_PIN       34
#define PIR_PIN       27
#define ROOM_LED      25
#define SECURITY_LED  26
#define BUZZER        14

#define DARK_THRESHOLD 2000

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(ROOM_LED, OUTPUT);
  pinMode(SECURITY_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.println("Smart Room Light System Started!");
}

void loop() {
  int lightValue = analogRead(LDR_PIN);
  int motion = digitalRead(PIR_PIN);

  // In this Wokwi LDR setup, readings above the threshold represent darkness.
  bool isDark = (lightValue > DARK_THRESHOLD);

  // Automatic room lighting: ON only when it is dark and motion is detected.
  if (isDark && motion == HIGH) {
    digitalWrite(ROOM_LED, HIGH);
  } else {
    digitalWrite(ROOM_LED, LOW);
  }

  // Security alert: active whenever motion is detected, regardless of brightness.
  if (motion == HIGH) {
    digitalWrite(SECURITY_LED, HIGH);
    tone(BUZZER, 1000);
  } else {
    digitalWrite(SECURITY_LED, LOW);
    noTone(BUZZER);
  }

  Serial.print("Light Value: ");
  Serial.print(lightValue);
  Serial.print(" | Motion: ");
  Serial.print(motion);
  Serial.print(" | Room: ");
  Serial.println((isDark && motion == HIGH) ? "ON" : "OFF");

  delay(200);
}
