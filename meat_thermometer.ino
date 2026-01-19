#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define PIN_THERMISTOR 15

LiquidCrystal_I2C lcd(0x27, 20, 4);

const double VCC = 3.3;
const double RO = 4800.0;
const double TO = 273.15 + 100;
const double BETA = 3950.0;
const double MAX_ADC = 4095.0;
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
  int voltage = readThermistor(PIN_THERMISTOR, 100);
  // scan_for_i2c();
  // Serial.println(analogRead(PIN_THERMISTOR));
  delay(1000);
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
  // thermistorRes = RFIX * ( (MAX_ADC / adcAverage) - 1);

  Serial.println(adcAverage);
  Serial.println(adcAverage * (3.3 / MAX_ADC));
  Serial.println(thermistorRes);

  tKelvin = (BETA * TO) / (BETA + (TO * log(thermistorRes / RO)));
  tCelcius = tKelvin - 273.15;

  Serial.println(tCelcius);
  Serial.println("-----------");

  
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