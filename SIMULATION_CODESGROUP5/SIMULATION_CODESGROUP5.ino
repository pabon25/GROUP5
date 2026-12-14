
#include <LiquidCrystal.h>

// =================================================
// 1. NORMAL LCD CONFIGURATION
// =================================================

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 8, 7, 6, 5, 4);

// =================================================
// 2. PIN CONFIGURATION
// =================================================

// Ultrasonic sensor
const int ultrasonicTrigPin = 9;
const int ultrasonicEchoPin = 10;

// Potentiometer
const int temperaturePotPin = A0;

// Warning LED
const int warningLedPin = 11;

// =================================================
// 3. SYSTEM CONFIGURATION
// =================================================

// Water threshold range
const int minimumThreshold = 2;
const int maximumThreshold = 50;

// Temperature range
const int minimumTemperature = 0;
const int maximumTemperature = 80;

// =================================================
// 4. MEASURE WATER DISTANCE
// =================================================

long getWaterDistance() {

  digitalWrite(ultrasonicTrigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(ultrasonicTrigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(ultrasonicTrigPin, LOW);

  long echoDuration = pulseIn(
    ultrasonicEchoPin,
    HIGH,
    30000
  );

  if (echoDuration == 0) {
    return -1;
  }

  long waterDistance = echoDuration * 0.034 / 2;

  return waterDistance;
}

// =================================================
// 5. SETUP
// =================================================

void setup() {

  pinMode(ultrasonicTrigPin, OUTPUT);
  pinMode(ultrasonicEchoPin, INPUT);

  pinMode(temperaturePotPin, INPUT);
  pinMode(warningLedPin, OUTPUT);

  digitalWrite(warningLedPin, LOW);

  Serial.begin(9600);

  // Initialize normal LCD
  lcd.begin(16, 2);

  lcd.setCursor(0, 0);
  lcd.print("Water Monitoring");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);
  lcd.clear();
}

// =================================================
// 6. MAIN LOOP
// =================================================

void loop() {

  // STEP 1: Read potentiometer
  int potentiometerValue = analogRead(temperaturePotPin);

  // STEP 2: Convert potentiometer position
  // into changing temperature from 0 to 80 C
  int temperature = map(
    potentiometerValue,
    0,
    1023,
    minimumTemperature,
    maximumTemperature
  );

  // STEP 3: Calculate water threshold
  int waterThreshold = map(
    potentiometerValue,
    0,
    1023,
    minimumThreshold,
    maximumThreshold
  );

  // STEP 4: Read ultrasonic sensor
  long waterDistance = getWaterDistance();

  // STEP 5: Display water distance and threshold
  lcd.setCursor(0, 0);

  if (waterDistance < 0) {

    lcd.print("Dist: OutRange  ");

    digitalWrite(warningLedPin, LOW);

  }
  else {

    lcd.print("D:");
    lcd.print(waterDistance);

    lcd.print(" T:");
    lcd.print(waterThreshold);

    lcd.print("cm   ");

    // STEP 6: Control warning LED
    if (waterDistance <= waterThreshold) {

      digitalWrite(warningLedPin, HIGH);

    }
    else {

      digitalWrite(warningLedPin, LOW);

    }
  }

  // STEP 7: Display changing temperature
  lcd.setCursor(0, 1);

  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print((char)223);
  lcd.print("C       ");

  // STEP 8: Serial Monitor
  Serial.print("Potentiometer: ");
  Serial.print(potentiometerValue);

  Serial.print(" | Temperature: ");
  Serial.print(temperature);
  Serial.print(" C");

  Serial.print(" | Water Threshold: ");
  Serial.print(waterThreshold);
  Serial.print(" cm");

  Serial.print(" | Water Distance: ");

  if (waterDistance < 0) {
    Serial.println("Out of Range");
  }
  else {
    Serial.print(waterDistance);
    Serial.println(" cm");
  }

  delay(250);
}

// =================================================
// END OF PROJECT
// =================================================
