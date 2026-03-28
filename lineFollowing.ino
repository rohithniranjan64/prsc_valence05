#define LEFT_IN1 8
#define LEFT_IN2 9
#define RIGHT_IN1 10
#define RIGHT_IN2 11

#define LEFT_PWM 5
#define RIGHT_PWM 6
#define TRIG_PIN 2
#define ECHO_PIN 3
int irPins[5] = {A0, A1, A2, A3, A4};
int irValues[5];
float kp = 20;
float ki = 0;
float kd = 15;

int prevError = 0;
int baseSpeed = 120;
int maxSpeed = 200;

long duration;
int distance;
void setup() {
  for (int i = 0; i < 5; i++) {
    pinMode(irPins[i], INPUT);
  }
  pinMode(LEFT_IN1, OUTPUT);
  pinMode(LEFT_IN2, OUTPUT);
  pinMode(RIGHT_IN1, OUTPUT);
  pinMode(RIGHT_IN2, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(9600);
}
void loop() {
  distance = measureDistance();

  if (distance > 0 && distance < 15) {
    stopRobot();
    return;
  }
  int linePos = getLinePosition();
  int error = linePos - 2000;

  int P = error;

  static int I = 0;
  I += error;

  int D = error - prevError;

  int correction = (kp * P) + (ki * I) + (kd * D);

  int leftSpeed = baseSpeed + correction;
  int rightSpeed = baseSpeed - correction;

  leftSpeed = constrain(leftSpeed, 0, maxSpeed);
  rightSpeed = constrain(rightSpeed, 0, maxSpeed);

  moveRobot(leftSpeed, rightSpeed);

  prevError = error;
}
int measureDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);

  int dist = duration * 0.034 / 2;
  return dist;
}

int getLinePosition() {

  long weightedSum = 0;
  int total = 0;

  for (int i = 0; i < 5; i++) {

    irValues[i] = analogRead(irPins[i]);

    int mappedValue = map(irValues[i], 0, 1023, 0, 1000);

    weightedSum += (long)mappedValue * (i * 1000);
    total += mappedValue;
  }

  if (total == 0) return 2000;

  return weightedSum / total;
}
void moveRobot(int leftSpeed, int rightSpeed) {
  digitalWrite(LEFT_IN1, HIGH);
  digitalWrite(LEFT_IN2, LOW);
  analogWrite(LEFT_PWM, leftSpeed);
  digitalWrite(RIGHT_IN1, HIGH);
  digitalWrite(RIGHT_IN2, LOW);
  analogWrite(RIGHT_PWM, rightSpeed);
}
void stopRobot() {
  analogWrite(LEFT_PWM, 0);
  analogWrite(RIGHT_PWM, 0);
}
