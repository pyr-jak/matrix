#include "matrix.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <ostream>
#include <random>
#include <numeric>
#include <vector>
#include <stdexcept>
#include <utility>

matrix::matrix() = default;

matrix::matrix(int rozmiar) {
    alokuj(rozmiar);
}

matrix::matrix(int rozmiar, const int* t) : matrix(rozmiar) {
    if (!t) throw std::invalid_argument("Pusta tablica");
    std::copy_n(t, static_cast<std::size_t>(n) * n, dane.get());
}

matrix::matrix(const matrix& m) {
    if (m.n) {
        alokuj(m.n);
        std::copy_n(m.dane.get(), static_cast<std::size_t>(n) * n, dane.get());
    }
}

void matrix::zamien(matrix& m) noexcept {
    using std::swap;
    swap(n, m.n);
    swap(pojemnosc, m.pojemnosc);
    swap(dane, m.dane);
}

matrix::matrix(matrix&& m) noexcept {
    // Zamiana przenosi takze wymiar i pojemnosc; zrodlo staje sie puste.
    zamien(m);
}

matrix& matrix::operator=(const matrix& m) {
    if (this != &m) {
        matrix kopia(m);
        zamien(kopia); // Blad alokacji pozostawia dotychczasowy obiekt bez zmian.
    }
    return *this;
}

matrix& matrix::operator=(matrix&& m) noexcept {
    if (this != &m) {
        matrix przeniesiona(std::move(m));
        zamien(przeniesiona);
    }
    return *this;
}

matrix::~matrix() = default;

matrix& matrix::alokuj(int rozmiar) {
    if (rozmiar <= 0) throw std::invalid_argument("Rozmiar musi byc dodatni");
    const auto bok = static_cast<std::size_t>(rozmiar);
    if (bok > std::numeric_limits<std::size_t>::max() / bok / sizeof(int))
        throw std::length_error("Za duza macierz");
    const auto liczba = bok * bok;
    if (liczba > pojemnosc) {
        std::unique_ptr<int[]> nowe(new int[liczba]{});
        dane = std::move(nowe);
        pojemnosc = liczba;
    }
    n = rozmiar;
    return *this;
}

void matrix::sprawdz(int x, int y) const {
    if (x < 0 || y < 0 || x >= n || y >= n)
        throw std::out_of_range("Indeks poza macierza");
}

matrix& matrix::wstaw(int x, int y, int wartosc) {
    sprawdz(x, y);
    dane[static_cast<std::size_t>(x) * n + y] = wartosc;
    return *this;
}

int matrix::pokaz(int x, int y) const {
    sprawdz(x, y);
    return dane[static_cast<std::size_t>(x) * n + y];
}

matrix& matrix::kolumna(int x, const int* t) {
    sprawdz(0, x);
    if (!t) throw std::invalid_argument("Pusta tablica");
    for (int i = 0; i < n; ++i) wstaw(i, x, t[i]);
    return *this;
}

matrix& matrix::wiersz(int y, const int* t) {
    sprawdz(y, 0);
    if (!t) throw std::invalid_argument("Pusta tablica");
    for (int j = 0; j < n; ++j) wstaw(y, j, t[j]);
    return *this;
}

matrix& matrix::dowroc() {
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            std::swap(dane[static_cast<std::size_t>(i) * n + j],
                      dane[static_cast<std::size_t>(j) * n + i]);
    return *this;
}

matrix& matrix::losuj() {
    std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> cyfra(0, 9);
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] = cyfra(generator);
    return *this;
}

matrix& matrix::losuj(int x) {
    const auto liczba = static_cast<std::size_t>(n) * n;
    if (x < 0 || static_cast<std::size_t>(x) > liczba)
        throw std::invalid_argument("Nieprawidlowa liczba losowan");
    std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> cyfra(0, 9);
    std::vector<std::size_t> miejsca(liczba);
    std::iota(miejsca.begin(), miejsca.end(), 0);
    for (std::size_t i = 0; i < static_cast<std::size_t>(x); ++i) {
        std::uniform_int_distribution<std::size_t> pozycja(i, liczba - 1);
        std::swap(miejsca[i], miejsca[pozycja(generator)]);
        dane[miejsca[i]] = cyfra(generator);
    }
    return *this;
}

