#include "matrix.h"

#include <iostream>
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
    expect_throw<std::out_of_range>([&] { source.pokaz(-1, 0); });
    expect_throw<std::out_of_range>([&] { source.pokaz(0, 2); });
}
}

int main() {
    try {
        ownership();
        std::cout << "OK: testy regresji\n";
    } catch (const std::exception& error) {
        std::cerr << "BLAD: " << error.what() << '\n';
        return 1;
    }
}
