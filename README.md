# Klasa matrix

Autorzy: **Dawid Plewa, Pyrdoł Jakub, Tymoteusz Zaczyk**. Grupa **P2**.

## Przeznaczenie

`matrix` przechowuje kwadratową tablicę liczb int w `std::unique_ptr<int[]>`.
Udostępnia konstrukcję i głębokie kopiowanie, alokację, dostęp do komórek,
wiersze i kolumny, transpozycję, losowanie, przekątne i wzorce.

## Reprezentacja

`n` jest wymiarem, `pojemnosc` liczbą zaalokowanych elementów, a `dane`
właścicielem bufora. Współrzędne liczone są od zera. Indeks wynosi `x*n+y`.
`alokuj` przy wzroście ponad pojemność tworzy nową wyzerowaną tablicę.
Przy wystarczającej pojemności zmienia tylko n i pozostawia zawartość bufora.

## Metody

- `wstaw(x,y,wartosc)` i `pokaz(x,y)` kontrolują oba indeksy.
- `wiersz(y,t)` i `kolumna(x,t)` zachowują pozostałe wartości.
- `dowroc()` transponuje macierz w miejscu.
- `losuj()` wpisuje cyfry 0..9 do wszystkich komórek.
- `losuj(x)` wybiera x różnych miejsc i zachowuje inne wartości.
- `diagonalna(t)` oraz `diagonalna_k(k,t)` zerują komórki poza przekątną.
- `przekatna()`, `pod_przekatna()` i `nad_przekatna()` stosują relacje indeksów.
- `szachownica()` używa `(i+j+1)%2` i rozpoczyna się od 1.

Tablice wejściowe muszą mieć wymaganą długość; wskaźnik nie przekazuje tej
informacji. Pusty wskaźnik, niepoprawne indeksy i rozmiary powodują wyjątki.
Nagłówek zawiera także deklaracje operatorów bez definicji. Nie należą one
do działających operacji klasy.

## Budowanie

Projekt wymaga C++14 i CMake 3.16 lub nowszego. Z katalogu głównego:

```bash
cmake -S kod -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j2
./build/matrix
```

Program główny wykonuje 908 kontroli, w tym 900 sprawdzeń zakresu cyfr
w macierzy 30×30. Dla poprawnego wykonania wypisuje `OK`.

## Dokumentacja

Raport: `Dokumentacja_Matrix.pdf`. Źródło: `Dokumentacja_Matrix.tex`.
Dokumentacja API: `doxygen/html/index.html`.

Generowanie API: `doxygen Doxyfile`.
Raport: trzy wywołania `xelatex Dokumentacja_Matrix.tex` w katalogu głównym.
