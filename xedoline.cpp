int s1 = 13;
int s2 = 12;
int s3 = 14;
int s4 = 27;
int s5 = 26;
int IN1 = 19;
int IN2 = 18;
int IN3 = 5;
int IN4 = 17;

int pwmA = 0;
int pwmB = 1;
int freq = 1000;
int resolution = 8;

float Kp = 25;
float Ki = 0;
float Kd = 15;

float error = 0, lastError = 0;
float P, I, D, PIDvalue;
int baseSpeed = 120;
int leftSpeed, rightSpeed;

void setup() {
  pinMode(s1, INPUT);
  pinMode(s2, INPUT);
  pinMode(s3, INPUT);
  pinMode(s4, INPUT);
  pinMode(s5, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  ledcSetup(pwmA, freq, resolution);
  ledcSetup(pwmB, freq, resolution);
  ledcAttachPin(IN1, pwmA);
  ledcAttachPin(IN3, pwmB);

  Serial.begin(9600);
}

void loop() {
  readLine();
  calculatePID();
  motorControl();
}

void readLine() {
  int S1 = digitalRead(s1);
  int S2 = digitalRead(s2);
  int S3 = digitalRead(s3);
  int S4 = digitalRead(s4);
  int S5 = digitalRead(s5);

  if (S1==0) error = -2;
  else if (S2==0) error = -1;
  else if (S3==0) error = 0;
  else if (S4==0) error = 1;
  else if (S5==0) error = 2;
}

void calculatePID() {
  P = error;
  I = I + error;
  D = error - lastError;

  PIDvalue = (Kp * P) + (Ki * I) + (Kd * D);
  lastError = error;
}

void motorControl() {
  leftSpeed  = baseSpeed - PIDvalue;
  rightSpeed = baseSpeed + PIDvalue;

  leftSpeed = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);

  digitalWrite(IN2, LOW);
  ledcWrite(pwmA, leftSpeed);

  digitalWrite(IN4, LOW);
  ledcWrite(pwmB, rightSpeed);
}