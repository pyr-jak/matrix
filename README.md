# Klasa matrix

Autorzy: **Dawid Plewa, Pyrdoł Jakub, Tymoteusz Zaczyk**. Grupa **P2**.

## Przeznaczenie i reprezentacja

`matrix` przechowuje kwadratową macierz liczb `int` w `std::unique_ptr<int[]>`.
Współrzędne liczone są od zera: pierwszy argument to wiersz, drugi to kolumna.
Indeks w buforze wynosi `wiersz * n + kolumna`.

Obiekt domyślny jest pusty. `alokuj(n)` wymaga dodatniego wymiaru.
Przy wzroście ponad pojemność tworzy nowy, wyzerowany bufor i odrzuca stare dane.
Przy wystarczającej pojemności zmienia tylko wymiar: zachowuje liniową zawartość
bufora, bez zachowywania współrzędnych. Przykładowo `alokuj(1).alokuj(2)` na
macierzy 2×2 przywraca dostęp do wszystkich czterech wcześniejszych wartości.

Konstruktor i przypisanie kopiujące tworzą niezależne kopie aktywnych elementów.
Operacje przenoszenia są `noexcept`; obiekt źródłowy staje się pusty i można go
ponownie zaalokować. Samoprzypisanie i przeniesienie do siebie zachowują dane.
Konstruktor z samym wymiarem jest `explicit`, aby liczba nie stawała się
macierzą w wyniku niejawnej konwersji.

## Operacje

- `wstaw(w,k,v)` oraz `pokaz(w,k) const` kontrolują oba indeksy.
- `wiersz(y,t)` i `kolumna(x,t)` zachowują pozostałe wartości.
- `dowroc()` transponuje macierz w miejscu.
- `losuj()` wpisuje cyfry 0–9 do wszystkich komórek.
- `losuj(x)` wybiera dokładnie `x` różnych pozycji i zachowuje pozostałe pola.
  Wylosowana cyfra może być równa poprzedniej wartości pola; `x` nie oznacza
  liczby pól, których wartość musi się zmienić. `losuj(0)` nic nie robi.
- `diagonalna(t)` oraz `diagonalna_k(k,t)` zerują pola poza wybraną przekątną.
  Dodatnie `k` oznacza przekątną nad główną, ujemne — pod główną.
- `przekatna()` tworzy macierz jednostkową. `pod_przekatna()` i
  `nad_przekatna()` wpisują jedynki odpowiednio pod i nad główną przekątną.
- `szachownica()` zaczyna się od `1` w `(0,0)`, zgodnie z dokumentacją PDF.

Tablice wejściowe przyjmowane są jako `const int*`. Wywołujący musi zapewnić
co najmniej `n*n` elementów konstruktorowi, `n` wierszowi lub kolumnie oraz
`n-|k|` przekątnej. Wskaźnik nie przekazuje długości tablicy.

## Operatory i bezpieczeństwo obliczeń

Zachowano semantykę istniejących **metod** operatorowych: `a + b`, `a * b`,
`a + liczba`, `a - liczba` i `a * liczba` **modyfikują `a`** i zwracają `matrix&`.
W szczególności `a * b` jest iloczynem macierzy, a nie mnożeniem po elementach.
Operatory z liczbą po lewej (`liczba + a`, `liczba - a`, `liczba * a`)
tworzą nowy wynik i zachowują `a`. Prawa macierz może być stała.

`+=`, `-=`, `*=` przyjmują skalar. Prefiks `++a`/`--a` zwraca referencję do
zmienionego obiektu. Postfiks `a++`/`a--` zwraca kopię **sprzed** zmiany;
naprawia to wcześniejsze zwracanie referencji do już zmienionej macierzy.

