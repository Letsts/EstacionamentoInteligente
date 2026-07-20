#include "Carro.hpp"
#include "Moto.hpp"
#include "CaminhaoOnibus.hpp"
#include "ClienteComum.hpp"
#include "excecoes.hpp"
#include "doctest.h"

TEST_CASE("Veiculo: validacao de atributos basicos") {
    ClienteComum c("Rayssa", "12345678900", 0);

    Carro v("ABC1234", "Toyota", "Corolla", &c);

    SUBCASE("Verificacao da placa") {
        CHECK(v.getPlaca() == "ABC1234");
    }

    SUBCASE("Verificacao do tipo") {
        CHECK(v.getTipoVeiculo() == "Carro");
    }

    SUBCASE("Verificacao da marca") {
        CHECK(v.getMarca() == "Toyota");
    }

    SUBCASE("Verificacao do modelo") {
        CHECK(v.getModelo() == "Corolla");
    }

    SUBCASE("Verificacao do proprietario") {
        CHECK(v.getProprietario() == &c);
    }
}

TEST_CASE("Veiculo: polimorfismo de pesos tarifarios") {
    ClienteComum c("Leticia", "06700000000", 0);
    Carro carro("CAR0007", "Hyundai", "Creta", &c);
    Moto moto("MOT0001", "Honda", "Biz", &c);
    CaminhaoOnibus caminhao("CAM1234", "Volvo", "FH", &c);

    CHECK(carro.obterPesoTarifa() == doctest::Approx(1.0));
    CHECK(moto.obterPesoTarifa() == doctest::Approx(0.5));
    CHECK(caminhao.obterPesoTarifa() == doctest::Approx(2.0));
}

TEST_CASE("Veiculo: formatacao de strings e caracteres especiais (QA)") {
    ClienteComum c("Teste", "12345678900", 0);

    SUBCASE("Placa com caracteres especiais lanca excecao") {
        CHECK_THROWS_AS(Carro("ABC-123", "Toyota", "Corolla", &c), FormatoInvalidoException);
        CHECK_THROWS_AS(Carro("ABC@123", "Toyota", "Corolla", &c), FormatoInvalidoException);
    }

    SUBCASE("Marca e modelo preenchidos apenas com espacos lancam excecao") {
        CHECK_THROWS_AS(Carro("ABC1234", "   ", "Corolla", &c), FormatoInvalidoException);
        CHECK_THROWS_AS(Carro("ABC1234", "Toyota", "   ", &c), FormatoInvalidoException);
    }
}