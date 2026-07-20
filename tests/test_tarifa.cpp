#include "doctest.h"
#include "Tarifa.hpp"
#include <stdexcept>

TEST_CASE("Tarifa: calcularPreco com multiplicadores polimorficos") {
    Tarifa t(10.0);

    SUBCASE("Carro por 2 horas (peso padrao 1.0)") {
        CHECK(t.calcularPreco(2.0, 1.0) == doctest::Approx(20.0));
    }

    SUBCASE("Zero horas resulta em zero") {
        CHECK(t.calcularPreco(0.0, 1.0) == doctest::Approx(0.0));
    }

    SUBCASE("Caminhao por 2 horas (peso 2.0)") {
        CHECK(t.calcularPreco(2.0, 2.0) == doctest::Approx(40.0));
    }
}

TEST_CASE("Tarifa: setValorBaseHora e recalculo") {
    Tarifa t(10.0);

    SUBCASE("Sobrescrever valor base da hora") {
        t.setValorBaseHora(20.0);
        CHECK(t.calcularPreco(2.0, 1.0) == doctest::Approx(40.0));
    }

    SUBCASE("Valor negativo lanca excecao no construtor") {
        CHECK_THROWS_AS(Tarifa(-1.0), std::invalid_argument);
    }

    SUBCASE("Valor negativo no setter lanca excecao") {
        Tarifa t2(10.0);
        CHECK_THROWS_AS(t2.setValorBaseHora(-5.0), std::invalid_argument);
    }

}
