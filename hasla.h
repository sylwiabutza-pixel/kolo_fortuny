//Baza haseł i kategorie.

#ifndef HASLA_H
#define HASLA_H

#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

using BazaHasel = map<string, vector<string>>;

BazaHasel utworzBazeHasel();

string losujHaslo(
    const BazaHasel& baza,
    const vector<string>& wykorzystane,
    string& kategoria
);

#endif
