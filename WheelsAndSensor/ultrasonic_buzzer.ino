#define TRIG_PIN 9
#define ECHO_PIN 10
#define BUZZER_PIN 7

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  Serial.begin(9600);
}

void loop() {
  long duration;
  float distance;

  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  duration = pulseIn(ECHO_PIN, HIGH);

  // Convert to distance (cm)
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  // Condition: buzzer ON only between 25–30 cm
  if (distance >= 25 && distance <= 30) {
    digitalWrite(BUZZER_PIN, HIGH); // ON
  } else {
    digitalWrite(BUZZER_PIN, LOW);  // OFF
  }

  delay(200);
}