#include "matrix.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <ostream>
#include <random>
#include <stdexcept>

matrix::matrix() = default;

matrix::matrix(int rozmiar) {
    alokuj(rozmiar);
}

matrix::matrix(int rozmiar, int* t) : matrix(rozmiar) {
    if (!t) throw std::invalid_argument("Pusta tablica");
    std::copy_n(t, static_cast<std::size_t>(n) * n, dane.get());
}

matrix::matrix(const matrix& m) {
    if (m.n) {
        alokuj(m.n);
        std::copy_n(m.dane.get(), static_cast<std::size_t>(n) * n, dane.get());
    }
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
