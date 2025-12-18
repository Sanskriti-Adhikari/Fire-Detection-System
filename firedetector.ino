// #include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin definitions
const int flamePin = A0;       // Flame sensor analog pin
const int gasPin = A1;         // Gas sensor analog pin
const int buzzerpin = 8;
// LCD I2C configuration (address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Threshold values for detection (to detect actual flame or gas)
int flameThreshold = 500;      // Flame sensor threshold (higher value for more accuracy)
int gasThreshold = 150;        // Gas sensor threshold (higher value for more accuracy)

// Timing variables for LCD updates
unsigned long previousMillisFlame = 0;
unsigned long previousMillisGas = 0;
const long interval = 500; // Interval for updating LCD (500 ms)

void setup() {
  // Start serial communication for debugging
  Serial.begin(9600);

  // Initialize LCD
  lcd.init();
  lcd.begin(16, 2);           // Set the LCD size (16 columns, 2 rows)
  lcd.backlight();  
  lcd.home();          // Turn on the LCD backlight
  lcd.clear();                // Clear any previous text on the screen

  // Initialize sensors
  pinMode(flamePin, INPUT);
  pinMode(gasPin, INPUT);

  pinMode(buzzerpin, OUTPUT);

  // Display an initial message
  lcd.setCursor(0, 0);
  lcd.print("Fire Alert System");
  delay(2000); // Show initial message for 2 seconds
}

void loop() {
  // Read flame sensor value
  int flameValue = analogRead(flamePin);
  // Read gas sensor value
  int gasValue = analogRead(gasPin);

  // Print the sensor values to serial monitor (for debugging)
  Serial.print("Flame Sensor Value: ");
  Serial.print(flameValue);
  Serial.print(" Gas Sensor Value: ");
  Serial.println(gasValue);

  // Flame detection logic with LCD update
  if (flameValue < flameThreshold) {
    // If flame detected, display message on LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Flame Detected!");
    digitalWrite(buzzerpin, 1);

  } else {
    // If no flame detected, clear the display
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("No Flame Detected");
    digitalWrite(buzzerpin, 0);
  }

  // Gas detection logic with LCD update
  if (gasValue > gasThreshold) {
    // If gas detected, display message on LCD
    lcd.setCursor(0, 1);  // Move to the second row
    lcd.print("Gas Detected!");
    digitalWrite(buzzerpin,1);
  } else {
    // If no gas detected, clear the second row
    lcd.setCursor(0, 1);
    digitalWrite(buzzerpin,0);
    lcd.print("No Gas Detected");
  }

  // Small delay for stabilization before checking again
  delay(100);  // Check sensor values every 100 ms
}

