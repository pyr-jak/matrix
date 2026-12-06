#ifndef MATRIX_MATRIX_H
#define MATRIX_MATRIX_H

#include <cstddef>
#include <iosfwd>
#include <memory>

// Bufor wierszowy: pierwszy indeks oznacza wiersz, drugi kolumne.
// Metody operatorowe +, - i * zmieniaja *this; int op matrix tworzy nowy wynik.
class matrix {
private:
    int n = 0;
    std::size_t pojemnosc = 0;
    std::unique_ptr<int[]> dane;

    void sprawdz(int x, int y) const;
    void zamien(matrix& m) noexcept;

public:
    matrix();
    explicit matrix(int n);
    matrix(int n, const int* t);
    matrix(const matrix& m);
    matrix(matrix&& m) noexcept;
    matrix& operator=(const matrix& m);
    matrix& operator=(matrix&& m) noexcept;
    ~matrix();

    // Przy ponownym uzyciu bufora zachowuje jego liniowa zawartosc, nie wspolrzedne.
    matrix& alokuj(int n);
    matrix& wstaw(int x, int y, int wartosc);
    int pokaz(int x, int y) const;
    matrix& dowroc();
    matrix& losuj();
    matrix& losuj(int x);
    matrix& diagonalna(const int* t);
    matrix& diagonalna_k(int k, const int* t);
    matrix& kolumna(int x, const int* t);
    matrix& wiersz(int y, const int* t);
    matrix& przekatna();
    matrix& pod_przekatna();
    matrix& nad_przekatna();
    matrix& szachownica();

    friend matrix operator+(int a, const matrix& m);
    friend matrix operator*(int a, const matrix& m);
    friend matrix operator-(int a, const matrix& m);
    friend std::ostream& operator<<(std::ostream& o, const matrix& m);

    // Przepelnienie int zglasza overflow_error, pozostawiajac obiekt bez zmian.
    matrix& operator+(const matrix& m);
    matrix& operator*(const matrix& m);
    matrix& operator+(int a);
    matrix& operator*(int a);
    matrix& operator-(int a);

    matrix& operator++();
    matrix& operator--();
    // Postfiks zwraca wartosc sprzed zmiany; prefiks zwraca biezacy obiekt.
    matrix operator++(int);
    matrix operator--(int);
    matrix& operator+=(int a);
    matrix& operator-=(int a);
    matrix& operator*=(int a);
    matrix& operator()(double wartosc);

    bool operator==(const matrix& m) const;
    bool operator>(const matrix& m) const;
    bool operator<(const matrix& m) const;
};


#endif