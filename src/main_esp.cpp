#include <Arduino.h>
#include "tx.h"

#include <esp32-hal.h>              // portMUX_TYPE, portENTER_CRITICAL_ISR
#include <esp32-hal-timer.h>        // hw_timer_t, timerBegin
#include "freertos/FreeRTOS.h"      // FreeRTOS base types
#include "freertos/semphr.h"        // SemaphoreHandle_t, xSemaphoreCreateBinary

#define SYNC 2
#define EN   15

hw_timer_t *timer = nullptr;
volatile SemaphoreHandle_t timerSemaphore;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

volatile uint32_t isrCounter = 0;
volatile uint32_t lastIsrAt = 0;

void ARDUINO_ISR_ATTR onTimer() {
  // Increment the counter and set the time of ISR
  portENTER_CRITICAL_ISR(&timerMux);
  isrCounter = isrCounter + 1;
  lastIsrAt = millis();
  portEXIT_CRITICAL_ISR(&timerMux);
  // Give a semaphore that we can check in the loop
  xSemaphoreGiveFromISR(timerSemaphore, NULL);
  // It is safe to use digitalRead/Write here if you want to toggle an output
}

int i = 0;

void setup() {
  pinMode(SYNC, OUTPUT);                        // SYNC pulse
  pinMode(EN, OUTPUT);
  Serial.begin(9600);                           // Establish PC communication
  Serial2.begin(9600,SERIAL_8N1,16, 17);        // Gain access to the data bus (RX = 16, TX = 17)
  digitalWrite(EN, 0);
  setPorts(Serial2, Serial);
  timerSemaphore = xSemaphoreCreateBinary();    // Create semaphore to inform us when the timer has fired
  timer = timerBegin(0, 80, true);              // Set timer frequency to 1MHz
  timerAttachInterrupt(timer, &onTimer, true);  // Attach onTimer function to our timer.
  timerAlarmWrite(timer, 8000000, true);        // Slot lasts 25 ms. Repeat the alarm (third parameter) with unlimited count = 0 (fourth parameter).
  timerAlarmEnable(timer);
  delay(2000);
  timerStart(timer);
}

void loop() {
  rxDatacheck(); // Always check for received data

  if (xSemaphoreTake(timerSemaphore, 0) == pdTRUE) {    // Timer has fired

  uint32_t isrCount = 0, isrTime = 0;
    // Read the interrupt count and time
    portENTER_CRITICAL(&timerMux);
    isrCount = isrCounter;
    isrTime = lastIsrAt;
    portEXIT_CRITICAL(&timerMux);
    Serial.print("\nonTimer no. ");
    Serial.print(isrCount);
    Serial.print(" at ");
    Serial.print(isrTime);
    Serial.println(" ms");

    createPacket(50);

    if(i==0)      //SLOT 0 (master) 
    {
      digitalWrite(SYNC,1);    //send SYNC pulse
      digitalWrite(EN, 1);

      // delay(1000);                //ensure pulse is not lost (TEMPORARY)
      if(isTxEmpty()){;}       // tx buffer is empty
      else 
      {
        txSendPacket();
      }

    }
    printSlot(i);
    i = (i+1) % 3;
    digitalWrite(SYNC,0);
    printQueue();
  }
}