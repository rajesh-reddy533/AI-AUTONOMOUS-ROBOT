// ================= LEFT DRIVER =================
#define L_IN1 2
#define L_IN2 3
#define L_IN3 4
#define L_IN4 7
#define L_ENA 5   // PWM
#define L_ENB 6   // PWM

// ================= RIGHT DRIVER =================
#define R_IN1 8
#define R_IN2 9
#define R_IN3 10
#define R_IN4 11
#define R_ENA 9   // PWM
#define R_ENB 10  // PWM

int speed_val = 180; // speed (0–255)

// ================= SETUP =================
void setup() {
  pinMode(L_IN1, OUTPUT);
  pinMode(L_IN2, OUTPUT);
  pinMode(L_IN3, OUTPUT);
  pinMode(L_IN4, OUTPUT);

  pinMode(R_IN1, OUTPUT);
  pinMode(R_IN2, OUTPUT);
  pinMode(R_IN3, OUTPUT);
  pinMode(R_IN4, OUTPUT);

  pinMode(L_ENA, OUTPUT);
  pinMode(L_ENB, OUTPUT);
  pinMode(R_ENA, OUTPUT);
  pinMode(R_ENB, OUTPUT);
}

// ================= FUNCTIONS =================

// FORWARD
void forward() {
  analogWrite(L_ENA, speed_val);
  analogWrite(L_ENB, speed_val);
  analogWrite(R_ENA, speed_val);
  analogWrite(R_ENB, speed_val);

  digitalWrite(L_IN1, HIGH); digitalWrite(L_IN2, LOW);
  digitalWrite(L_IN3, HIGH); digitalWrite(L_IN4, LOW);

  digitalWrite(R_IN1, HIGH); digitalWrite(R_IN2, LOW);
  digitalWrite(R_IN3, HIGH); digitalWrite(R_IN4, LOW);
}

// BACKWARD
void backward() {
  analogWrite(L_ENA, speed_val);
  analogWrite(L_ENB, speed_val);
  analogWrite(R_ENA, speed_val);
  analogWrite(R_ENB, speed_val);

  digitalWrite(L_IN1, LOW); digitalWrite(L_IN2, HIGH);
  digitalWrite(L_IN3, LOW); digitalWrite(L_IN4, HIGH);

  digitalWrite(R_IN1, LOW); digitalWrite(R_IN2, HIGH);
  digitalWrite(R_IN3, LOW); digitalWrite(R_IN4, HIGH);
}

// LEFT
void left() {
  // LEFT stop
  digitalWrite(L_IN1, LOW); digitalWrite(L_IN2, LOW);
  digitalWrite(L_IN3, LOW); digitalWrite(L_IN4, LOW);

  // RIGHT forward
  digitalWrite(R_IN1, HIGH); digitalWrite(R_IN2, LOW);
  digitalWrite(R_IN3, HIGH); digitalWrite(R_IN4, LOW);
}

// RIGHT
void right() {
  // LEFT forward
  digitalWrite(L_IN1, HIGH); digitalWrite(L_IN2, LOW);
  digitalWrite(L_IN3, HIGH); digitalWrite(L_IN4, LOW);

  // RIGHT stop
  digitalWrite(R_IN1, LOW); digitalWrite(R_IN2, LOW);
  digitalWrite(R_IN3, LOW); digitalWrite(R_IN4, LOW);
}

// STOP
void stop_bot() {
  digitalWrite(L_IN1, LOW); digitalWrite(L_IN2, LOW);
  digitalWrite(L_IN3, LOW); digitalWrite(L_IN4, LOW);

  digitalWrite(R_IN1, LOW); digitalWrite(R_IN2, LOW);
  digitalWrite(R_IN3, LOW); digitalWrite(R_IN4, LOW);
}

// ================= LOOP =================

void loop() {
  forward();
  delay(3000);

  left();
  delay(2000);

  right();
  delay(2000);

  backward();
  delay(3000);

  stop_bot();
  delay(3000);
}