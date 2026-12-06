#include "matrix.h"

#include <iostream>
#include <limits>
#include <random>
#include <vector>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace {
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template<class Exception, class Action>
void expect_throw(Action action) {
    try { action(); }
    catch (const Exception&) { return; }
    throw std::runtime_error("Brak oczekiwanego wyjatku");
}

void ownership() {
    static_assert(std::is_nothrow_move_constructible<matrix>::value, "move constructor");
    static_assert(std::is_nothrow_move_assignable<matrix>::value, "move assignment");
    const int values[] = {1, 2, 3, 4};
    const matrix source(2, values);
    matrix copy(1);
    copy = source;
    copy.wstaw(0, 0, 9);
    require(source.pokaz(0, 0) == 1, "Przypisanie musi tworzyc gleboka kopie");
    copy = copy;
    require(copy.pokaz(0, 0) == 9, "Samoprzypisanie");
    matrix moved(std::move(copy));
    require(moved.pokaz(1, 1) == 4 && copy == matrix(), "Konstrukcja przenoszaca");
    copy.alokuj(1).wstaw(0, 0, 7);
    moved = std::move(copy);
    require(moved.pokaz(0, 0) == 7 && copy == matrix(), "Przypisanie przenoszace");
    matrix& alias = moved;
    moved = std::move(alias);
    require(moved.pokaz(0, 0) == 7, "Samoprzeniesienie");
    moved = matrix();
    require(moved == matrix(), "Przypisanie pustej macierzy");
    std::ostringstream stream;
    stream << source;
    require(stream.str() == "1 2 \n3 4 \n", "Wypisywanie stalej macierzy");
    require((3 + source).pokaz(1, 1) == 7, "Staly operand skalarny");
    matrix linear(source);
    linear.alokuj(1).alokuj(2);
    require(linear == source, "Ponowne uzycie bufora");
    linear.alokuj(3);
    require(linear.pokaz(0, 0) == 0, "Nowy bufor musi byc wyzerowany");
    expect_throw<std::invalid_argument>([] { matrix invalid(0); });
    expect_throw<std::invalid_argument>([] { matrix invalid(2, nullptr); });
    expect_throw<std::invalid_argument>([] { matrix invalid(std::numeric_limits<int>::max(), nullptr); });
    expect_throw<std::out_of_range>([&] { source.pokaz(-1, 0); });
    expect_throw<std::out_of_range>([&] { source.pokaz(0, 2); });
}
void arithmetic() {
    const int values[] = {1, 2, 3, 4};
    const int expected[] = {7, 10, 15, 22};
    matrix square(2, values);
    square * square;
    require(square == matrix(2, expected), "Mnozenie przez siebie");
    matrix empty;
    empty * empty;
    require(empty == matrix(), "Mnozenie pustych macierzy");
    matrix counter(1);
    require((counter++).pokaz(0, 0) == 0 && counter.pokaz(0, 0) == 1, "Postinkrementacja");
    require((counter--).pokaz(0, 0) == 1 && counter.pokaz(0, 0) == 0, "Postdekrementacja");
    require(&++counter == &counter && &--counter == &counter, "Operatory prefiksowe");
    const int max = std::numeric_limits<int>::max();
    const int min = std::numeric_limits<int>::min();
    const int limits[] = {0, 1, 2, max};
    matrix edge(2, limits);
    const matrix saved(edge);
    expect_throw<std::overflow_error>([&] { edge += 1; });
    require(edge == saved, "Dodawanie musi byc atomowe");
    expect_throw<std::overflow_error>([&] { edge * edge; });
    require(edge == saved, "Mnozenie musi byc atomowe");
    matrix one(1);
    one.wstaw(0, 0, min);
    expect_throw<std::overflow_error>([&] { one *= -1; });
    expect_throw<std::overflow_error>([&] { one -= 1; });
    expect_throw<std::overflow_error>([&] { one + one; });
    expect_throw<std::overflow_error>([&] { auto unused = 0 - one; (void)unused; });
    require(one.pokaz(0, 0) == min, "Ochrona INT_MIN");
    one -= min;
    require(one.pokaz(0, 0) == 0, "Odejmowanie INT_MIN bez negacji");
    one *= min;
    require(one.pokaz(0, 0) == 0, "Zero razy INT_MIN");
    one(2.9)(-1.9);
    require(one.pokaz(0, 0) == 1, "Obcinanie czesci ulamkowej");
    expect_throw<std::invalid_argument>([&] { one(std::numeric_limits<double>::infinity()); });
    expect_throw<std::invalid_argument>([&] { one(std::numeric_limits<double>::quiet_NaN()); });
    expect_throw<std::invalid_argument>([&] { one(static_cast<double>(max) + 1.0); });
    // Porownanie skrajnych wartosci z szerszym typem, niezalezne od kontroli w klasie.
    const int operands[] = {min, min + 1, -2, -1, 0, 1, 2, max - 1, max};
    for (int a : operands) {
        for (int b : operands) {
            for (int operation = 0; operation < 3; ++operation) {
                matrix actual(1);
                actual.wstaw(0, 0, a);
                const long long expected = operation == 0 ? static_cast<long long>(a) + b :
                    operation == 1 ? static_cast<long long>(a) - b : static_cast<long long>(a) * b;
                auto apply = [&] {
                    if (operation == 0) actual += b;
                    else if (operation == 1) actual -= b;
                    else actual *= b;
                };
                if (expected < min || expected > max) {
                    expect_throw<std::overflow_error>(apply);
                    require(actual.pokaz(0, 0) == a, "Przepelnienie zmienilo operand");
                } else {
                    apply();
                    require(actual.pokaz(0, 0) == expected, "Wynik arytmetyki granicznej");
                }
            }
        }
    }
    matrix other(3);
    expect_throw<std::invalid_argument>([&] { edge + other; });
    expect_throw<std::invalid_argument>([&] { edge * other; });
    matrix board(2);
    board.szachownica();
    const int pattern[] = {1, 0, 0, 1};
    require(board == matrix(2, pattern), "Szachownica zgodna z dokumentacja");
}
void patterns_and_sampling() {
    matrix empty;
    empty.losuj().losuj(0).przekatna().pod_przekatna().nad_przekatna().szachownica().dowroc();
    expect_throw<std::invalid_argument>([&] { empty.losuj(1); });
    for (int count : {0, 1, 10, 24, 25, 48, 49}) {
        for (int trial = 0; trial < 20; ++trial) {
            matrix sampled(7);
            sampled -= 1;
            sampled.losuj(count);
            int changed = 0;
            for (int i = 0; i < 7; ++i) {
                for (int j = 0; j < 7; ++j) {
                    const int value = sampled.pokaz(i, j);
                    require(value >= -1 && value <= 9, "Zakres losowanych cyfr");
                    if (value != -1) ++changed;
                }
            }
            require(changed == count, "Losowanie musi wybierac rozne pozycje");
        }
    }
    matrix board(3);
    const int row[] = {2, 3, 4};
    board.wiersz(1, row).kolumna(2, row);
    require(board.pokaz(1, 0) == 2 && board.pokaz(0, 2) == 2 &&
            board.pokaz(1, 2) == 3 && board.pokaz(2, 2) == 4 &&
            board.pokaz(0, 0) == 0, "Wiersz i kolumna");
    const matrix before(board);
    board.dowroc().dowroc();
    require(board == before, "Podwojna transpozycja");
    for (int k = -2; k <= 2; ++k) {
        board.diagonalna_k(k, row);
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                require(board.pokaz(i, j) == (j - i == k ? row[k < 0 ? j : i] : 0), "Przekatna przesunieta");
    }
    for (int pattern = 0; pattern < 4; ++pattern) {
        if (pattern == 0) board.przekatna();
        else if (pattern == 1) board.pod_przekatna();
        else if (pattern == 2) board.nad_przekatna();
        else board.szachownica();
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                require(board.pokaz(i, j) == (pattern == 0 ? i == j : pattern == 1 ? i > j :
                        pattern == 2 ? i < j : i % 2 == j % 2), "Wzorzec macierzy");
    }
    const matrix saved(board);
    expect_throw<std::invalid_argument>([&] { board.losuj(-1); });
    expect_throw<std::invalid_argument>([&] { board.losuj(10); });
    expect_throw<std::invalid_argument>([&] { board.wiersz(0, nullptr); });
    expect_throw<std::invalid_argument>([&] { board.kolumna(0, nullptr); });
    expect_throw<std::invalid_argument>([&] { board.diagonalna(nullptr); });
    expect_throw<std::out_of_range>([&] { board.diagonalna_k(std::numeric_limits<int>::min(), row); });
    expect_throw<std::out_of_range>([&] { board.diagonalna_k(3, row); });
    require(board == saved, "Bledne argumenty zmienily macierz");
}

void multiplication_reference() {
    std::mt19937 generator(2026);
    std::uniform_int_distribution<int> value(-9, 9);
    for (int size = 1; size <= 7; ++size) {
        for (int trial = 0; trial < 10; ++trial) {
            std::vector<int> left(size * size), right(size * size), result(size * size);
            for (auto& element : left) element = value(generator);
            for (auto& element : right) element = value(generator);
            // Niezalezny iloczyn referencyjny w kolejnosci i-j-k.
            for (int i = 0; i < size; ++i)
                for (int j = 0; j < size; ++j)
                    for (int k = 0; k < size; ++k)
                        result[i * size + j] += left[i * size + k] * right[k * size + j];
            matrix actual(size, left.data());
            const matrix operand(size, right.data());
            actual * operand;
            require(actual == matrix(size, result.data()), "Iloczyn z liczbami ujemnymi");
        }
    }
}
}

int main() {
    try {
        ownership();
        arithmetic();
        patterns_and_sampling();
        multiplication_reference();
        std::cout << "OK: testy regresji\n";
    } catch (const std::exception& error) {
        std::cerr << "BLAD: " << error.what() << '\n';
        return 1;
    }
}
