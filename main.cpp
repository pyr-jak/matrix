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
    std::cout << "OK\n";
}
