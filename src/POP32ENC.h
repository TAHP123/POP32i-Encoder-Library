//------------------------------------------------------------------------------------------------//
// POP32ENC Encoder Library (Pins A0-A7, B0, 22, 23)
//------------------------------------------------------------------------------------------------//
#ifndef _POP32ENC_H_
#define _POP32ENC_H_

#include "Arduino.h"

// Encoder pins
#define ENC_PIN_0   PA0
#define ENC_PIN_1   PA1
#define ENC_PIN_2   PA2
#define ENC_PIN_3   PA3
#define ENC_PIN_4   PA4
#define ENC_PIN_5   PA5
#define ENC_PIN_6   PA6
#define ENC_PIN_7   PA7
#define ENC_PIN_8   PB0
#define ENC_PIN_22  22
#define ENC_PIN_23  23

volatile unsigned int encCnt[11];
volatile bool attached[11];

// ISR
void enc0Changed()  { encCnt[0]++; }
void enc1Changed()  { encCnt[1]++; }
void enc2Changed()  { encCnt[2]++; }
void enc3Changed()  { encCnt[3]++; }
void enc4Changed()  { encCnt[4]++; }
void enc5Changed()  { encCnt[5]++; }
void enc6Changed()  { encCnt[6]++; }
void enc7Changed()  { encCnt[7]++; }
void enc8Changed()  { encCnt[8]++; }
void enc22Changed() { encCnt[9]++; }
void enc23Changed() { encCnt[10]++; }

int getIndex(int pin)
{
    switch(pin)
    {
        case 0:  return 0;
        case 1:  return 1;
        case 2:  return 2;
        case 3:  return 3;
        case 4:  return 4;
        case 5:  return 5;
        case 6:  return 6;
        case 7:  return 7;
        case 8:  return 8;
        case 22: return 9;
        case 23: return 10;
    }
    return -1;
}

int getGPIO(int pin)
{
    switch(pin)
    {
        case 0: return ENC_PIN_0;
        case 1: return ENC_PIN_1;
        case 2: return ENC_PIN_2;
        case 3: return ENC_PIN_3;
        case 4: return ENC_PIN_4;
        case 5: return ENC_PIN_5;
        case 6: return ENC_PIN_6;
        case 7: return ENC_PIN_7;
        case 8: return ENC_PIN_8;
        case 22: return 22;
        case 23: return 23;
    }
    return -1;
}

void (*isrTable[])() =
{
    enc0Changed,
    enc1Changed,
    enc2Changed,
    enc3Changed,
    enc4Changed,
    enc5Changed,
    enc6Changed,
    enc7Changed,
    enc8Changed,
    enc22Changed,
    enc23Changed
};

unsigned int encoder(int pin)
{
    int idx = getIndex(pin);
    if(idx < 0) return 0;

    if(!attached[idx])
    {
        attached[idx] = true;
        encCnt[idx] = 0;

        pinMode(getGPIO(pin), INPUT_PULLUP);
        attachInterrupt(
            digitalPinToInterrupt(getGPIO(pin)),
            isrTable[idx],
            CHANGE
        );
    }

    return encCnt[idx];
}

void encoder(int pin, int preload)
{
    int idx = getIndex(pin);
    if(idx < 0) return;

    if(!attached[idx])
    {
        attached[idx] = true;

        pinMode(getGPIO(pin), INPUT_PULLUP);
        attachInterrupt(
            digitalPinToInterrupt(getGPIO(pin)),
            isrTable[idx],
            CHANGE
        );
    }

    encCnt[idx] = preload;
}

unsigned int readEnc(int pin)
{
    int idx = getIndex(pin);
    if(idx < 0) return 0;
    return encCnt[idx];
}

void resetEnc(int pin)
{
    int idx = getIndex(pin);
    if(idx < 0) return;
    encCnt[idx] = 0;
}

#endif
