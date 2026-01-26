#include <Arduino.h>
#include <AltSoftSerial.h>
// #include <SoftwareSerial.h>

#include "comm.h"

// #ifndef LONG_MAX
// #define LONG_MAX 2147483647L
// #endif
// pio device monitor -e uno

// #define RX 8
// #define TX 9
#define SYNC 2
#define EN 10

AltSoftSerial Serial2;
// SoftwareSerial Serial2 (RX, TX);


int i = 0;

bool syncFlag = false;

void onSync()
{
  syncFlag = true;
}

void setup() {
  pinMode(SYNC, INPUT);
  pinMode(EN, OUTPUT);
  digitalWrite(EN, 0);
  Serial2.begin(9600);  
  Serial.begin(9600);
  setPorts(Serial2, Serial);
  // attachInterrupt(digitalPinToInterrupt(SYNC), onSync, RISING);
}

uint32_t prev = 0;
bool old_sense = digitalRead(SYNC);
bool sense = old_sense;

void loop() {
  rxDatacheck();
  bool sense = digitalRead(SYNC); 
  if(sense == HIGH && old_sense == LOW)                            // SYNC pulse detected
  {
    prev = micros();
    i = 0;
    createPacket(50);
    Serial.print("\n FRAME\n i = 0\n");
    printQueue();
  }
  old_sense = sense;
  
  if((micros()-prev >= 8000000))                                   // Slot change detected
  {
    i = (i+1);
    prev = micros();
    createPacket(50);
    printSlot(i);
    printQueue();
    
    if(i == 1)                                                    // Slot 1 for this device
    {
      if(isTxEmpty()){;}    // do nothing
      else
      {
        digitalWrite(EN, 1);
        txSendPacket();
        digitalWrite(EN, 0);
      } 
    }
  }
}