
#include "kolo.h"
#include <cstdlib>

PoleKola losujPoleKola()
{
    PoleKola pole;

    int los = rand() % 12;

    switch (los)
    {
        case 0:
            pole.punkty = 100;
            break;

        case 1:
            pole.punkty = 200;
            break;

        case 2:
            pole.punkty = 300;
            break;

        case 3:
            pole.punkty = 400;
            break;

        case 4:
            pole.punkty = 500;
            break;

        case 5:
            pole.punkty = 600;
            break;

        case 6:
            pole.punkty = 700;
            break;

        case 7:
            pole.punkty = 800;
            break;

        case 8:
            pole.punkty = 900;
            break;

        case 9:
            pole.punkty = 1000;
            break;

        case 10:
            pole.punkty = 0;
            pole.nazwa = "BANKRUT";
            return pole;

        case 11:
            pole.punkty = 0;
            pole.nazwa = "STOP";
            return pole;
    }

    pole.nazwa = "PUNKTY";

    return pole;
}