`a(wartosc)` dodaje część całkowitą argumentu `double`, obciętą w kierunku zera.
Wartości niefinitywne oraz części całkowite spoza zakresu `int` są odrzucane.
Arytmetyka kontroluje przepełnienia `int`; nie zawija wartości. W mnożeniu
kontrolowany jest każdy iloczyn i każda suma częściowa w kolejności indeksu `k`,
więc przepełnienie pośrednie także powoduje wyjątek, nawet jeśli końcowy wynik
matematyczny zmieściłby się w `int`. Błąd arytmetyczny pozostawia operand bez zmian.
Mnożenie obsługuje `a * a` oraz dwie puste macierze.

`==` porównuje wymiar i wszystkie elementy. `<`/`>` wymagają ścisłej relacji
we wszystkich odpowiadających sobie komórkach; nie są porządkiem leksykograficznym.
Dla różnych wymiarów zwracają `false`; dla dwóch pustych macierzy tylko `==`
zwraca `true`. Odczyt, porównania i wypisywanie działają także dla `const matrix`.

| Wyjątek | Przyczyna |
| --- | --- |
| `std::invalid_argument` | Niedodatni wymiar, pusty wskaźnik, błędna liczba losowań, różne wymiary działań lub błędny argument `double` |
| `std::out_of_range` | Indeks komórki albo przesunięcie przekątnej poza zakresem |
| `std::length_error` | Rozmiar tablicy przekracza zakres liczby bajtów `size_t` |
| `std::overflow_error` | Przepełnienie arytmetyki `int` |
| `std::bad_alloc` | Brak pamięci |

## Optymalizacje

Losowanie częściowe używa algorytmu Floyda zamiast tablicy wszystkich indeksów.
Dla gęstego wyboru przechowuje zbiór pominiętych pozycji. Oczekiwany czas to `O(x)`,
a pamięć pomocnicza `O(min(x,n*n-x))`; dla `x=0` koszt jest stały, dla `x=n*n`
losowane są bezpośrednio wszystkie pola. Generator jest inicjalizowany raz na wątek.

Mnożenie ma nadal złożoność `O(n³)`, ale kolejność pętli `i-k-j` przechodzi
po ciągłych wierszach prawej macierzy i wyniku. Gotowy bufor jest zamieniany
z buforem obiektu zamiast ponownego kopiowania wszystkich elementów.
Wewnętrzne pętle wypełniające korzystają z indeksów, których zakres wynika z pętli;
publiczny dostęp nadal sprawdza współrzędne.

## Budowanie i testy

Wymagany jest C++14 oraz CMake 3.16 lub nowszy. Z katalogu zawierającego źródła:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel 2
cd build
ctest --output-on-failure
./matrix
```

CTest uruchamia istniejący program z przykładami i osobny zestaw regresji.
Testy nie korzystają z `assert`, więc działają również w konfiguracji Release.
Sprawdzają kopiowanie, przenoszenie, `const`, alokację, wzorce, przekątne,
wyjątki, arytmetykę graniczną, operatory przyrostu, liczbę wybranych pól oraz
70 iloczynów porównanych z niezależnym algorytmem referencyjnym.

Bez CMake, z tego samego katalogu:

```bash
mkdir -p build
g++ -std=c++14 -Wall -Wextra -Wpedantic -Werror main.cpp matrix.cpp -o build/matrix
g++ -std=c++14 -Wall -Wextra -Wpedantic -Werror -I . tests/matrix_tests.cpp matrix.cpp -o build/matrix_tests
./build/matrix
./build/matrix_tests
```

Przykład sprawdzenia pamięci i niezdefiniowanych operacji w GCC/Clang:

```bash
g++ -std=c++14 -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined,float-cast-overflow -I . tests/matrix_tests.cpp matrix.cpp -o build/matrix_tests_sanitized
./build/matrix_tests_sanitized
```

## Dokumentacja PDF

`Dokumentacja_Matrix.pdf` opisuje wcześniejszy stan projektu. Zawarte w niej
informacje o braku definicji operatorów, liczbie 908 kontroli oraz kosztach losowania
nie odpowiadają bieżącemu kodowi. Aktualny interfejs, zachowanie i polecenia znajdują
się w tym README. Archiwum wejściowe nie zawiera źródła `.tex` ani konfiguracji Doxygen.
