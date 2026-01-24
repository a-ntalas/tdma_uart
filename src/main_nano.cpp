#include <Arduino.h>
// #include <SoftwareSerial.h>
#include <AltSoftSerial.h>
#include "tx.h"

// pio device monitor -e uno
// #define RX 10
// #define TX 11
#define SYNC 2
#define EN 10

// #if defined(ARDUINO_AVR_NANO)
//   const int id = 1;
// #elif defined(ARDUINO_AVR_MICRO)
//   const
// SoftwareSerial Serial2 (RX, TX);
AltSoftSerial Serial2;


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
  randomSeed(analogRead(A0));
  Serial.print("PANAGIA H DYO");
  attachInterrupt(digitalPinToInterrupt(SYNC), onSync, RISING);
}

uint32_t prev = 0;

void loop() {
  rxDatacheck();
  if(syncFlag == true)                            // SYNC pulse detected
  {
    prev = micros();
    i = 0;
    createPacket(50);
    Serial.print("\n FRAME\n i = 0\n");
    printQueue();

    syncFlag = false;
  }
  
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
        // delay(2000);
        txSendPacket();
        digitalWrite(EN, 0);
      }
    }
  }
}

/*
PROBLEM
between micro and nano
something is going wrong
totally wrong
*/