const int xPin = 34;
const int yPin = 35;

// LEDs
const int UP = 25;
const int DOWN = 26;
const int LEFT = 27;
const int RIGHT = 14;

void setup() {
  Serial.begin(115200);

  ledcAttach(UP, 5000, 8);
  ledcAttach(DOWN, 5000, 8);
  ledcAttach(LEFT, 5000, 8);
  ledcAttach(RIGHT, 5000, 8);
}

void loop() {

  int x = analogRead(xPin);
  int y = analogRead(yPin);

  int center = 2048;
  int deadzone = 300;

  int upVal = 0;
  int downVal = 0;
  int leftVal = 0;
  int rightVal = 0;

// Y axis (inverted)
if (y < center - deadzone) {
  upVal = map(y, center - deadzone, 0, 0, 255);
}

if (y > center + deadzone) {
  downVal = map(y, center + deadzone, 4095, 0, 255);
}

  // X axis
  if (x > center + deadzone) {
    rightVal = map(x, center + deadzone, 4095, 0, 255);
  }

  if (x < center - deadzone) {
    leftVal = map(x, center - deadzone, 0, 0, 255);
  }

  upVal = constrain(upVal, 0, 255);
  downVal = constrain(downVal, 0, 255);
  leftVal = constrain(leftVal, 0, 255);
  rightVal = constrain(rightVal, 0, 255);

  ledcWrite(UP, upVal);
  ledcWrite(DOWN, downVal);
  ledcWrite(LEFT, leftVal);
  ledcWrite(RIGHT, rightVal);

  Serial.printf("X:%d Y:%d\n", x, y);

  delay(20);
}