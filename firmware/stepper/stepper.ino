// VREF = 0.96V
// Nema Wires - Red + Blue and Green + Black
// X Motor - Left
// Y Motor - Right

// X motor (left)
const int xStepPin = 2;
const int xDirPin = 5;

// Y motor (right)
const int yStepPin = 3;
const int yDirPin = 6;

// settings
const long microsteps = 4;  // one jumper on M1 = 4; all three = 16
const long rpm = 60;        // slow, to keep the movement small
const long moveSeconds = 4;

// swap both values (LOW <-> HIGH) if it goes up first instead of down
const int xDown = LOW;
const int yDown = HIGH;

const long stepsPerMove = 200L * microsteps * rpm * moveSeconds / 60;
const unsigned int halfPeriod = 60000000L / (200L * microsteps * rpm * 2);

void moveBoth(int xDir, int yDir) {
  digitalWrite(xDirPin, xDir);
  digitalWrite(yDirPin, yDir);
  delay(5);

  for (long i = 0; i < stepsPerMove; i++) {
    digitalWrite(xStepPin, HIGH);
    digitalWrite(yStepPin, HIGH);
    delayMicroseconds(halfPeriod);
    digitalWrite(xStepPin, LOW);
    digitalWrite(yStepPin, LOW);
    delayMicroseconds(halfPeriod);
  }
  delay(200);  // short pause before reversing
}

void setup() {
  pinMode(xStepPin, OUTPUT);
  pinMode(xDirPin, OUTPUT);
  pinMode(yStepPin, OUTPUT);
  pinMode(yDirPin, OUTPUT);
}

void loop() {
  moveBoth(xDown, yDown);    // down
  moveBoth(!xDown, !yDown);  // up
}