#include <Arduino.h>
#include <SoftwareSerial.h>
#include "tx.h"

// #ifndef LONG_MAX
// #define LONG_MAX 2147483647L
// #endif
// pio device monitor -e uno

#define RX 10
#define TX 11
#define SYNC 2

SoftwareSerial Serial2 (RX, TX);

int i = 0;

bool syncFlag = false;

void onSync()
{
  syncFlag = true;
}

void setup() {
  pinMode(RX, INPUT);
  pinMode(TX, OUTPUT);
  pinMode(SYNC, INPUT_PULLUP);
  pinMode(7, OUTPUT);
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
  
  if((micros()-prev >= 500000))                                   // Slot change detected
  {
    i = (i+1);
    prev = micros();
    createPacket(50);
    printSlot(i);
    printQueue();
    
    if(i == 1)                                                    // Slot 1 for this device
    {
      if(isTxEmpty()){;}    // do nothing
      else txSendPacket();
    }
  }
}