
#include "gracze.h"
#include <limits>
#include <cctype>

vector<Gracz> wczytajGraczy()
{
    int liczbaGraczy;

    cout << "Podaj liczbe graczy (1-3): ";

    while (!(cin >> liczbaGraczy) || liczbaGraczy < 1 || liczbaGraczy > 3)
    {
        cout << "Nieprawidlowa liczba. Podaj wartosc od 1 do 3: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Gracz> gracze;

    for (int i = 0; i < liczbaGraczy; i++)
    {
        Gracz nowyGracz;
        bool poprawneImie;

        do
        {
            poprawneImie = false;

            cout << "Podaj imie gracza " << i + 1 << ": ";
            getline(cin, nowyGracz.imie);

            // Sprawdzamy, czy imie zawiera przynajmniej jedna litere
            for (char znak : nowyGracz.imie)
            {
                if (isalpha(static_cast<unsigned char>(znak)))
                {
                    poprawneImie = true;
                    break;
                }
            }

            if (!poprawneImie)
            {
                cout << "Imie musi zawierac przynajmniej jedna litere.\n";
            }

        } while (!poprawneImie);

        nowyGracz.punkty = 0;

        gracze.push_back(nowyGracz);
    }

    return gracze;
}

void wyswietlGraczy(const vector<Gracz>& gracze)
{
    cout << "\n=== WYNIKI GRACZY ===\n";

    for (const Gracz& gracz : gracze)
    {
        cout << gracz.imie << " - " << gracz.punkty << " punktow\n";
    }
}
