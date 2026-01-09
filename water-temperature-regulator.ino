#include <Adafruit_Debounce.h>
#include <DS18B20.h>
#include <DS1307RTC.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <SD.h>

// Pin Definitions
#define DHTPIN 4
#define DHTTYPE DHT21
#define ONE_WIRE_BUS 6
#define relay 5
#define rotaryOutputA 3
#define rotaryOutputB 2
#define sw 7
#define sckSD 13
#define misoSD 12
#define mosiSD 11
#define CS_SD 8
#define echoPin 9
#define trigPin 10



// Sensor Objects
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);
Adafruit_Debounce button(sw, LOW);

// Variables
float duration, distance;
float lastDistance = -1;

float airTemp;
float lastAirTemp = -999;

float waterTemp;
float lastWaterTemp = -999;

float targetTemp = 20.0;
float lastTargetTemp = -1;

char danger = 0;
tmElements_t tm;

int rotaryAState, rotaryBState;
int lastAState, lastBState;
bool rotaryActive = false;
unsigned long rotaryTimeout = 0;

char state = 0;
unsigned long previousMillis = 0;
unsigned long prevMillis = 0;
const long changeInt = 10000;  // 10 seconds state change interval
const long interval = 1000;    // 1 second sensor read interval
unsigned long lastWriteTime = 0;
const long logInterval = 900000; // 15 minutes (in milliseconds)

// Utility function to display two-digit numbers
void print2digits(int number)
{
    if (number >= 0 && number < 10) lcd.write('0');
    lcd.print(number);
}

// Display functions
void displayAirTemperature(float temp, const char* label)
{
    if (temp != lastAirTemp)
    {
        lcd.setCursor(0, 0);
        lcd.print(label);
        lcd.print(": ");
        lcd.print(temp);
        lcd.print("C      ");
        lastAirTemp = temp;
    }
}

void displayWaterTemperature(float temp, const char* label)
{
    if (temp != lastWaterTemp)
    {
        lcd.setCursor(0, 0);
        lcd.print(label);
        lcd.print(": ");
        lcd.print(temp);
        lcd.print("C      ");
        lastWaterTemp = temp;
    }
}

void displayDistance(float distance)
{
    if (distance != lastDistance)
    {
        if (distance > 2 && distance < 400 || !danger)
        { 
            lcd.setCursor(0, 0);
            lcd.print("Nivel: ");
            lcd.print(23-distance);
            lcd.print("cm    ");
            lastDistance = distance;
        }
        else
        {
            lcd.setCursor(0, 0);
            lcd.print("Nivel critic!    ");
        }
    }
}


void displayTargetTemp()
{
    if (targetTemp != lastTargetTemp)
    {
        lcd.setCursor(0, 1);
        lcd.print("Set Temp: ");
        lcd.print(targetTemp);
        lcd.print(" C         ");
        lastTargetTemp = targetTemp;
    }
}

void readSensors()
{
    // Ultrasonic sensor reading
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH);
    distance = (duration * 0.0343) / 2;

    if (distance > 5 && distance < 23)  // The height of the water reservoir is 23 cm
    {
        danger = 0;
    }
    else
    {
        digitalWrite(relay, HIGH);   // Turn the relay/heating OFF
        danger = 1;
    }

    // Request temperature reading
    tempSensor.requestTemperatures();
    waterTemp = tempSensor.getTempCByIndex(0);
    airTemp = dht.readTemperature();
}

/*
void logDataToSD()
{
    File dataFile = SD.open("datalog.csv", FILE_WRITE);  // Declare dataFile as a local variable
    if (dataFile)
    {
        if (RTC.read(tm))
        {
            dataFile.print("Time: ");
            dataFile.print(tm.Hour);
            dataFile.print(":");
            dataFile.print(tm.Minute);
            dataFile.print(":");
            dataFile.println(tm.Second);

            dataFile.print("Air Temp: ");
            dataFile.print(airTemp);
            dataFile.println(" C");

            dataFile.print("Water Temp: ");
            dataFile.print(waterTemp);
            dataFile.println(" C");

            dataFile.print("Target Temp: ");
            dataFile.print(targetTemp);
            dataFile.println(" C");


            dataFile.println("----------------------");
        }
        else
        {
            dataFile.println("RTC Error");
        }
        dataFile.close();
    }
    else
    {
        Serial.println("Error opening datalog.txt");
    }
}
*/

