#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define PIN_THERMISTOR 0

LiquidCrystal_I2C lcd(0x27, 20, 4);

const double VCC = 5.0;
const double RO = 116000.0;
const double TO = 273.15 + 21;
const double BETA = 3950.0;
const double MAX_ADC = 1023.0;
const double RFIX = 20000.0;

double currentTemperature = 0;

void setup() {
  Serial.begin(9600);

  // Initialize lcd screen
  lcd.init();
  lcd.clear();
  lcd.backlight();

  // Print an example message
  lcd.setCursor(2, 0);
  lcd.print("Hello, World!");

}

void loop() { 
  // int voltage = readThermistor(0, 100);
  //scan_for_i2c();
  Serial.println(analogRead(PIN_THERMISTOR));
  delay(100);
}

int readThermistor(int thermistor_pin, int num_of_samples){
  double thermistorRes = 0.0;
  double tKelvin = 0;
  double tCelcius = 0;
  double adcAverage = 0;

  for (int i = 0; i < num_of_samples; i++){
    adcAverage += analogRead(thermistor_pin);
    delay(10);
  }


  // Get average adc value
  adcAverage /= num_of_samples;

  thermistorRes = ( RFIX * adcAverage) / ( MAX_ADC - adcAverage);

  Serial.println(adcAverage);
  Serial.println(adcAverage * (5.0 / 1023));
  Serial.println(thermistorRes);

  tKelvin = (BETA * TO) / (BETA + (TO * log(thermistorRes / RO)));
  tCelcius = tKelvin - 273.15;

  Serial.println(tCelcius);
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temperature: ");
  lcd.setCursor(13, 0);
  lcd.print(tCelcius);
  return 0;
}

void scan_for_i2c() {
  byte count = 0;
  for (byte addr = 1; addr < 127; addr++){
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0){
      Serial.print("Found device at 0x");
      Serial.println(addr, HEX);
      count ++;
      delay(5);
    } 
  }

  if (count == 0){
    Serial.println("No devices connected");
  }

  delay(2000);
}