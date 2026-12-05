#include "matrix.h"
#include <iostream>
#include <stdexcept>

void sprawdz(bool warunek) {
    if (!warunek) throw std::runtime_error("Test nie przeszedl");
}

int main() {
    // matrix pusta;
    // pusta.alokuj(2);
    int t[] = {1, 2, 3, 4};
    matrix a(2, t);
    matrix b(a);
    // matrix c(30);
    // a.wstaw(1, 1, 8);
    // sprawdz(a.pokaz(1, 1) == 8);
    // sprawdz(b.pokaz(1, 1) == 4);
    matrix suma = 3 + b;
    sprawdz(suma.pokaz(0, 0) == 4);
    sprawdz(suma.pokaz(1, 1) == 7);
    sprawdz(b.pokaz(0, 0) == 1);
    sprawdz(b.pokaz(1, 1) == 4);
    // int r[] = {5, 6};
    // a.wiersz(0, r).kolumna(1, r);
    // sprawdz(a.pokaz(1, 1) == 6);
    // a.wstaw(0, 1, 7).wstaw(1, 0, 9).dowroc();
    // sprawdz(a.pokaz(0, 1) == 9 && a.pokaz(1, 0) == 7);
    // c.losuj().losuj(10);
    // for (int i = 0; i < 30; ++i)
    //     for (int j = 0; j < 30; ++j)
    //         sprawdz(c.pokaz(i, j) >= 0 && c.pokaz(i, j) <= 9);
    // a.diagonalna(r);
    // sprawdz(a.pokaz(0, 0) == 5 && a.pokaz(0, 1) == 0);
    // a.diagonalna_k(1, r);
    // sprawdz(a.pokaz(0, 1) == 5);
    // a.diagonalna_k(-1, r);
    // sprawdz(a.pokaz(1, 0) == 5);
    // a.przekatna().pod_przekatna().nad_przekatna().szachownica();
    // sprawdz(a.pokaz(0, 1) != a.pokaz(0, 0));
    // std::cout << "OK\n";
}
