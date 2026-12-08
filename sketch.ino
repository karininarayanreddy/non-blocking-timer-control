
// Non-Blocking Automatic Light Control System

const int LDR_PIN = A0;
const int LED_PIN = 9;
const int HEARTBEAT_LED = LED_BUILTIN;

const int LIGHT_THRESHOLD = 500;

// Independent task intervals
const unsigned long sensorInterval = 500;
const unsigned long heartbeatInterval = 1000;

// Independent timing variables
unsigned long previousSensorMillis = 0;
unsigned long previousHeartbeatMillis = 0;

bool heartbeatState = LOW;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(HEARTBEAT_LED, OUTPUT);

  Serial.begin(9600);

  Serial.println("Non-Blocking Light Control System");
  Serial.println("System initialized.");
}

void loop() {

  unsigned long currentMillis = millis();

  // TASK 1: Read sensor every 500 milliseconds
  if (currentMillis - previousSensorMillis >= sensorInterval) {

    previousSensorMillis = currentMillis;

Serial.print("Sensor task at: ");
Serial.println(currentMillis);

    int lightValue = analogRead(LDR_PIN);

    Serial.print("Light Sensor Reading: ");
    Serial.println(lightValue);

    if (lightValue > LIGHT_THRESHOLD) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("Darkness detected - External LED ON");
    }
    else {
      digitalWrite(LED_PIN, LOW);
      Serial.println("Sufficient light - External LED OFF");
    }
  }

  // TASK 2: Toggle heartbeat LED every 1000 milliseconds
  if (currentMillis - previousHeartbeatMillis >= heartbeatInterval) {

    previousHeartbeatMillis = currentMillis;

    Serial.print("Heartbeat task at: ");
    Serial.println(currentMillis);

    heartbeatState = !heartbeatState;

    digitalWrite(HEARTBEAT_LED, heartbeatState);
  }
}

