#include "matrix.h"
#include <iostream>
#include <stdexcept>

void sprawdz(bool warunek) {
    if (!warunek) throw std::runtime_error("Test nie przeszedl");
}

int main() {
    matrix pusta;
    pusta.alokuj(2);
    int t[] = {1, 2, 3, 4};
    matrix a(2, t);
    matrix b(a);
    matrix c(30);
    a.wstaw(1, 1, 8);
    sprawdz(a.pokaz(1, 1) == 8);
    sprawdz(b.pokaz(1, 1) == 4);
    int r[] = {5, 6};
    a.wiersz(0, r).kolumna(1, r);
    sprawdz(a.pokaz(1, 1) == 6);
    std::cout << "OK\n";
}
