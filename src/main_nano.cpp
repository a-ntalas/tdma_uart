#include <Arduino.h>
#include <AltSoftSerial.h>
#include "comm.h"

// pio device monitor -e uno

#define SYNC 2
#define EN 10

AltSoftSerial Serial2;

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
  setSlot(1);
  randomSeed(analogRead(A0));
  Serial.print("I'm Nano");
  attachInterrupt(digitalPinToInterrupt(SYNC), onSync, RISING);
}

uint32_t prev = 0;

void loop() {
  rxDatacheck();
  if(syncFlag == true)                            // SYNC pulse detected
  {
    prev = micros();
    resetSlot();
    createPacket(random(99));
    Serial.print("\n FRAME\n i = 0\n");
    printQueue();

    syncFlag = false;
  }
  
  if((micros()-prev >= 500000) && !slotLimit())                                   // Slot change detected
  {
    incrementSlot();
    prev = micros();
    createPacket(random(99));
    printSlot();
    printQueue();

    if(isTxSlot())                                                // Slot 1 for this device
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
