#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ================= LCD =================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ================= PINS =================
const int incButtonPin  = 2;   // Increase valve (NO)
const int decButtonPin  = 3;   // Decrease valve (NO)

// ================= I2C SENSOR =================
#define PRESSURE_SENSOR_ADDR 0x28   // Typical Gravity I2C address

// ----------- MACHINE CALIBRATION ----------
float multiplier = 0.85;   // PSI → LBS factor (machine dependent)

// ----------- VARIABLES --------------------
float pressureLBS = 0.0;
float lastDisplayedLBS = -1;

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
  lcd.print("I2C Sensor");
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
    readPressureI2C();
    updateLCD();
  }
}

// ================= READ PRESSURE (I2C) =================
void readPressureI2C()
{
  Wire.requestFrom(PRESSURE_SENSOR_ADDR, 2);

  if (Wire.available() == 2)
  {
    uint16_t raw = (Wire.read() << 8) | Wire.read();

    // Convert raw data to kPa
    // Typical Gravity sensors output 0–700 kPa mapped to 0–65535
    float pressurekPa = (raw / 65535.0) * 700.0;

    // Convert kPa → PSI
    float psi = pressurekPa * 0.145038;

    // Convert PSI → LBS resistance
    pressureLBS = psi * multiplier;
  }
}

// ================= LCD UPDATE =================
void updateLCD()
{
  if (abs(pressureLBS - lastDisplayedLBS) >= 0.1)
  {
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(pressureLBS, 1);
    lcd.print(" LBS");

    lastDisplayedLBS = pressureLBS;
  }
}
