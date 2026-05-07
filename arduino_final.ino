// -------- Pin assignments --------
#define TRIG1 22
#define ECHO1 23
#define MOTOR1 2   // PWM pin

#define TRIG2 24
#define ECHO2 25
#define MOTOR2 3   // PWM pin

#define TRIG3 26
#define ECHO3 27
#define MOTOR3 4   // PWM pin

#define TRIG4 28
#define ECHO4 29
#define MOTOR4 5   // PWM pin

#define TRIG5 30
#define ECHO5 31
#define MOTOR5 6   // PWM pin

#define TRIG6 32
#define ECHO6 33
#define MOTOR6 7   // PWM pin

// -------- Distance settings --------
const float STOP_TOO_CLOSE_CM = 2.0;     // closer than 2 cm = motor off
const float LEVEL3_MAX_CM = 30.48;       // within 1 foot
const float LEVEL2_MAX_CM = 91.44;       // 1 to 3 feet
const float LEVEL1_MAX_CM = 152.4;       // 3 to 5 feet

// -------- PWM vibration levels --------
const int LEVEL1_PWM = 80;    // weak vibration
const int LEVEL2_PWM = 160;   // medium vibration
const int LEVEL3_PWM = 255;   // strongest vibration

void setup() {
  Serial.begin(9600);

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(MOTOR1, OUTPUT);

  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);
  pinMode(MOTOR2, OUTPUT);

  pinMode(TRIG3, OUTPUT);
  pinMode(ECHO3, INPUT);
  pinMode(MOTOR3, OUTPUT);

  pinMode(TRIG4, OUTPUT);
  pinMode(ECHO4, INPUT);
  pinMode(MOTOR4, OUTPUT);

  pinMode(TRIG5, OUTPUT);
  pinMode(ECHO5, INPUT);
  pinMode(MOTOR5, OUTPUT);

  pinMode(TRIG6, OUTPUT);
  pinMode(ECHO6, INPUT);
  pinMode(MOTOR6, OUTPUT);
}

// -------- Read one ultrasonic sensor --------
float getDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 20000);

  if (duration == 0) {
    return -1;   // no echo detected
  }

  float distance = duration * 0.0343 / 2.0;
  return distance;
}

// -------- Convert distance to one of three vibration levels --------
int getMotorPWM(float distance) {
  if (distance < 0) {
    return 0;   // no object detected
  }

  if (distance < STOP_TOO_CLOSE_CM) {
    return 0;   // too close, stop vibrating
  }

  if (distance <= LEVEL3_MAX_CM) {
    return LEVEL3_PWM;   // within 1 ft
  }

  if (distance <= LEVEL2_MAX_CM) {
    return LEVEL2_PWM;   // 1 to 3 ft
  }

  if (distance <= LEVEL1_MAX_CM) {
    return LEVEL1_PWM;   // 3 to 5 ft
  }

  return 0;   // farther than 5 ft
}

// -------- Handle one sensor and one motor --------
void handleSensorMotor(int trigPin, int echoPin, int motorPin) {
  float distance = getDistanceCM(trigPin, echoPin);
  int pwmValue = getMotorPWM(distance);

  analogWrite(motorPin, pwmValue);

  Serial.print("Sensor on TRIG ");
  Serial.print(trigPin);
  Serial.print(": ");

  if (distance < 0) {
    Serial.print("No object");
  } else {
    Serial.print(distance);
    Serial.print(" cm");
  }

  Serial.print(" | Motor PWM: ");
  Serial.println(pwmValue);
}

void loop() {
  handleSensorMotor(TRIG1, ECHO1, MOTOR1);
  delay(30);

  handleSensorMotor(TRIG2, ECHO2, MOTOR2);
  delay(30);

  handleSensorMotor(TRIG3, ECHO3, MOTOR3);
  delay(30);

  handleSensorMotor(TRIG4, ECHO4, MOTOR4);
  delay(30);

  handleSensorMotor(TRIG5, ECHO5, MOTOR5);
  delay(30);

  handleSensorMotor(TRIG6, ECHO6, MOTOR6);
  delay(30);

  Serial.println("-------------------");
  delay(100);
}