matrix& matrix::diagonalna(const int* t) {
    return diagonalna_k(0, t);
}

matrix& matrix::diagonalna_k(int k, const int* t) {
    if (k <= -n || k >= n) throw std::out_of_range("Przekatna poza macierza");
    if (!t) throw std::invalid_argument("Pusta tablica");
    const int w = k < 0 ? -k : 0;
    const int kol = k > 0 ? k : 0;
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i) dane[i] = 0;
    for (int i = 0; i < n - std::abs(k); ++i) wstaw(w + i, kol + i, t[i]);
    return *this;
}

matrix& matrix::przekatna() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) wstaw(i, j, i == j);
    return *this;
}

matrix& matrix::pod_przekatna() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) wstaw(i, j, i > j);
    return *this;
}

matrix& matrix::nad_przekatna() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) wstaw(i, j, i < j);
    return *this;
}

matrix& matrix::szachownica() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) wstaw(i, j, (i + j) % 2);;
    return *this;
}

matrix operator+(int a, const matrix& m) {
    matrix wynik(m);
    for (std::size_t i = 0; i < static_cast<std::size_t>(wynik.n) * wynik.n; ++i)
        wynik.dane[i] += a;
    return wynik;
}

matrix operator*(int a, const matrix& m) {
    matrix wynik(m);
    for (std::size_t i = 0; i < static_cast<std::size_t>(wynik.n) * wynik.n; ++i)
        wynik.dane[i] *= a;
    return wynik;
}

matrix operator-(int a, const matrix& m) {
    matrix wynik(m);
    for (std::size_t i = 0; i < static_cast<std::size_t>(wynik.n) * wynik.n; ++i)
        wynik.dane[i] = a - wynik.dane[i];
    return wynik;
}

std::ostream& operator<<(std::ostream& o, const matrix& m) {
    for (int i = 0; i < m.n; ++i) {
        for (int j = 0; j < m.n; ++j) o << m.pokaz(i, j) << ' ';
        o << '\n';
    }
    return o;
}

matrix& matrix::operator+(const matrix& m) {
    if (n != m.n)
        throw std::invalid_argument("Rozne rozmiary macierzy");

    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] += m.dane[i];
    return *this;
}

matrix& matrix::operator*(const matrix& m) {
    if (n != m.n)
        throw std::invalid_argument("Rozne rozmiary macierzy");

    matrix wynik(n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wynik.dane[i * n + j] = 0;
            for (int k = 0; k < n; ++k)
                wynik.dane[i * n + j] += dane[i * n + k] * m.dane[k * n + j];
        }
    }

    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] = wynik.dane[i];

    return *this;
}

matrix& matrix::operator+(int a) {
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] += a;
    return *this;
}

matrix& matrix::operator*(int a) {
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] *= a;
    return *this;
}

matrix& matrix::operator-(int a) {
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] -= a;
    return *this;
}

matrix& matrix::operator++(int) {
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i]++;
    return *this;
}

matrix& matrix::operator--(int) {
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i]--;
    return *this;
}

matrix& matrix::operator+=(int a) {
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] += a;
    return *this;
}

matrix& matrix::operator-=(int a) {
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] -= a;
    return *this;
}

matrix& matrix::operator*=(int a) {
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] *= a;
    return *this;
}

matrix& matrix::operator()(double wartosc) {
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] += static_cast<int>(wartosc);
    return *this;
}

bool matrix::operator==(const matrix& m) const {
    if (n != m.n)
        return false;

    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        if (dane[i] != m.dane[i])
            return false;
    return true;
}

bool matrix::operator>(const matrix& m) const {
    if (n == 0 || n != m.n)
        return false;

    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        if (dane[i] <= m.dane[i])
            return false;
    return true;
}

bool matrix::operator<(const matrix& m) const {
    if (n == 0 || n != m.n)
        return false;

    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        if (dane[i] >= m.dane[i])
            return false;
    return true;
}
