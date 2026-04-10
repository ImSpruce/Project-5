#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
 
#define DHTPIN D3 // Pin, an dem DHT‑Signal hängt
#define DHTTYPE DHT11 // oder DHT22
#define POTI PA0
#define TASTER1 PA1
#define TASTER2 PA6
#define TASTER3 PA7

// function declarations:
void changeThreshold_T();
void showInfo();
void drawUI();

enum current_interface {
  value_display = 0,
  change_temperature_threshold = 1,
  change_humidity_threshold = 2
};

volatile current_interface display_state = value_display;
volatile bool lcd_needs_clear = false;

int poti_input;
int temperature_thresh = 42;
int humidity_thresh = 42;
float h;
float t;
int progress;
 
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);


void changeThreshold_T(){
  display_state = change_temperature_threshold;
  lcd_needs_clear = true;
  Serial.print("Taster 1 Pressed -> Change Temperature Threshold");
}

void showInfo(){
  display_state = value_display;
  lcd_needs_clear = true;
  Serial.print("Taster 2 Pressed -> Show Info");
}

void drawUI(){
  if(lcd_needs_clear){
    lcd.clear();
    lcd_needs_clear = false;
  }
  
  switch(display_state){

    case value_display:
        Serial.print("Humidity: "); Serial.print(h); Serial.print(" % | Temperature: "); Serial.print(t); Serial.println(" °C");

        lcd.setCursor(0, 0);
        lcd.print("T: "); lcd.print(t); lcd.print(" "); lcd.write(223); lcd.print("C"); // erste Zeile (Bsp. "T: )
        lcd.setCursor(0, 1);
        lcd.print("H: "); lcd.print(h); lcd.print(" rH%");
        break;

    case change_temperature_threshold:
        lcd.setCursor(0,0);
        temperature_thresh = map(analogRead(POTI), 0, 1023, 0, 50);

        lcd.print("T-TH: ");
        lcd.setCursor(5,0);
        lcd.print("  "); 
        lcd.setCursor(5,0);

        if(temperature_thresh < 10){
            lcd.print(" ");
        }
        lcd.print(temperature_thresh);
        lcd.print(" "); lcd.write(223); lcd.print("C");
        lcd.setCursor(0,1);
        progress = map(analogRead(POTI), 0, 1023, 16, 0);
        for(int i = progress; i <= 16; i++){
            lcd.write(255);
        }
        lcd.print("                 ");
        break;

    case change_humidity_threshold:
        lcd.setCursor(0,0);
        humidity_thresh = map(analogRead(POTI), 0, 1023, 0, 50);

        lcd.print("H-TH: ");
        lcd.setCursor(4,0);
        lcd.print("  "); 
        lcd.setCursor(4,0);

        if(humidity_thresh < 10){
            lcd.print(" ");
        }
        lcd.print(humidity_thresh);
        lcd.setCursor(0,1);
        progress = map(analogRead(POTI), 0, 1023, 16, 0);
        for(int i = progress; i <= 16; i++){
            lcd.write(255);
        }
        lcd.print("                 ");
        break;
  }
  
}

void setup() {

  pinMode(POTI, INPUT);
  pinMode(TASTER1, INPUT_PULLDOWN);
  pinMode(TASTER2, INPUT_PULLDOWN);
  pinMode(TASTER3, INPUT_PULLDOWN);

  attachInterrupt(digitalPinToInterrupt(TASTER1), changeThreshold_T, RISING);
  attachInterrupt(digitalPinToInterrupt(TASTER2), showInfo, RISING);
  //attachInterrupt(digitalPinToInterrupt(TASTER3), changeThreshold_H, RISING);
  
  Serial.begin(9600);
  Wire.begin();
  lcd.init();
   
  lcd.backlight();
  dht.begin(); // DHT starten
   
  lcd.setCursor(0, 0);
  lcd.print("Init...");
  delay(500);
}

void loop() {
  // Temperatur & Feuchte lesen
  h = dht.readHumidity();
  t = dht.readTemperature();
  drawUI();

   
  delay(50); // DHT11 max. 0.5 Hz => 2000 ms
}


