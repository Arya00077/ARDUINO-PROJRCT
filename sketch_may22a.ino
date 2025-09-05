// Motor pins
#define ENA 3
#define IN1 9
#define IN2 10
#define IN3 5
#define IN4 6
#define ENB 11

// Ultrasonic
#define trigPin 7
#define echoPin 8

// IR Sensors
#define IR_L A0
#define IR_C A1
#define IR_R A2

long distance;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(IR_L, INPUT);
  pinMode(IR_C, INPUT);
  pinMode(IR_R, INPUT);

  Serial.begin(9600);
}

void loop() {
  distance = getDistance();

  if (distance < 15) {
    stopMotors();
    delay(200);
    turnRight();  // avoid obstacle
    delay(400);
  } else {
    followLine();
  }
}

// Line following logic
void followLine() {
  int left = digitalRead(IR_L);
  int center = digitalRead(IR_C);
  int right = digitalRead(IR_R);

  if (center == LOW && left == HIGH && right == HIGH) {
    forward();
  } else if (left == LOW && center == HIGH) {
    turnLeft();
  } else if (right == LOW && center == HIGH) {
    turnRight();
  } else {
    stopMotors();
  }
}

// Motor control
void forward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

void turnLeft() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// Distance measurement
long getDistance() {
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2; // in cm
}
