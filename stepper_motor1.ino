
#define STEP_PIN 18
#define DIR_PIN  19
#define EN_PIN   5

// 200 full steps per revolution
// A4988 configured for 1/16 microstepping
const int FULL_STEPS = 200;
const int MICROSTEPS = 16;

const int STEPS_PER_REV = FULL_STEPS * MICROSTEPS;

long currentPosition = 0;

void moveMotor(float angle) {

  if (angle == 0) {
    Serial.println("No movement requested.");
    return;
  }

  // Positive angle = clockwise
  // Negative angle = anticlockwise
  bool clockwise = angle > 0;

  long steps = round(
    (abs(angle) / 360.0) * STEPS_PER_REV
  );

  digitalWrite(DIR_PIN, clockwise ? HIGH : LOW);

  Serial.print("Moving angle: ");
  Serial.println(angle);

  Serial.print("Required microsteps: ");
  Serial.println(steps);

  for (long i = 0; i < steps; i++) {

    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(500);

    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(500);
  }

  if (clockwise) {
    currentPosition += steps;
  } else {
    currentPosition -= steps;
  }

  Serial.println("Movement completed!");

  Serial.print("Position in degrees: ");
  Serial.println(
    (currentPosition * 360.0) / STEPS_PER_REV
  );

  Serial.println("------------------------");
}

void setup() {

  Serial.begin(115200);

  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(EN_PIN, OUTPUT);

  digitalWrite(EN_PIN, LOW);
  digitalWrite(STEP_PIN, LOW);

  Serial.println("ESP32 STEPPER MOTOR CONTROLLER");
  Serial.println("Driver: A4988");
  Serial.println("Microstepping: 1/16");
  Serial.println("Enter angle:");
  Serial.println("90 = Clockwise 90 degrees");
  Serial.println("-90 = Anticlockwise 90 degrees");
}

void loop() {

  if (Serial.available()) {

    float angle = Serial.parseFloat();

    while (Serial.available()) {
      Serial.read();
    }

    if (angle >= -360 && angle <= 360) {
      moveMotor(angle);
    } else {
      Serial.println("Enter an angle between -360 and 360.");
    }

    Serial.println("Enter next angle:");
  }
}
