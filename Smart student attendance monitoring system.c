#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

#define SS_PIN 10
#define RST_PIN 9
#define BUZZER 8

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27,16,2);
RTC_DS3231 rtc;

//---------------REGISTERED CARDS-----------------

byte card1[] = {0x53,0xF2,0x91,0x13};     //Replace with your UID
byte card2[] = {0xA3,0x64,0xB8,0x2F};     //Replace with your UID

String name1="STUDENT1";
String id1="23KD1A04D0";

String name2="STUDENT2";
String id2="23KD1A04A6";

//-----------------------------------------------

void setup()
{
Serial.begin(9600);

SPI.begin();
rfid.PCD_Init();

Wire.begin();

rtc.begin();

lcd.init();
lcd.backlight();

pinMode(BUZZER,OUTPUT);

lcd.setCursor(0,0);
lcd.print("SMART ATTEND");
lcd.setCursor(0,1);
lcd.print("SCAN CARD");
delay(2000);
lcd.clear();
}

void loop()
{

lcd.setCursor(0,0);
lcd.print("Scan Your Card ");
lcd.setCursor(0,1);
lcd.print("                ");

if(!rfid.PICC_IsNewCardPresent())
return;

if(!rfid.PICC_ReadCardSerial())
return;

if(compareUID(rfid.uid.uidByte,card1))
{
attendance(name1,id1);
}

else if(compareUID(rfid.uid.uidByte,card2))
{
attendance(name2,id2);
}

else
{
unknownCard();
}

rfid.PICC_HaltA();
}

bool compareUID(byte *uid,byte *card)
{

for(byte i=0;i<4;i++)
{
if(uid[i]!=card[i])
return false;
}
return true;

}

void attendance(String name,String id)
{

DateTime now=rtc.now();

digitalWrite(BUZZER,HIGH);
delay(150);
digitalWrite(BUZZER,LOW);

lcd.clear();

lcd.setCursor(0,0);
lcd.print(name);

lcd.setCursor(0,1);
lcd.print("Present");

Serial.println("--------------------------------");
Serial.print("Name : ");
Serial.println(name);

Serial.print("ID : ");
Serial.println(id);

Serial.print("Date : ");

Serial.print(now.day());
Serial.print("/");

Serial.print(now.month());
Serial.print("/");

Serial.println(now.year());

Serial.print("Time : ");

Serial.print(now.hour());
Serial.print(":");

Serial.print(now.minute());
Serial.print(":");

Serial.println(now.second());

Serial.println("Attendance Recorded");

delay(3000);

lcd.clear();

}

void unknownCard()
{

lcd.clear();

lcd.setCursor(0,0);
lcd.print("INVALID CARD");

digitalWrite(BUZZER,HIGH);
delay(200);
digitalWrite(BUZZER,LOW);
delay(150);
digitalWrite(BUZZER,HIGH);
delay(200);
digitalWrite(BUZZER,LOW);

Serial.println("Unknown Card");

delay(3000);

lcd.clear();

}