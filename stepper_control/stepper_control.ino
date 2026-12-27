// Stepper control: turns a 28BYJ-48 from the "Stepper control" window.
// Wiring: IN1 to 8, IN2 to 9, IN3 to 10, IN4 to 11, + to 5V, - to GND.
//
// The window sends one short line of text per button press:
//   90 or -90   turn that many degrees
//   S           stop now
//   H           go back to zero
//   Z           call this position zero
//   V10         set the speed to 10 turns per minute (1 to 15)
//   ?           are you there? (the Uno answers READY)

#include <Stepper.h>

const int STEPS_PER_TURN = 2048;
Stepper motor(STEPS_PER_TURN, 8, 10, 9, 11);

long position = 0;       // where the motor is, in steps
long target = 0;         // where it should be, in steps
float targetDegrees = 0; // the same target in degrees

char line[16];
byte lineLength = 0;

bool moving = false;
unsigned long lastReport = 0;

void setup() {
  Serial.begin(9600);
  motor.setSpeed(10);
  Serial.println("READY");
}

void loop() {
  readCommands();

  if (position != target) {
    // One step at a time, so a Stop is noticed straight away.
    int direction = target > position ? 1 : -1;
    motor.step(direction);
    position += direction;
    moving = true;
    if (millis() - lastReport >= 100) report();
  } else if (moving) {
    moving = false;
    coilsOff();
    report();
  }
}

void readCommands() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      line[lineLength] = '\0';
      if (lineLength > 0) runCommand();
      lineLength = 0;
    } else if (lineLength < sizeof(line) - 1) {
      line[lineLength++] = c;
    }
  }
}

void runCommand() {
  switch (line[0]) {
    case '?':
      Serial.println("READY");
      report();
      break;
    case 'S':
      target = position;
      targetDegrees = toDegrees(position);
      break;
    case 'H':
      setTarget(0);
      break;
    case 'Z':
      position = 0;
      setTarget(0);
      report();
      break;
    case 'V':
      motor.setSpeed(constrain(atoi(line + 1), 1, 15));
      break;
    default:
      setTarget(targetDegrees + atof(line));
  }
}

void setTarget(float degrees) {
  targetDegrees = degrees;
  target = lround(degrees * STEPS_PER_TURN / 360.0);
}

float toDegrees(long steps) {
  return steps * 360.0 / STEPS_PER_TURN;
}

// Tells the window the current angle, for example "P90.0".
void report() {
  lastReport = millis();
  Serial.print('P');
  Serial.println(toDegrees(position), 1);
}

// Switches the coils off when idle so the motor stays cool.
void coilsOff() {
  for (int pin = 8; pin <= 11; pin++) digitalWrite(pin, LOW);
}
