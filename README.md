# 🎡 Koło Fortuny – projekt w C++

## Opis projektu

Koło Fortuny to konsolowa gra napisana w języku C++.

Gracze rywalizują, odgadując ukryte hasła przypisane do różnych kategorii. Podczas gry mogą kręcić kołem, zdobywać punkty za poprawnie odgadnięte litery lub próbować odgadnąć całe hasło.

Gra obsługuje od 1 do 3 graczy oraz od 1 do 10 rund.

## Funkcjonalności

- Obsługa od 1 do 3 graczy.
- Możliwość wyboru liczby rund.
- Losowanie haseł z trzech kategorii.
- Losowanie pól koła z punktami, polem BANKRUT i STOP.
- Odkrywanie liter w haśle.
- Możliwość odgadywania całego hasła.
- Premia 500 punktów za poprawne odgadnięcie całego hasła.
- Walidacja danych wprowadzanych przez użytkownika.
- Zapamiętywanie wykorzystanych liter.
- Brak powtarzania haseł podczas jednej gry.
- Podsumowanie wyników rund i całej gry.
- Obsługa remisów.

## Wykorzystane elementy języka C++

W projekcie wykorzystano:

- zmienne typu `int`, `bool`, `char` i `string`,
- instrukcje warunkowe `if` i `else`,
- pętle `for` i `while`,
- funkcje,
- strukturę `struct`,
- kontener `vector`,
- kontener `map`,
- instrukcję `switch`,
- losowanie liczb,
- walidację danych wejściowych.

## Struktura projektu

- `main.cpp` – główny plik programu.
- `gracze.h` i `gracze.cpp` – obsługa graczy i wyników.
- `hasla.h` i `hasla.cpp` – baza haseł i losowanie haseł.
- `kolo.h` i `kolo.cpp` – obsługa koła fortuny.
- `gra.h` i `gra.cpp` – główna logika gry.

## Kompilacja

Do skompilowania projektu wymagany jest kompilator obsługujący C++17, np. GCC.

W terminalu, w katalogu projektu, wykonaj polecenie:

```bash
g++ -std=c++17 main.cpp gracze.cpp hasla.cpp kolo.cpp gra.cpp -o kolo_fortuny
```

## Uruchomienie

Windows:

```bash
.\kolo_fortuny.exe
```

Linux:

```bash
./kolo_fortuny
```

## Instrukcja obsługi

1. Podaj liczbę graczy (od 1 do 3).
2. Wpisz imiona graczy.
3. Wybierz liczbę rund (od 1 do 10).
4. W każdej turze wybierz jedną z dostępnych opcji:
   - **1. Zakręć kołem** – losowanie punktów, BANKRUTA lub STOP.
   - **2. Odgadnij całe hasło** – próba rozwiązania hasła.
   - **3. Zakończ grę** – wcześniejsze zakończenie rozgrywki.
5. Zdobywaj punkty i sprawdź końcowy wynik.

## Autor

Projekt zaliczeniowy – programowanie w C++.