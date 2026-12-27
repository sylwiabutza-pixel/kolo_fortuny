//Struktura Gracz, dodawanie graczy, wyświetlanie wyników.
#ifndef GRACZE_H
#define GRACZE_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Gracz
{
    string imie;
    int punkty;
};

vector<Gracz> wczytajGraczy();
void wyswietlGraczy(const vector<Gracz>& gracze);

#endif