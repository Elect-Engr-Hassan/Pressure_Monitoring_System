#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ================= LCD =================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ================= PINS =================
const int pressurePin   = A0;
const int incButtonPin  = 2;   // Increase valve (NO)
const int decButtonPin  = 3;   // Decrease valve (NO)

// ----------- SELECT SENSOR HERE -----------
// 1 = SEN0251 (0–174 PSI)
// 2 = SEN0263 (0–232 PSI)
// 3 = SEN0114 (0–72.5 PSI)
int sensorType = 2;   // <<< CHANGE ONLY THIS >>>

// ----------- MACHINE CALIBRATION ----------
float multiplier = 0.85;   // <<< CHANGE FOR DIFFERENT MACHINES >>>

// ----------- VARIABLES --------------------
float sensorMinVoltage = 0.5;
float sensorMaxVoltage = 4.5;
float sensorMaxPSI     = 174.0;

float pressureLBS = 0.0;
float lastDisplayedLBS = -1;   // Forces first update

unsigned long lastUpdate = 0;
const unsigned long debounceTime = 250; // ms

// ================= SENSOR SETUP =================
void configureSensor()
{
  switch (sensorType)
  {
    case 1:  // SEN0251
      sensorMaxPSI = 174.0;
      break;

    case 2:  // SEN0263
      sensorMaxPSI = 232.0;
      break;

    case 3:  // SEN0114
      sensorMaxPSI = 72.5;
      break;

    default: // Safety fallback
      sensorMaxPSI = 174.0;
      break;
  }
}

// ================= SETUP =================
void setup()
{
  pinMode(incButtonPin, INPUT_PULLUP);
  pinMode(decButtonPin, INPUT_PULLUP);

  configureSensor();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Pressure System");
  lcd.setCursor(0, 1);
  lcd.print("Ready...");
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

  // Update ONLY when a button is pressed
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
  int raw = analogRead(pressurePin);
  float voltage = raw * (5.0 / 1023.0);

  // Clamp voltage
  if (voltage < sensorMinVoltage) voltage = sensorMinVoltage;
  if (voltage > sensorMaxVoltage) voltage = sensorMaxVoltage;

  // Convert to PSI
  float psi = (voltage - sensorMinVoltage) *
              (sensorMaxPSI / (sensorMaxVoltage - sensorMinVoltage));

  // Convert PSI → LBS resistance
  pressureLBS = psi * multiplier;
}

// ================= LCD UPDATE =================
void updateLCD()
{
  // Update only if value actually changed
  if (abs(pressureLBS - lastDisplayedLBS) >= 0.1)
  {
    lcd.setCursor(0, 1);
    lcd.print("                "); // Clear line only
    lcd.setCursor(0, 1);
    lcd.print(pressureLBS, 1);
    lcd.print(" LBS");

    lastDisplayedLBS = pressureLBS;
  }
}
