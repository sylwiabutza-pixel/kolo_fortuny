
#include "gra.h"
#include "gracze.h"
#include "hasla.h"
#include "kolo.h"

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <cctype>

using namespace std;

// Zamiana tekstu na wielkie litery
string naWielkieLitery(string tekst)
{
    for (char& znak : tekst)
    {
        znak = toupper(static_cast<unsigned char>(znak));
    }

    return tekst;
}

// Usuwanie spacji z poczatku i konca tekstu
string usunSpacje(string tekst)
{
    size_t poczatek = tekst.find_first_not_of(" \t\r\n");

    if (poczatek == string::npos)
    {
        return "";
    }

    size_t koniec = tekst.find_last_not_of(" \t\r\n");

    return tekst.substr(poczatek, koniec - poczatek + 1);
}

// Wyswietlanie menu gracza
void wyswietlMenu()
{
    cout << "\nCo chcesz zrobic?\n";
    cout << "1. Zakrec kolem\n";
    cout << "2. Odgadnij cale haslo\n";
    cout << "3. Zakoncz gre\n";
    cout << "Twoj wybor: ";
}

// Pobieranie i sprawdzanie opcji menu
int wczytajOpcjeMenu()
{
    int opcja;
    string reszta;

    while (true)
    {
        if (cin >> opcja)
        {
            getline(cin, reszta);

            if (usunSpacje(reszta).empty() && opcja >= 1 && opcja <= 3)
            {
                return opcja;
            }
        }
        else
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Nieprawidlowa opcja. Wybierz 1, 2 lub 3: ";
    }
}

// Przejscie do nastepnego gracza
int nastepnyGracz(int indeksGracza, int liczbaGraczy)
{
    return (indeksGracza + 1) % liczbaGraczy;
}

