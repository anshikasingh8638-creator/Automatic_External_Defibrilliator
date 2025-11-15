#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Arduino.h"
#include "DFRobotDFPlayerMini.h"
#include <SoftwareSerial.h>

#include <PulseSensorPlayground.h> 

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_MOSI   11
#define OLED_CLK    13
#define OLED_DC     8
#define OLED_CS     10
#define OLED_RESET  9


//  Variables
const int PulseWire = 0;       // PulseSensor PURPLE WIRE connected to ANALOG PIN 0
const int LED7 = 7;          // The on-board Arduino LED, close to PIN 13.
int Threshold = 550;

int bpmReading[10];
int flowflag=0;
int bpmIndex=0;
int sum=0;
int avgBPM = 0; 

PulseSensorPlayground pulseSensor;  
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &SPI, OLED_DC, OLED_RESET, OLED_CS);
SoftwareSerial softSerial(2,3); //rx=2,tx=3
DFRobotDFPlayerMini myDFPlayer;

void printDetail(uint8_t type, int value);
void setup() 
{
  Serial.begin(9600);  // Initialize serial communication at 9600 baud rate
  // Configure the PulseSensor object, by assigning our variables to it. 
  pulseSensor.analogInput(PulseWire);   
  pulseSensor.blinkOnPulse(LED7);       //auto-magically blink Arduino's LED with heartbeat.
  pulseSensor.setThreshold(Threshold);   

  // Double-check the "pulseSensor" object was created and "began" seeing a signal. 
   if (pulseSensor.begin()) {
    Serial.println("We created a pulseSensor Object !");  //This prints one time at Arduino power-up,  or on Arduino reset.  
  }

  if(!display.begin(SSD1306_SWITCHCAPVCC)) 
 {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  display.clearDisplay();

 softSerial.begin(9600);
 Serial.println();
  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));
   if (!myDFPlayer.begin(softSerial)) {  
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
  Serial.println(F("2.Please insert the SD card!"));
    while(true){
      delay(0); // Code to compatible with ESP8266 watch dog.
    }
  }
  Serial.println(F("DFPlayer Mini online."));
myDFPlayer.volume(30);  //Set volume value. From 0 to 30
myDFPlayer.play(1);  //for electrode setup 
delay(34000);
}
void loop() 
{ 
  if (pulseSensor.sawStartOfBeat()) 
  {            // Constantly test to see if "a beat happened".
          int myBPM = pulseSensor.getBeatsPerMinute();  // Calls function on our pulseSensor object that returns BPM as an "int".
                                               // "myBPM" hold this BPM value now. 

          Serial.println(flowflag);
          bpmReading[bpmIndex]=myBPM;
          bpmIndex++;
          flowflag++;
          display.clearDisplay();
          display.drawRect(0,0,127,62,SSD1306_WHITE);
          display.setTextSize(2);      
          display.setTextColor(SSD1306_WHITE); 
          display.setCursor(9, 20);    
          display.println(F("BPM "));
          display.setTextSize(4.7);
          display.setCursor(50, 10);           
          display.println(myBPM);
          display.display();
 
          Serial.print("BPM: ");                        // Print phrase "BPM: " 
          Serial.println(myBPM);                        // Print the value inside of myBPM. 
}

  delay(200); 

  if(flowflag ==10)
    {
      // loop1();
     if (bpmIndex == 10) 
     {  
             bpmIndex = 0;
             sum=0;
             for (int i = 0; i < 10; i++) 
             {
              sum += bpmReading[i];
             } 
             avgBPM= sum/10;
             Serial.print("AverageBPM1 = ");
             Serial.println(avgBPM);
            // int a=0;
          // a=avgBPM;
          if(avgBPM<=120)
          {
              if(avgBPM<=10)
               { myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                 Serial.println(F("playing1"));
                 myDFPlayer.play(2);     //shock +cpr 
                 delay(10000);  
               }
             else if(avgBPM>10 && avgBPM<=25) 
               { myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                 Serial.println(F("playing2"));
                 myDFPlayer.play(3);  //cpr only
                 delay(79000);   
                }
             else if(avgBPM>25 && avgBPM<=35)  
               { myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                 Serial.println(F("playing3"));
                 myDFPlayer.play(4); //prone to attack
                 delay(6000); 
               }
             else if(avgBPM>35 && avgBPM<=60)
               { myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                 Serial.println(F("playing4"));
                 myDFPlayer.play(5);  //low blood pressure chinni namak pair upper
                 delay(21000); 
               }
             else  if(avgBPM>60 && avgBPM<=100)
               { myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                 Serial.println(F("playing5"));
                 myDFPlayer.play(6);  //normal blood pressure may be fainted due to external shock
                 delay(8000); 
               }
             else if(avgBPM>100)
               { myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                 Serial.println(F("playing6"));
                 myDFPlayer.play(7);  //high blood pressure nicadipine deep breathing medical attention
                 delay(28000); 
               }
          }
       delay(1000);
      }
      //delay(200);
    }  
 if(flowflag ==20)
    {
      // loop2();
      if (bpmIndex == 10) 
     {  
             bpmIndex = 0;
             sum=0;
             for (int i = 0; i < 10; i++) 
             {
              sum += bpmReading[i];
             } 
             avgBPM= sum/10;
             Serial.print("AverageBPM2 = ");
             Serial.println(avgBPM);
                // int b=0;
              // b=avgBPM;
              if(avgBPM<=35)
               {  
                 if(avgBPM<=15) 
                  {myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                   Serial.println(F("singing1"));
                   myDFPlayer.play(8);     //continue cpr pateint not making any progress
                   delay(7000); 
                  }
                  else
                  {myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                   Serial.println(F("singing2"));
                   myDFPlayer.play(9);     //continue cpr pateint making progress
                   delay(5000); 
                  }
               }
              else
                  {myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                   Serial.println(F("singing3"));
                   myDFPlayer.play(10);     // bpm is getting low to normal blood pressure range but need medical attention
                   delay(8000); 
                  }            
       // delay(1000);
      }
      //delay(200);
    }
 if(flowflag ==30)
    {
      // loop3();
      if (bpmIndex == 10) 
      {  
             bpmIndex = 0;
             sum=0;
             for (int i = 0; i < 10; i++) 
             {
              sum += bpmReading[i];
             } 
             avgBPM= sum/10;
             Serial.print("AverageBPM3 = ");
             Serial.println(avgBPM);

              // int c=0;
              // c=avgBPM;
              if(avgBPM<=40)
              { 
                 if(avgBPM<=15) 
                  {myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                  Serial.println(F("chirping1"));
                    myDFPlayer.play(11);     //need specialise medical attention but continue doing cpr
                    delay(9000); 
                  }
                  else 
                  {myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                  Serial.println(F("chirping2"));
                    myDFPlayer.play(12);     // continue doing cpr unless you find any movement
                    delay(7000); 
                  }
                 }
              else
              {
                myDFPlayer.volume(30);  //Set volume value. From 0 to 30
                Serial.println(F("chirping3"));
                myDFPlayer.play(13);     // heart beat is stable 
                delay(6000);    
              }
              //delay(1000);
       }
      //delay(200);
      //flowflag = 20
 }
 
}
