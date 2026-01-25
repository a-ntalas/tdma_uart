#pragma once
#include <stdint.h>
#include <Arduino.h>

#ifndef LONG_MAX
#define LONG_MAX 2147483647L
#endif

void setPorts(Stream& tx, Stream& terminal);

void setSlot(int setter);
bool isTxSlot();
void incrementSlot();
void resetSlot();
bool slotLimit();

void txNewPacket(uint64_t packet);
void txClearPacket();
void txSendPacket();
void createPacket(int probability);
bool isTxEmpty();
void rxDatacheck();

void printPacket(uint64_t v);
void printSlot();
void printQueue();