// Jedna runda dla wszystkich graczy
// true oznacza kontynuowanie gry
// false oznacza zakonczenie calej gry
bool rozegrajRunde(
    vector<Gracz>& gracze,
    const string& haslo,
    const string& kategoria,
    int numerRundy,
    int liczbaRund
)
{
    // Na poczatku wszystkie litery sa ukryte
    string odkryte(haslo.size(), '_');

    // Spacje w hasle sa widoczne od poczatku
    for (int i = 0; i < (int)haslo.size(); i++)
    {
        if (haslo[i] == ' ')
        {
            odkryte[i] = ' ';
        }
    }

    // Wykorzystane litery sa wspolne dla wszystkich graczy
    vector<char> uzyteLitery;

    // Punkty zdobyte przez graczy w aktualnej rundzie
    vector<int> punktyWRundzie(gracze.size(), 0);

    bool koniecRundy = false;
    bool koniecGry = false;

    int indeksGracza = 0;

    // Informacje na poczatku rundy
    cout << "\n====================================\n";
    cout << "           RUNDA " << numerRundy
         << " / " << liczbaRund << endl;
    cout << "====================================\n";

    cout << "\nKategoria: " << kategoria << endl;
    cout << "Haslo: " << odkryte << endl;

    cout << "\nAktualne wyniki:\n";
    wyswietlGraczy(gracze);

    // Glowna petla rundy
    while (!koniecRundy && !koniecGry)
    {
        Gracz& gracz = gracze[indeksGracza];

        cout << "\n====================================\n";
        cout << "TURA GRACZA: " << gracz.imie << endl;
        cout << "Punkty w tej rundzie: "
             << punktyWRundzie[indeksGracza] << endl;
        cout << "Haslo: " << odkryte << endl;
        // Wyswietlanie liter wykorzystanych w rundzie
cout << "Wykorzystane litery: ";

if (uzyteLitery.empty())
{
    cout << "Brak";
}
else
{
    for (char litera : uzyteLitery)
    {
        cout << litera << " ";
    }
}

cout << endl;

        wyswietlMenu();

        int opcja = wczytajOpcjeMenu();

        // OPCJA 3 - zakonczenie calej gry
        if (opcja == 3)
        {
            cout << "\nGra zostala zakonczona przez gracza.\n";
            koniecGry = true;
            break;
        }

        // OPCJA 2 - odgadywanie calego hasla
        if (opcja == 2)
        {
            string odpowiedz;

            cout << "Podaj cale haslo: ";
            getline(cin, odpowiedz);

            odpowiedz = naWielkieLitery(usunSpacje(odpowiedz));

            if (odpowiedz.empty())
            {
                cout << "Nie podano hasla. Sprobuj ponownie.\n";
                continue;
            }

            if (odpowiedz == haslo)
            {
               if (odpowiedz == haslo)
{
    cout << "\nBRAWO! HASLO ZOSTALO ODGADNIETE!\n";
    cout << "Prawidlowe haslo: " << haslo << endl;

    int premia = 500;

    punktyWRundzie[indeksGracza] += premia;

    cout << "Premia za odgadniecie hasla: "
         << premia << " punktow!\n";

    cout << "Laczna liczba punktow w tej rundzie: "
         << punktyWRundzie[indeksGracza] << endl;

    koniecRundy = true;
}
            }
            else
            {
                cout << "Niestety, to nie jest prawidlowe haslo.\n";
                cout << "Koniec Twojej tury.\n";

                indeksGracza = nastepnyGracz(
                    indeksGracza,
                    gracze.size()
                );
            }

            continue;
        }

        // OPCJA 1 - krecenie kolem
        if (opcja == 1)
        {
            cout << "\nKolo sie kreci...\n";

            PoleKola pole = losujPoleKola();

            cout << "Wylosowano: " << pole.nazwa;

            if (pole.nazwa == "PUNKTY")
            {
                cout << " (" << pole.punkty << " punktow)";
            }

            cout << endl;

            // BANKRUT
            if (pole.nazwa == "BANKRUT")
            {
             cout << "\nBANKRUT! Tracisz punkty zdobyte w tej rundzie.\n";

            int utraconePunkty = punktyWRundzie[indeksGracza];

            punktyWRundzie[indeksGracza] = 0;

            cout << "Utracone punkty: " << utraconePunkty << endl;

            cout << "Punkty zachowane z poprzednich rund: "
            << gracz.punkty << endl;

            cout << "Koniec Twojej tury.\n";

             indeksGracza = nastepnyGracz(
             indeksGracza,
             gracze.size()
             );

             continue;
            }
            // STOP
            if (pole.nazwa == "STOP")
            {
                cout << "STOP! Koniec Twojej tury.\n";

                indeksGracza = nastepnyGracz(
                    indeksGracza,
                    gracze.size()
                );

                continue;
            }
// Pobieranie i sprawdzanie pojedynczej litery
string odpowiedz;
char litera;

while (true)
{
    cout << "Podaj jedna litere: ";
    getline(cin, odpowiedz);

    odpowiedz = naWielkieLitery(usunSpacje(odpowiedz));

    // Sprawdzamy, czy podano dokladnie jeden znak
    if (odpowiedz.size() != 1)
    {
        cout << "Musisz podac dokladnie jedna litere.\n";
        continue;
    }

    litera = odpowiedz[0];

    // Sprawdzamy, czy znak jest litera alfabetu A-Z
    if (litera < 'A' || litera > 'Z')
    {
        cout << "Nieprawidlowy znak. Podaj litere od A do Z.\n";
        continue;
    }

    // Sprawdzamy, czy litera byla juz wykorzystana
    bool powtorzona = false;

    for (char uzyta : uzyteLitery)
    {
        if (uzyta == litera)
        {
            powtorzona = true;
            break;
        }
    }

    if (powtorzona)
    {
        cout << "Litera " << litera
             << " byla juz wykorzystana.\n";
        cout << "Podaj inna litere.\n";
        continue;
    }

    // Dodajemy poprawna litere do wykorzystanych
    uzyteLitery.push_back(litera);

    break;
}

            int liczbaTrafien = 0;

            // Sprawdzamy wszystkie wystapienia litery
            for (int i = 0; i < (int)haslo.size(); i++)
            {
                if (haslo[i] == litera)
                {
                    odkryte[i] = litera;
                    liczbaTrafien++;
                }
            }

            // Poprawna litera
            if (liczbaTrafien > 0)
            {
                int zdobytePunkty = pole.punkty * liczbaTrafien;

                punktyWRundzie[indeksGracza] += zdobytePunkty;

                cout << "\nDobra odpowiedz!\n";
                cout << "Litera wystepuje "
                     << liczbaTrafien << " razy.\n";

                cout << "Zdobywasz "
                     << zdobytePunkty << " punktow.\n";

                cout << "Haslo: " << odkryte << endl;

                cout << "Zachowujesz kolejke.\n";

                // Sprawdzamy, czy odkryto cale haslo
                if (odkryte == haslo)
                {
                    cout << "\nBRAWO! ODKRYTO CALE HASLO!\n";
                    koniecRundy = true;
                }
            }
            else
            {
                cout << "Nie ma takiej litery.\n";
                cout << "Koniec Twojej tury.\n";

                indeksGracza = nastepnyGracz(
                    indeksGracza,
                    gracze.size()
                );
            }
        }
    }

    // Dodawanie punktow do ogolnego wyniku
    cout << "\n========== WYNIKI RUNDY ==========\n";

    for (int i = 0; i < (int)gracze.size(); i++)
    {
        gracze[i].punkty += punktyWRundzie[i];

        cout << gracze[i].imie << ": "
             << punktyWRundzie[i] << " punktow w rundzie\n";
    }
// Ustalenie najlepszego wyniku rundy
int najlepszyWynik = punktyWRundzie[0];

for (int i = 1; i < (int)punktyWRundzie.size(); i++)
{
    if (punktyWRundzie[i] > najlepszyWynik)
    {
        najlepszyWynik = punktyWRundzie[i];
    }
}

// Wyswietlenie zwyciezcy rundy lub remisu
cout << "\n=== NAJLEPSZY WYNIK RUNDY ===\n";

if (najlepszyWynik == 0)
{
    cout << "Zaden gracz nie zdobyl punktow w tej rundzie.\n";
}
else
{
    for (int i = 0; i < (int)gracze.size(); i++)
    {
        if (punktyWRundzie[i] == najlepszyWynik)
        {
            cout << gracze[i].imie
                 << " - " << najlepszyWynik
                 << " punktow!\n";
        }
    }
}
    if (koniecGry)
    {
        return false;
    }

    return true;
}

