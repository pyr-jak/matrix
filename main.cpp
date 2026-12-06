#include "matrix.h"
#include <iostream>
#include <stdexcept>

void sprawdz(bool warunek) {
    if (!warunek)
        throw std::runtime_error("Test nie przeszedl");
}

int main() {
    try {
        constexpr int n = 30;
        int t[n * n];
        int r[n];

        for (int i = 0; i < n * n; ++i)
            t[i] = i + 1;

        for (int i = 0; i < n; ++i)
            r[i] = i + 5;

        // Konstruktory i alokacja.
        matrix pusta;
        pusta.alokuj(n);
        sprawdz(pusta.pokaz(0, 0) == 0);

        matrix a(n, t);
        matrix b(a);
        matrix c(n);

        // Wstawianie, odczyt i niezaleznosc kopii.
        a.wstaw(1, 1, 8);
        sprawdz(a.pokaz(1, 1) == 8);
        sprawdz(b.pokaz(1, 1) == t[n + 1]);

        // int + matrix.
        matrix suma = 3 + b;
        sprawdz(suma.pokaz(0, 0) == 4);
        sprawdz(suma.pokaz(n - 1, n - 1) == t[n * n - 1] + 3);
        sprawdz(b.pokaz(0, 0) == 1);

        // Wiersz i kolumna.
        a.wiersz(0, r);
        sprawdz(a.pokaz(0, n - 1) == r[n - 1]);

        a.kolumna(1, r);
        sprawdz(a.pokaz(1, 1) == r[1]);

        // Transpozycja.
        a.wstaw(0, 1, 7).wstaw(1, 0, 9);
        a.dowroc();
        sprawdz(a.pokaz(0, 1) == 9);
        sprawdz(a.pokaz(1, 0) == 7);

        // Losowanie wszystkich elementow.
        c.losuj();
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                sprawdz(c.pokaz(i, j) >= 0 && c.pokaz(i, j) <= 9);

        // Losowanie dokladnie 10 roznych pozycji.
        matrix losowa(n);
        losowa -= 1;
        losowa.losuj(10);

        int zmienione = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                int wartosc = losowa.pokaz(i, j);
                sprawdz(wartosc >= -1 && wartosc <= 9);
                if (wartosc != -1)
                    ++zmienione;
            }
        }
        sprawdz(zmienione == 10);

        // Przekatne.
        a.diagonalna(r);
        sprawdz(a.pokaz(0, 0) == r[0]);
        sprawdz(a.pokaz(n - 1, n - 1) == r[n - 1]);
        sprawdz(a.pokaz(0, 1) == 0);

        a.diagonalna_k(1, r);
        sprawdz(a.pokaz(0, 1) == r[0]);
        sprawdz(a.pokaz(0, 0) == 0);

        a.diagonalna_k(-1, r);
        sprawdz(a.pokaz(1, 0) == r[0]);
        sprawdz(a.pokaz(0, 1) == 0);

        // Macierz jednostkowa.
        a.przekatna();
        sprawdz(a.pokaz(0, 0) == 1);
        sprawdz(a.pokaz(n - 1, n - 1) == 1);
        sprawdz(a.pokaz(0, 1) == 0);

        // Elementy pod przekatna.
        a.pod_przekatna();
        sprawdz(a.pokaz(1, 0) == 1);
        sprawdz(a.pokaz(0, 1) == 0);
        sprawdz(a.pokaz(0, 0) == 0);

        // Elementy nad przekatna.
        a.nad_przekatna();
        sprawdz(a.pokaz(0, 1) == 1);
        sprawdz(a.pokaz(1, 0) == 0);
        sprawdz(a.pokaz(0, 0) == 0);

        // Szachownica.
        a.szachownica();
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                sprawdz(a.pokaz(i, j) == (i % 2 == j % 2));

        // Dodawanie i mnozenie macierzy.
        matrix x(n), y(n);
        x += 2;
        y += 3;

        x + y;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                sprawdz(x.pokaz(i, j) == 5);

        x * y;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                sprawdz(x.pokaz(i, j) == 15 * n);

        // int * matrix oraz int - matrix.
        matrix iloczyn = 4 * y;
        matrix roznica = 4 - y;
        sprawdz(iloczyn.pokaz(0, 0) == 12);
        sprawdz(roznica.pokaz(0, 0) == 1);
        sprawdz(y.pokaz(0, 0) == 3);

        // Operatory skalarne.
        y + 2;
        sprawdz(y.pokaz(0, 0) == 5);

        y * 3;
        sprawdz(y.pokaz(0, 0) == 15);

        y - 4;
        sprawdz(y.pokaz(0, 0) == 11);

        y++;
        sprawdz(y.pokaz(0, 0) == 12);

        y--;
        sprawdz(y.pokaz(0, 0) == 11);

        y += 1;
        sprawdz(y.pokaz(0, 0) == 12);

        y -= 2;
        sprawdz(y.pokaz(0, 0) == 10);

        y *= 2;
        sprawdz(y.pokaz(0, 0) == 20);

        // Dodawanie czesci calkowitej.
        y(2.9);
        sprawdz(y.pokaz(0, 0) == 22);

        y(-1.9);
        sprawdz(y.pokaz(0, 0) == 21);

        // Porownania.
        matrix kopia(y);
        sprawdz(y == kopia);
        sprawdz(!(y > kopia) && !(y < kopia));

        kopia += 1;
        sprawdz(kopia > y);
        sprawdz(y < kopia);
        sprawdz(!(y == kopia));

        matrix pusta1, pusta2;
        sprawdz(pusta1 == pusta2);
        sprawdz(!(pusta1 > pusta2));
        sprawdz(!(pusta1 < pusta2));

        // Odrzucanie roznych rozmiarow.
        matrix inna(n + 1);
        bool odrzucono = false;

        try {
            x + inna;
        } catch (const std::invalid_argument&) {
            odrzucono = true;
        }
        sprawdz(odrzucono);

        odrzucono = false;
        try {
            x * inna;
        } catch (const std::invalid_argument&) {
            odrzucono = true;
        }
        sprawdz(odrzucono);

        sprawdz(!(x == inna));
        sprawdz(!(x > inna));
        sprawdz(!(x < inna));

        // Wypisywanie macierzy.
        std::cout << "Szachownica 30x30:\n" << a;
        std::cout << "\nWszystkie testy przeszly poprawnie.\n";

        return 0;
    } catch (const std::exception& blad) {
        std::cerr << "BLAD: " << blad.what() << '\n';
        return 1;
    }
}