void updateRotaryEncoder()
{
    rotaryAState = digitalRead(rotaryOutputA);
    rotaryBState = digitalRead(rotaryOutputB);

    if (rotaryAState != lastAState)
    {
        rotaryTimeout = millis();  // Reset timeout timer
        rotaryActive = true;
        
        // Detect rising edge on A pin
        if (rotaryAState == HIGH)
        {
            // Clockwise rotation
            if (rotaryBState == LOW)
            {
                targetTemp = constrain(targetTemp + 0.5, 10.0, 50.0);
            }
            // Counter-clockwise rotation
            else
            {
                targetTemp = constrain(targetTemp - 0.5, 10.0, 50.0);
            }
    
            // Update the display
            lcd.clear();
            displayTargetTemp();
    
            // Debugging info
//            Serial.print("Target Temp: ");
//            Serial.println(targetTemp);
        }
    }
    
    // Update last states
    lastAState = rotaryAState;
    lastBState = rotaryBState;
}

void setup()
{
    dht.begin();
    lcd.init();
    lcd.backlight();
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    Serial.begin(9600);
    pinMode(relay, OUTPUT);

    tempSensor.setWaitForConversion(false);
    tempSensor.begin();

    pinMode(sw, INPUT_PULLUP);
    pinMode(rotaryOutputA, INPUT);
    pinMode(rotaryOutputB, INPUT);

    lastAState = digitalRead(rotaryOutputA);
    lastBState = digitalRead(rotaryOutputB);

    button.begin();

/*
    if (!SD.begin(CS_SD))
    { 
        Serial.println("SD card initialization failed!");
        return;
    }
    Serial.println("SD card initialized.");
*/
}

void loop()
{
    unsigned long currentMillis = millis();

     // Rotary encoder handling
    updateRotaryEncoder();
    
    if (rotaryActive)
    {
        if (millis() - rotaryTimeout > 3000)
        {
            rotaryActive = false;
        }
        return;  // Skip other tasks if rotary is active
    }

    // Sensor readings and display updates
    if (currentMillis - previousMillis >= interval)
    {
        previousMillis = currentMillis;
        readSensors();
    }

    button.update();

    // Automatically transition between states
    if (currentMillis - prevMillis >= changeInt || button.justPressed())
    {
        prevMillis = currentMillis;
        state = (state + 1) % 3;
        lcd.clear();
    }
    
    // relay control based on temperature
    if (waterTemp != DEVICE_DISCONNECTED_C && !danger) 
    {
        if (waterTemp < targetTemp) 
        {
            digitalWrite(relay, LOW);
            lcd.setCursor(0, 1);
            lcd.print("incalzire...    ");
//            Serial.println("relay on");
        } 
        else 
        {
            digitalWrite(relay, HIGH);   
            lcd.setCursor(0, 1);
            lcd.print("                 ");
//            Serial.println("relay off");
        }
    } 
    else 
    {
          digitalWrite(relay, HIGH); 
          lcd.setCursor(0, 1);
            lcd.print("            ");
//          Serial.println("relay offff");
//          Serial.println((int)danger);  
    }

    

    // Display data based on state
    switch (state)
    {
        case 0:
            displayAirTemperature(airTemp, "TempAer");
            break;
        case 1:
            displayWaterTemperature(waterTemp, "TempApa");
            break;
        case 2:
            displayDistance(distance);
            break;
    }
    
/*
    if (currentMillis - lastWriteTime >= logInterval)
    {
        lastWriteTime = currentMillis;
        logDataToSD();
    }
*/
}#include <Adafruit_Debounce.h>
#include <DS18B20.h>
#include <DS1307RTC.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <SD.h>