// Rozpoczecie calej gry
void rozpocznijGre()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    cout << "====================================\n";
    cout << "             KOLO FORTUNY\n";
    cout << "====================================\n";

    vector<Gracz> gracze = wczytajGraczy();

    int liczbaRund;
    string reszta;

    cout << "\nPodaj liczbe rund (1-10): ";

    while (true)
    {
        if (cin >> liczbaRund)
        {
            getline(cin, reszta);

            if (usunSpacje(reszta).empty() &&
                liczbaRund >= 1 && liczbaRund <= 10)
            {
                break;
            }
        }
        else
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Nieprawidlowa liczba. Podaj wartosc od 1 do 10: ";
    }

    BazaHasel baza = utworzBazeHasel();

    // Lista hasel wykorzystanych podczas calej gry
    vector<string> wykorzystaneHasla;

    bool graTrwa = true;

    // Kolejne rundy
    for (int runda = 1; runda <= liczbaRund && graTrwa; runda++)
    {
        string kategoria;

        // Losujemy jedno haslo dla wszystkich graczy
        string haslo = losujHaslo(
            baza,
            wykorzystaneHasla,
            kategoria
        );

        if (haslo.empty())
        {
            cout << "Brak dostepnych hasel. Koniec gry.\n";
            break;
        }

        wykorzystaneHasla.push_back(haslo);

        graTrwa = rozegrajRunde(
            gracze,
            haslo,
            kategoria,
            runda,
            liczbaRund
        );

        if (graTrwa)
        {
            cout << "\n========== TABELA WYNIKOW ==========\n";
            wyswietlGraczy(gracze);
        }
    }

    // Podsumowanie calej gry
    cout << "\n====================================\n";
    cout << "             KONIEC GRY\n";
    cout << "====================================\n";

    wyswietlGraczy(gracze);

    // Ustalenie najwyzszego wyniku
    int najwyzszyWynik = gracze[0].punkty;

    for (const Gracz& gracz : gracze)
    {
        if (gracz.punkty > najwyzszyWynik)
        {
            najwyzszyWynik = gracz.punkty;
        }
    }

    // Wyswietlenie zwyciezcy lub zwyciezcow
    cout << "\nZWYCIEZCA GRY:\n";

    for (const Gracz& gracz : gracze)
    {
        if (gracz.punkty == najwyzszyWynik)
        {
            cout << gracz.imie << " - "
                 << gracz.punkty << " punktow\n";
        }
    }
}
