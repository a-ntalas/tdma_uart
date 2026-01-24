#include "tx.h"

namespace {
  constexpr int QUEUE_SIZE = 3;

  int txIndex = 0;
  int mySlot = 0; 
  int current_slot = 0;
  uint64_t txQueue[QUEUE_SIZE] = {0};
  uint64_t rxQueue[QUEUE_SIZE] = {0};

  Stream* data = nullptr;
  Stream* terminal = nullptr;
}

void setPorts(Stream& tx, Stream& term)
{
    data = &tx;
    terminal = &term;
}

void setSlot(int setter)
{
    mySlot = setter;
}

bool isTxSlot()
{
    return (current_slot == mySlot);
}

void incrementSlot()
{
    if (mySlot == 0) current_slot = (current_slot+1) % 3;   // only for master (slot 0 is considered master)
    else current_slot++;
}

void resetSlot()
{
    current_slot = 0;
}

void txNewPacket(uint64_t packet)
{
  if (txIndex >= QUEUE_SIZE)
  { 
    terminal->print("TX is full. Packet discarded\n");
    return;
  }

  txQueue[txIndex] = packet;
  terminal->print("Packet added to TX[");
  terminal->print(txIndex);
  terminal->print("]\n");
  txIndex++;
}

void txClearPacket()
{
  if (txIndex <= 0)
    return;

  txIndex--;

  for (int i = 0; i < txIndex; ++i)
    txQueue[i] = txQueue[i + 1];

  txQueue[txIndex] = 0;
}

void createPacket(int probability)
{
    int seed = random(99);
    if (seed < probability) {;}
    else
    {
        uint64_t msb = ((uint64_t) random(LONG_MAX)) << 32;
        uint64_t lsb = (uint64_t) random(LONG_MAX);
        uint64_t packet = msb | lsb;
        terminal->print("\nCreated new packet: ");
        printPacket(packet);
        txNewPacket(packet);
    }
}

void txSendPacket()
{
    uint64_t packet = txQueue[0];
    data->write((uint8_t *)&txQueue[0], sizeof(uint64_t));      // Send
    data->flush();                                          // Wait till TX has finished sending
    while(data->available()) data->read();                // Read RX to discard echoed transmissions
    txClearPacket();
    terminal->print("Sent ");
    printPacket(packet);
    terminal->println();
}

bool isTxEmpty()
{
  return txIndex == 0;
}

// Print a single 64-bit packet in hex
void printPacket(uint64_t v)
{
    terminal->print("0x");
    for (int i = 60; i >= 0; i -= 4)
    {
        terminal->print((uint8_t)((v >> i) & 0xF), HEX);
    }
    terminal->println();
}

// Print TX and RX queues
void printQueue()
{
    for (int i = 0; i < QUEUE_SIZE; ++i)
    {
        terminal->print("TX[");
        terminal->print(i);
        terminal->print("] ");
        printPacket(txQueue[i]);
    }

    for (int i = 0; i < QUEUE_SIZE; ++i)
    {
        terminal->print("RX[");
        terminal->print(i);
        terminal->print("] ");
        printPacket(rxQueue[i]);
    }
}

void printSlot()
{
    terminal->print("\n i = ");
    terminal->print(current_slot);
    terminal->println();
}

void rxDatacheck()
{
    if(data->available() >= 8)
    {
        for(int i = QUEUE_SIZE - 1 ; i > 0 ; i--)
        {
            rxQueue[i] = rxQueue[i-1];
        }
        data->readBytes((uint8_t *)&rxQueue[0],8);
        terminal->print("Received Packet from User ");
        terminal->print(current_slot + 1);
        terminal->print(": ");
        printPacket(rxQueue[0]);
    }
}
