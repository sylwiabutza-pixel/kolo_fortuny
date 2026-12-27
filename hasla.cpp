
#include "hasla.h"
#include <cstdlib>
#include <utility>

BazaHasel utworzBazeHasel()
{
    BazaHasel baza;

    baza["SPORT"] = {
        "PILKA NOZNA",
        "KOSZYKOWKA",
        "OLIMPIADA",
        "ROWER",
        "SIATKOWKA"
    };

    baza["INFORMATYKA"] = {
        "PROGRAMOWANIE",
        "KOMPUTER",
        "INTERNET",
        "ALGORYTM",
        "KLAWIATURA"
    };

    baza["GEOGRAFIA"] = {
        "AMERYKA",
        "AUSTRALIA",
        "HIMALAJE",
        "WISLA",
        "ATLANTYK"
    };

    return baza;
}

string losujHaslo(
    const BazaHasel& baza,
    const vector<string>& wykorzystane,
    string& kategoria
)
{
    vector<pair<string, string>> dostepneHasla;

    for (const auto& para : baza)
    {
        for (const string& haslo : para.second)
        {
            bool byloWykorzystane = false;

            for (const string& uzyte : wykorzystane)
            {
                if (haslo == uzyte)
                {
                    byloWykorzystane = true;
                    break;
                }
            }

            if (!byloWykorzystane)
            {
                dostepneHasla.push_back({para.first, haslo});
            }
        }
    }

    if (dostepneHasla.empty())
    {
        kategoria = "";
        return "";
    }

    int indeks = rand() % dostepneHasla.size();

    kategoria = dostepneHasla[indeks].first;

    return dostepneHasla[indeks].second;
}
