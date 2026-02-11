#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ================= LCD =================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ================= BUTTON PINS =================
const int incButtonPin = 2;   // Increase valve (NO)
const int decButtonPin = 3;   // Decrease valve (NO)

// ================= I2C PRESSURE SENSOR =================
#define PRESSURE_SENSOR_ADDR 0x28   // Gravity MPX5700AP I2C address

// ================= CONFIGURATION =================
bool testMode = true;         // <<< TRUE = NO SENSOR (TEST MODE)
                              // <<< FALSE = REAL SENSOR MODE

float multiplier = 0.85;      // PSI → LBS calibration factor

// ================= VARIABLES =================
float pressureLBS = 0.0;
float lastDisplayedLBS = -1;

float simulatedkPa = 100.0;   // Starting test pressure

unsigned long lastUpdate = 0;
const unsigned long debounceTime = 250; // ms

// ================= SETUP =================
void setup()
{
  pinMode(incButtonPin, INPUT_PULLUP);
  pinMode(decButtonPin, INPUT_PULLUP);

  Wire.begin();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Pressure System");

  lcd.setCursor(0, 1);
  if (testMode)
    lcd.print("TEST MODE");
  else
    lcd.print("I2C SENSOR");

  delay(1500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Pressure:");
}

// ================= LOOP =================
void loop()
{
  bool incPressed = (digitalRead(incButtonPin) == LOW);
  bool decPressed = (digitalRead(decButtonPin) == LOW);

  // Update ONLY when button is pressed
  if ((incPressed || decPressed) && (millis() - lastUpdate > debounceTime))
  {
    lastUpdate = millis();
    readPressure();
    updateLCD();
  }
}

// ================= READ PRESSURE =================
void readPressure()
{
  if (testMode)
  {
    // ----------- SIMULATION MODE -----------
    if (digitalRead(incButtonPin) == LOW)
      simulatedkPa += 10;     // Increase pressure

    if (digitalRead(decButtonPin) == LOW)
      simulatedkPa -= 10;     // Decrease pressure

    // Clamp to real sensor range (15–700 kPa)
    if (simulatedkPa < 15)  simulatedkPa = 15;
    if (simulatedkPa > 700) simulatedkPa = 700;

    float psi = simulatedkPa * 0.145038; // kPa → PSI
    pressureLBS = psi * multiplier;
  }
  else
  {
    // ----------- REAL SENSOR MODE -----------
    Wire.requestFrom(PRESSURE_SENSOR_ADDR, 2);

    if (Wire.available() == 2)
    {
      uint16_t raw = (Wire.read() << 8) | Wire.read();

      // Raw → kPa (0–700 kPa mapped to 0–65535)
      float pressurekPa = (raw / 65535.0) * 700.0;

      float psi = pressurekPa * 0.145038;
      pressureLBS = psi * multiplier;
    }
  }
}

// ================= LCD UPDATE =================
void updateLCD()
{
  if (abs(pressureLBS - lastDisplayedLBS) >= 0.1)
  {
    lcd.setCursor(0, 1);
    lcd.print("                "); // Clear line

    lcd.setCursor(0, 1);
    lcd.print(pressureLBS, 1);
    lcd.print(" LBS");

    lastDisplayedLBS = pressureLBS;
  }
}
