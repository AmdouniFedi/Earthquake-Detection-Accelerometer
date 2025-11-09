#include <LiquidCrystal.h>       // LCD library
LiquidCrystal lcd(7,6,5,4,3,2);  // LCD connection pins
 
#define buzzer 12                // Buzzer output pin
#define led 13                   // Alert LED pin
#define led2 8                   // Status LED pin
 
#define x A0                     // Accelerometer X-axis analog input
#define y A1                     // Accelerometer Y-axis analog input
#define z A2                     // Accelerometer Z-axis analog input
 
/* Variables */
int xBase = 0;                   // Baseline X value after calibration
int yBase = 0;                   // Baseline Y value after calibration
int zBase = 0;                   // Baseline Z value after calibration
long alarmStart;                 // Time when alarm was triggered
int alarmState = 0;              // 0 = off, 1 = active
 
/* Constant Configuration */
#define samples 50               // Number of samples used during calibration
#define maxChange 5              // Maximum allowed positive deviation
#define minChange -500           // Maximum allowed negative deviation
#define buzzerDuration 5000      // Duration for buzzer alarm (milliseconds)
 
void setup()
{
  lcd.begin(16,2);               // Initialize LCD display
  analogReference(EXTERNAL);     // Use external AREF (must connect AREF to 3.3V)
                                 // WARNING: If you connect AREF to 3.3V and REMOVE this line, you may damage your Arduino.
 
  Serial.begin(9600);            // Start serial communication for debugging
  delay(1000);
 
  lcd.print("Earthquake");
  lcd.setCursor(0,1);
  lcd.print("Sensor");
  delay(2000);
 
  lcd.clear();
  lcd.print("Calibrating...");
  lcd.setCursor(0,1);
  lcd.print("Please wait...");
 
  delay(100);
  pinMode(buzzer, OUTPUT);       // Ensure buzzer begins OFF
  pinMode(led, OUTPUT);          // Ensure LED begins OFF
  alarmState = 0;
  digitalWrite(buzzer, alarmState);
  digitalWrite(led, alarmState);
 
  // Collect accelerometer baseline values
  for(int i = 0; i < samples; i++)
  {
    xBase += analogRead(x);
    yBase += analogRead(y);
    zBase += analogRead(z);
  }
 
  // Average baseline calibration values
  xBase /= samples;
  yBase /= samples;
  zBase /= samples;
 
  delay(5000);
  lcd.clear();
  lcd.print("Calibration OK");
  digitalWrite(led2, HIGH);      // Status LED ON (stable mode)
  delay(1000);
  lcd.clear();
  lcd.print("Ready");
  delay(1000);
  lcd.clear();
  lcd.print(" X   Y   Z");
}
 
void loop()
{
  // Read accelerometer axis values
  int xRead = analogRead(x);
  int yRead = analogRead(y);
  int zRead = analogRead(z);
 
  // Compute change relative to baseline values
  int xVal = xBase - xRead;
  int yVal = yBase - yRead;
  int zVal = zBase - zRead;
 
  // Display current values on LCD
  lcd.setCursor(0,1);
  lcd.print(xVal);
  lcd.setCursor(6,1);
  lcd.print(yVal);
  lcd.setCursor(12,1);
  lcd.print(zVal);
  delay(100);
 
  // Check if vibration exceeds threshold limits
  if(xVal < minChange || xVal > maxChange ||
     yVal < minChange || yVal > maxChange ||
     zVal < minChange || zVal > maxChange)
  {
    if(alarmState == 0)
      alarmStart = millis();     // Start timer when alarm begins
 
    digitalWrite(led2, LOW);     // Turn status LED off during alarm
    alarmState = 1;              // Activate alarm
  }
 
  // While alarm is active
  else if(alarmState == 1)
  {
    lcd.setCursor(0,0);
    lcd.print("EARTHQUAKE ALERT");
 
    if(millis() >= alarmStart + buzzerDuration)
      alarmState = 0;            // Auto-stop alarm after time expires
  }
 
  // Normal stable state
  else
  {
    lcd.clear();
    lcd.print("X   Y   Z");
    digitalWrite(led2, HIGH);    // Status LED ON (stable mode)
  }
 
  // Control buzzer + alert LED based on alarm state
  digitalWrite(buzzer, alarmState);
  digitalWrite(led, alarmState);
 
  // Send data to Serial Monitor
  Serial.print("x=");
  Serial.println(xVal);
  Serial.print("y=");
  Serial.println(yVal);
  Serial.print("z=");
  Serial.println(zVal);
  Serial.println("_");
}
