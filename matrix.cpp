#include "matrix.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <ostream>
#include <random>
#include <unordered_set>
#include <stdexcept>
#include <utility>

namespace {
std::mt19937& generator_losowy() {
    // Inicjalizacja raz na watek; kolejne wywolania kontynuuja stan generatora.
    static thread_local std::mt19937 generator(std::random_device{}());
    return generator;
}

int dodaj(int a, int b) {
    const int min = std::numeric_limits<int>::min();
    const int max = std::numeric_limits<int>::max();
    if ((b > 0 && a > max - b) || (b < 0 && a < min - b))
        throw std::overflow_error("Przepelnienie dodawania");
    return a + b;
}

int odejmij(int a, int b) {
    const int min = std::numeric_limits<int>::min();
    const int max = std::numeric_limits<int>::max();
    if ((b > 0 && a < min + b) || (b < 0 && a > max + b))
        throw std::overflow_error("Przepelnienie odejmowania");
    return a - b;
}

int pomnoz(int a, int b) {
    const int min = std::numeric_limits<int>::min();
    const int max = std::numeric_limits<int>::max();
    if ((a > 0 && ((b > 0 && a > max / b) || (b < 0 && b < min / a))) ||
        (a < 0 && ((b > 0 && a < min / b) || (b < 0 && a < max / b))))
        throw std::overflow_error("Przepelnienie mnozenia");
    return a * b;
}

using Operacja = int (*)(int, int);
void zastosuj(int* dane, std::size_t liczba, int a, Operacja operacja) {
    // Najpierw walidacja calej operacji: blad nie moze zmienic czesci macierzy.
    for (std::size_t i = 0; i < liczba; ++i) operacja(dane[i], a);
    for (std::size_t i = 0; i < liczba; ++i) dane[i] = operacja(dane[i], a);
}
}

matrix::matrix() = default;

matrix::matrix(int rozmiar) {
    alokuj(rozmiar);
}

matrix::matrix(int rozmiar, const int* t) {
    // Odrzucenie pustego wejscia nie wymaga alokowania macierzy.
    if (!t) throw std::invalid_argument("Pusta tablica");
    alokuj(rozmiar);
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
    for (int i = 0; i < n; ++i) dane[static_cast<std::size_t>(i) * n + x] = t[i];
    return *this;
}

matrix& matrix::wiersz(int y, const int* t) {
    sprawdz(y, 0);
    if (!t) throw std::invalid_argument("Pusta tablica");
    std::copy_n(t, n, dane.get() + static_cast<std::size_t>(y) * n);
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
    if (n == 0) return *this;
    auto& generator = generator_losowy();
    std::uniform_int_distribution<int> cyfra(0, 9);
    for (std::size_t i = 0; i < static_cast<std::size_t>(n) * n; ++i)
        dane[i] = cyfra(generator);
    return *this;
}

matrix& matrix::losuj(int x) {
    const auto liczba = static_cast<std::size_t>(n) * n;
    if (x < 0 || static_cast<std::size_t>(x) > liczba)
        throw std::invalid_argument("Nieprawidlowa liczba losowan");
    if (x == 0) return *this;
    if (static_cast<std::size_t>(x) == liczba) return losuj();

    auto& generator = generator_losowy();
    std::uniform_int_distribution<int> cyfra(0, 9);
    const auto wybrane = static_cast<std::size_t>(x);
    const bool dopelnienie = wybrane > liczba / 2;
    const auto probka = dopelnienie ? liczba - wybrane : wybrane;
    std::unordered_set<std::size_t> miejsca;
    miejsca.reserve(probka);
    // Floyd losuje bez powtorzen. Dla gestej probki pamietamy tylko pominiete
    // pozycje: pamiec O(min(x, n*n-x)), oczekiwany czas calej metody O(x).
    for (std::size_t j = liczba - probka; j < liczba; ++j) {
        std::uniform_int_distribution<std::size_t> pozycja(0, j);
        if (!miejsca.insert(pozycja(generator)).second) miejsca.insert(j);
    }
    // Dopiero po wszystkich alokacjach zmieniamy macierz.
    if (dopelnienie) {
        for (std::size_t i = 0; i < liczba; ++i)
            if (miejsca.count(i) == 0) dane[i] = cyfra(generator);
    } else {
        for (auto indeks : miejsca) dane[indeks] = cyfra(generator);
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
    for (int i = 0; i < n - std::abs(k); ++i)
        dane[static_cast<std::size_t>(w + i) * n + kol + i] = t[i];
    return *this;
}

matrix& matrix::przekatna() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) dane[static_cast<std::size_t>(i) * n + j] = i == j;
    return *this;
}

