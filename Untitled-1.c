// ---------------- IR SENSOR PINS ----------------
#define IR_L1 4     // Left Front
#define IR_L2 3     // Left Back
#define IR_R1 11    // Right Front
#define IR_R2 12    // Right Back

// ---------------- MOTOR DRIVER PINS -------------
#define ENA 6   // Right motor PWM
#define IN3 7
#define IN4 8

#define ENB 5   // Left motor PWM
#define IN1 9
#define IN2 10

// ---------------- PID CONSTANTS -----------------
float Kp = 25;      // Proportional gain
float Ki = 0;       // Integral gain (keep 0 initially)
float Kd = 15;      // Derivative gain

// Base speed (battery 9V → keep moderate)
int baseSpeed = 150;

float error = 0, prevError = 0;
float integral = 0;
float derivative = 0;

void setup() {
  pinMode(IR_L1, INPUT);
  pinMode(IR_L2, INPUT);
  pinMode(IR_R1, INPUT);
  pinMode(IR_R2, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

// --------------------------------------------------
//                READ SENSORS
// --------------------------------------------------
int getError() {

  int L1 = digitalRead(IR_L1);
  int L2 = digitalRead(IR_L2);
  int R1 = digitalRead(IR_R1);
  int R2 = digitalRead(IR_R2);

  // Sensor weights (line = 0, white = 1)
  // More weight to front sensors
  int value = (-3)*L1 + (-1)*L2 + (3)*R1 + (1)*R2;

  return value;
}

// --------------------------------------------------
//                MOTOR CONTROL
// --------------------------------------------------
void setMotors(int left, int right) {

  // Direction → always forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // Limit PWM between 0–255
  left = constrain(left, 0, 255);
  right = constrain(right, 0, 255);

  analogWrite(ENB, left);
  analogWrite(ENA, right);
}

// --------------------------------------------------
//                    MAIN LOOP
// --------------------------------------------------
void loop() {

  error = getError();

  integral += error;
  derivative = error - prevError;

  float correction = Kp * error + Ki * integral + Kd * derivative;

  int leftSpeed = baseSpeed - correction;
  int rightSpeed = baseSpeed + correction;

  setMotors(leftSpeed, rightSpeed);

  prevError = error;
}