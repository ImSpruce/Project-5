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

int poti_input;
int temperature_thresh = 42;
int humidity_thresh = 42;
float h;
float t;
int progress;
bool interface_changed = false;

int poti_start_value = 0;
 
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);


void changeThreshold_T(){
  interface_changed = true;
  display_state = change_temperature_threshold;
  Serial.print("Taster 1 Pressed -> Change Temperature Threshold");
}

void showInfo(){
  interface_changed = true;
  display_state = value_display;
  Serial.print("Taster 2 Pressed -> Show Info");
}

bool poti_change(){
  int current_poti_value = map(analogRead(POTI), 0, 1023, 0, 50);
  if(poti_start_value != current_poti_value){
    poti_start_value = current_poti_value;
    return true;
  }
  return false;
}

void drawUI(){
  switch(display_state){

    case value_display:
        lcd.clear();
        Serial.print("Humidity: "); Serial.print(h); Serial.print(" % | Temperature: "); Serial.print(t); Serial.println(" °C");

        lcd.setCursor(0, 0);
        lcd.print("T: "); lcd.print(t); lcd.print(" "); lcd.write(223); lcd.print("C"); // erste Zeile (Bsp. "T: )
        lcd.setCursor(0, 1);
        lcd.print("H: "); lcd.print(h); lcd.print(" rH%");
        break;

    case change_temperature_threshold:

        if(interface_changed){
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("T-TH: ");
          lcd.setCursor(5,0);
          lcd.print("  ");
        }

        if(poti_change()or interface_changed){

        lcd.setCursor(5,0);
        temperature_thresh = map(analogRead(POTI), 0, 1023, 0, 50);

        if(temperature_thresh < 10){
            lcd.print(" ");
        }
        lcd.print(temperature_thresh);
        lcd.setCursor(0,1);
        progress = map(analogRead(POTI), 0, 1023, 16, 0);
        for(int i = progress; i <= 16; i++){
            lcd.write(255);
        }
        lcd.print("                 ");
        }
        interface_changed = false;
        break;

    case change_humidity_threshold:

        if(interface_changed){
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("H-TH: ");
          lcd.setCursor(4,0);
          lcd.print("  "); 
          interface_changed = false;
        }

        lcd.setCursor(4,0);
        humidity_thresh = map(analogRead(POTI), 0, 1023, 0, 50);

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
  lcd.begin();
   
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