matrix& matrix::pod_przekatna() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) dane[static_cast<std::size_t>(i) * n + j] = i > j;
    return *this;
}

matrix& matrix::nad_przekatna() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) dane[static_cast<std::size_t>(i) * n + j] = i < j;
    return *this;
}

matrix& matrix::szachownica() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) dane[static_cast<std::size_t>(i) * n + j] = i % 2 == j % 2;
    return *this;
}

matrix operator+(int a, const matrix& m) {
    matrix wynik(m);
    wynik += a;
    return wynik;
}

matrix operator*(int a, const matrix& m) {
    matrix wynik(m);
    wynik *= a;
    return wynik;
}

matrix operator-(int a, const matrix& m) {
    matrix wynik(m);
    for (std::size_t i = 0; i < static_cast<std::size_t>(wynik.n) * wynik.n; ++i)
        wynik.dane[i] = odejmij(a, wynik.dane[i]);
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
    const auto liczba = static_cast<std::size_t>(n) * n;
    for (std::size_t i = 0; i < liczba; ++i) dodaj(dane[i], m.dane[i]);
    for (std::size_t i = 0; i < liczba; ++i) dane[i] = dodaj(dane[i], m.dane[i]);
    return *this;
}

matrix& matrix::operator*(const matrix& m) {
    if (n != m.n)
        throw std::invalid_argument("Rozne rozmiary macierzy");
    if (n == 0) return *this;

    matrix wynik(n);
    const auto bok = static_cast<std::size_t>(n);
    // Kolejnosc i-k-j przechodzi po ciaglych wierszach prawej macierzy i wyniku.
    for (std::size_t i = 0; i < bok; ++i) {
        int* wiersz_wyniku = wynik.dane.get() + i * bok;
        for (std::size_t k = 0; k < bok; ++k) {
            const int lewy = dane[i * bok + k];
            const int* prawy_wiersz = m.dane.get() + k * bok;
            for (std::size_t j = 0; j < bok; ++j)
                wiersz_wyniku[j] = dodaj(wiersz_wyniku[j], pomnoz(lewy, prawy_wiersz[j]));
        }
    }
    // Oddzielny wynik obsluguje rowniez a * a i chroni dane po wyjatku.
    zamien(wynik);
    return *this;
}

matrix& matrix::operator+(int a) { return *this += a; }
matrix& matrix::operator*(int a) { return *this *= a; }
matrix& matrix::operator-(int a) { return *this -= a; }

matrix& matrix::operator++() { return *this += 1; }
matrix& matrix::operator--() { return *this -= 1; }

matrix matrix::operator++(int) {
    matrix poprzednia(*this);
    ++*this;
    return poprzednia;
}

matrix matrix::operator--(int) {
    matrix poprzednia(*this);
    --*this;
    return poprzednia;
}

matrix& matrix::operator+=(int a) {
    zastosuj(dane.get(), static_cast<std::size_t>(n) * n, a, dodaj);
    return *this;
}

matrix& matrix::operator-=(int a) {
    zastosuj(dane.get(), static_cast<std::size_t>(n) * n, a, odejmij);
    return *this;
}

matrix& matrix::operator*=(int a) {
    zastosuj(dane.get(), static_cast<std::size_t>(n) * n, a, pomnoz);
    return *this;
}

matrix& matrix::operator()(double wartosc) {
    // Zakres sprawdzamy po obcieciu ulamka, przed konwersja double -> int.
    const double calkowita = std::trunc(wartosc);
    if (!std::isfinite(calkowita) ||
        calkowita < std::numeric_limits<int>::min() ||
        calkowita > std::numeric_limits<int>::max())
        throw std::invalid_argument("Wartosc poza zakresem int");
    return *this += static_cast<int>(calkowita);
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