// Pin Definitions
#define DHTPIN 4
#define DHTTYPE DHT21
#define ONE_WIRE_BUS 6
#define relay 5
#define rotaryOutputA 3
#define rotaryOutputB 2
#define sw 7
#define sckSD 13
#define misoSD 12
#define mosiSD 11
#define CS_SD 8
#define echoPin 9
#define trigPin 10



// Sensor Objects
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);
Adafruit_Debounce button(sw, LOW);

// Variables
float duration, distance;
float lastDistance = -1;
float smoothedDistance = 0;

float airTemp;
float lastAirTemp = -999;

float waterTemp;
float lastWaterTemp = -999;

float targetTemp = 20.0;
float lastTargetTemp = -1;

char danger = 0;
tmElements_t tm;

int rotaryAState, rotaryBState;
int lastAState, lastBState;
bool rotaryActive = false;
unsigned long rotaryTimeout = 0;

char state = 0;
unsigned long previousMillis = 0;
unsigned long prevMillis = 0;
const long changeInt = 10000;  // 10 seconds state change interval
const long interval = 1000;    // 1 second sensor read interval
unsigned long lastWriteTime = 0;
const long logInterval = 900000; // 15 minutes (in milliseconds)

// Utility function to display two-digit numbers
void print2digits(int number)
{
    if (number >= 0 && number < 10) lcd.write('0');
    lcd.print(number);
}

// Display functions
void displayAirTemperature(float temp, const char* label)
{
    if (temp != lastAirTemp)
    {
        lcd.setCursor(0, 0);
        lcd.print(label);
        lcd.print(": ");
        lcd.print(temp);
        lcd.print("C      ");
        lastAirTemp = temp;
    }
}

void displayWaterTemperature(float temp, const char* label)
{
    if (temp != lastWaterTemp)
    {
        lcd.setCursor(0, 0);
        lcd.print(label);
        lcd.print(": ");
        lcd.print(temp);
        lcd.print("C      ");
        lastWaterTemp = temp;
    }
}

void displayDistance(float distance)
{
    if (distance != lastDistance)
    {
        if (distance > 2 && distance < 400 || !danger)
        { 
            lcd.setCursor(0, 0);
            lcd.print("Nivel: ");
            lcd.print(distance);
            lcd.print("cm    ");
            lastDistance = distance;
        }
        else
        {
            lcd.setCursor(0, 0);
            lcd.print("Nivel critic!    ");
        }
    }
}


void displayTargetTemp()
{
    if (targetTemp != lastTargetTemp)
    {
        lcd.setCursor(0, 1);
        lcd.print("Set Temp: ");
        lcd.print(targetTemp);
        lcd.print(" C       ");
        lastTargetTemp = targetTemp;
    }
}

void readSensors()
{
    // Ultrasonic sensor reading
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH);
    distance = (duration * 0.0343) / 2;

    // Low-pass filter
//    smoothedDistance = (lastDistance * 0.8) + (distance * 0.2);
//    lastDistance = smoothedDistance;

    if (distance > 5 && distance < 23)  // The height of the water reservoir is 23 cm
    {   // The height of the water reservoir is 23 cm
        danger = 0;
    }
    else
    {
        digitalWrite(relay, HIGH);   // Turn the relay/heating OFF
        danger = 1;
    }

    // Request temperature reading
    tempSensor.requestTemperatures();
    waterTemp = tempSensor.getTempCByIndex(0);
    airTemp = dht.readTemperature();
}

