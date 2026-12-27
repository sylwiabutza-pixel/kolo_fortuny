//Losowanie pól koła: punkty, BANKRUT, STOP.


#ifndef KOLO_H
#define KOLO_H

#include <string>

using namespace std;

struct PoleKola
{
    int punkty;
    string nazwa;
};

PoleKola losujPoleKola();

#endif
