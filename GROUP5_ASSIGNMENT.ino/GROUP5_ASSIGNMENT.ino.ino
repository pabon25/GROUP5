
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// =================================================
// 1. LCD CONFIGURATION
// =================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);

// =================================================
// 2. PIN CONFIGURATION
// =================================================

// Ultrasonic sensor pins
const int ultrasonicTrigPin = 9;
const int ultrasonicEchoPin = 10;

// Potentiometer pin
const int temperaturePotPin = A0;

// LED pin
const int warningLedPin = 11;

// =================================================
// 3. SYSTEM CONFIGURATION
// =================================================

// Water level threshold range
const int minimumThreshold = 10;
const int maximumThreshold = 50;

// Temperature adjustment range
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

  // Corrected echo pin name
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

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Water Level Sys.");

  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  delay(1500);

  lcd.clear();
}

// =================================================
// 6. MAIN LOOP
// =================================================

void loop() {

  // STEP 1: Read potentiometer
  int potentiometerValue = analogRead(temperaturePotPin);

  // STEP 2: Adjust simulated temperature
  int Tmax = map(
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

    // Water-level LED control
    if (waterDistance <= waterThreshold) {

      digitalWrite(warningLedPin, HIGH);

    }
    else {

      digitalWrite(warningLedPin, LOW);

    }
  }

  // STEP 6: Display temperature
  lcd.setCursor(0, 1);

  lcd.print("Tmax: ");
  lcd.print(Tmax);
  lcd.print((char)223);
  lcd.print("C       ");

  // STEP 7: Serial Monitor information
  Serial.print("Potentiometer: ");
  Serial.print(potentiometerValue);

  Serial.print(" | Tmax: ");
  Serial.print(Tmax);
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