void logDataToSD()
{
    File dataFile = SD.open("datalog.csv", FILE_WRITE);  // Declare dataFile as a local variable
    if (dataFile)
    {
        if (RTC.read(tm))
        {
            dataFile.print("Time: ");
            dataFile.print(tm.Hour);
            dataFile.print(":");
            dataFile.print(tm.Minute);
            dataFile.print(":");
            dataFile.println(tm.Second);

            dataFile.print("Air Temp: ");
            dataFile.print(airTemp);
            dataFile.println(" C");

            dataFile.print("Water Temp: ");
            dataFile.print(waterTemp);
            dataFile.println(" C");

            dataFile.print("Target Temp: ");
            dataFile.print(targetTemp);
            dataFile.println(" C");


            dataFile.println("----------------------");
        }
        else
        {
            dataFile.println("RTC Error");
        }
        dataFile.close();
    }
    else
    {
        Serial.println("Error opening datalog.txt");
    }
}


void updateRotaryEncoder()
{
    rotaryAState = digitalRead(rotaryOutputA);
    rotaryBState = digitalRead(rotaryOutputB);

    if (rotaryAState != lastAState)
    {
        rotaryTimeout = millis();  // Reset timeout timer
        rotaryActive = true;
        
        // Detect rising edge on A pin
        if (rotaryAState == HIGH)
        {
            // Clockwise rotation
            if (rotaryBState == LOW)
            {
                targetTemp = constrain(targetTemp + 0.5, 10.0, 50.0);
            }
            // Counter-clockwise rotation
            else
            {
                targetTemp = constrain(targetTemp - 0.5, 10.0, 50.0);
            }
    
            // Update the display
            lcd.clear();
            displayTargetTemp();
    
            // Debugging info
//            Serial.print("Target Temp: ");
//            Serial.println(targetTemp);
        }
    }
    
    // Update last states
    lastAState = rotaryAState;
    lastBState = rotaryBState;
}

void setup()
{
    dht.begin();
    lcd.init();
    lcd.backlight();
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    Serial.begin(9600);
    pinMode(relay, OUTPUT);

    tempSensor.setWaitForConversion(false);
    tempSensor.begin();

    pinMode(sw, INPUT_PULLUP);
    pinMode(rotaryOutputA, INPUT);
    pinMode(rotaryOutputB, INPUT);

    lastAState = digitalRead(rotaryOutputA);
    lastBState = digitalRead(rotaryOutputB);

    button.begin();

    if (!SD.begin(CS_SD))
    { 
        Serial.println("SD card initialization failed!");
        return;
    }
    Serial.println("SD card initialized.");

}

void loop()
{
    unsigned long currentMillis = millis();

    // Rotary encoder handling
    updateRotaryEncoder();

    if (rotaryActive)
    {
        if (millis() - rotaryTimeout > 3000)
        {
            rotaryActive = false;
        }
        return;  // Skip other tasks if rotary is active
    }

    // Sensor readings and display updates
    if (currentMillis - previousMillis >= interval)
    {
        previousMillis = currentMillis;
        readSensors();
    }

    button.update();

    // Automatically transition between states
    if (currentMillis - prevMillis >= changeInt || button.justPressed())
    {
        prevMillis = currentMillis;
        state = (state + 1) % 3;
        lcd.clear();
    }

    // relay control based on temperature
    if (waterTemp != DEVICE_DISCONNECTED_C && !danger) 
    {
        if (waterTemp < targetTemp) 
        {
            digitalWrite(relay, LOW);
            lcd.setCursor(0, 1);
            lcd.print("incalzire...");
//            Serial.println("relay on");
        } 
        else 
        {
            digitalWrite(relay, HIGH);   
            lcd.setCursor(0, 1);
            lcd.print("            ");
//            Serial.println("relay off");
        }
    } 
    else 
    {
          digitalWrite(relay, HIGH); 
          lcd.setCursor(0, 1);
            lcd.print("            ");
//          Serial.println("relay offff");
//          Serial.println((int)danger);  
    }

    

    // Display data based on state
    switch (state)
    {
        case 0:
            displayAirTemperature(airTemp, "TempAer");
            break;
        case 1:
            displayWaterTemperature(waterTemp, "TempApa");
            break;
        case 2:
            displayDistance(distance);
            break;
    }
    
    if (currentMillis - lastWriteTime >= logInterval)
    {
        lastWriteTime = currentMillis;
        logDataToSD();
    }
}
