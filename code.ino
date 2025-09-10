// Define the pins for the components
#define IR_SENSOR_PIN 7
#define BUZZER_PIN 11
#define LED_PIN 13 // Optional

// Time in milliseconds to wait before triggering the alarm
// Adjust this value based on your needs
const long ALARM_THRESHOLD_TIME = 3000; // 3 seconds

// Variables to track time and sensor state
long lastActiveTime = 0;
bool alarmActive = false;

void setup() {
  // Set the pin modes
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT); // Optional

  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println("Anti-Sleep Alarm Initialized. Keep your head up!");
}

void loop() {
  // Read the state of the IR sensor
  // The IR sensor is usually LOW when an object (head) is detected and HIGH when nothing is detected.
  int sensorState = digitalRead(IR_SENSOR_PIN);

  // Check if the sensor detects the user's head
  if (sensorState == LOW) {
    // If head is detected, reset the timer
    lastActiveTime = millis();
    
    // Deactivate the alarm if it was on
    if (alarmActive) {
      deactivateAlarm();
    }

  } else { // sensorState is HIGH, meaning no head detected
    // Check if the time without a head detected has exceeded the threshold
    if ((millis() - lastActiveTime) > ALARM_THRESHOLD_TIME) {
      // If so, activate the alarm
      if (!alarmActive) {
        activateAlarm();
      }
    }
  }
}

// Function to activate the alarm
void activateAlarm() {
  Serial.println("WARNING! Sleep detected. Activating alarm!");
  alarmActive = true;
  digitalWrite(BUZZER_PIN, HIGH);
  digitalWrite(LED_PIN, HIGH); // Optional
}

// Function to deactivate the alarm
void deactivateAlarm() {
  Serial.println("Alarm deactivated. Keep your eyes on the road!");
  alarmActive = false;
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW); // Optional
}
