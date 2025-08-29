#define BLYNK_PRINT Serial
#include <ESP8266_Lib.h>
#include <BlynkSimpleShieldEsp8266.h>
#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#define ESP8266_BAUD 9600

char auth[] = "oqv_bwowAjRf2YPq1ttY3y951JwJry7v";
char ssid[] = "Amit"; //You can replace the wifi name to your wifi 

char pass[] = "amit2025";  //Type password of your wifi.

SoftwareSerial EspSerial(2, 3); // RX, TX
WidgetLCD lcd(V0);

ESP8266 wifi(&EspSerial);


LiquidCrystal_I2C lcd(0x27,16,2);
Adafruit_SSD1306 oled(128, 64, &Wire, 4);

int sensorPin1 = A0;
int sensorPin2 = A1;
int outputValue1 ;
int outputValue2 ;

void setup() {
  
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.clearDisplay();
  
  pinMode(8,OUTPUT);
  pinMode(9,OUTPUT);
  Serial.begin(9600);
  EspSerial.begin(ESP8266_BAUD);
  Blynk.begin(auth, wifi, ssid, pass);
}


void loop() {
  
  Blynk.run();
   
  lcd.init();                      
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("lavda  ");
  lcd.setCursor(0,1);
  lcd.print(" vicky ");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(" SUJAY,OM,YASH  ");
  lcd.setCursor(0,1);
  lcd.print("KRUSHNA , DEVRAJ"); 
  delay(2000);
  lcd.clear();
  lcd.setCursor(0,0);  
  lcd.print("Moisture Plant 1"); 
  lcd.setCursor(0,1);  
  lcd.print("Moisture ="); 
  lcd.print(outputValue1);
  lcd.print("%");       
  delay(2000);    
  lcd.clear();
  lcd.setCursor(0,0);  
  lcd.print("Moisture Plant 2"); 
  lcd.setCursor(0,1);  
  lcd.print("Moisture ="); 
  lcd.print(outputValue2);
  lcd.print("%");       
  delay(2000);    
{

  oled.setTextSize(2);
  oled.setTextColor(WHITE);
  oled.setCursor(0,0);
  oled.println(("Moisture1 = "));
  oled.print(sensorPin1);
  oled.display();
  delay(2000);
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setTextColor(WHITE);
  oled.setCursor(0,0);
  oled.println(("Moisture2 = "));
  oled.print(sensorPin2);
  oled.display();
  delay(2000);
}


{
  outputValue1= analogRead(sensorPin1);
  outputValue1 =map(outputValue1,450,0,0,100);
  Serial.println(outputValue1);
if(outputValue1 < 45) // if water level is full then cut the relay 
  {
  digitalWrite(8,LOW); // low is to cut the relay
  }
  else
  {
  digitalWrite(8,HIGH); //high to continue proving signal and water supply
  }
  delay(400);
  outputValue2= analogRead(sensorPin2);
  outputValue2 =map(outputValue2,450,0,0,100);
  Serial.println(outputValue2);
if(outputValue2 < 45 ) // if water level is full then cut the relay 
  {
  digitalWrite(9,LOW); // low is to cut the relay
  }
  else
  {
  digitalWrite(9,HIGH); //high to continue proving signal and water supply
  }
  delay(400); 
}
}