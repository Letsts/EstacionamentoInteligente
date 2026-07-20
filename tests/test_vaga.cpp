#include "doctest.h"
#include "Vaga.hpp"
#include "Carro.hpp"
#include "Moto.hpp"
#include "ClienteComum.hpp"

TEST_CASE("Vaga: controle de estado e identificacao") {
    Vaga v(1, "Comum", "Qualquer");

    SUBCASE("Inicializacao da vaga") {
        CHECK(v.getIdVaga() == 1);
        CHECK(v.getRestricaoUso() == "Comum");
        CHECK(v.estaOcupada() == false);
        CHECK(v.getVeiculo() == nullptr);
    }

    SUBCASE("Liberacao da vaga") {
        v.liberarVaga();
        CHECK(v.estaOcupada() == false);
    }
}

TEST_CASE("Vaga: restricoes de estacionamento") {
    ClienteComum clienteComum("Ana", "00000000001", 0);
    ClienteComum clientePCD("Bia",  "00000000002", 2);

    Carro carro("CAR0001", "Fiat", "Uno",  &clienteComum);
    Moto  moto ("MOT0001", "Honda", "Biz", &clienteComum);

    SUBCASE("Vaga de carro nao aceita moto") {
        Vaga vagaCarro(1, "Comum", "Carro");
        CHECK(vagaCarro.podeEstacionar(&moto,  &clienteComum) == false);
        CHECK(vagaCarro.podeEstacionar(&carro, &clienteComum) == true);
    }

    SUBCASE("Vaga PCD nao aceita cliente comum") {
        Vaga vagaPCD(2, "PCD", "Carro");
        CHECK(vagaPCD.podeEstacionar(&carro, &clienteComum) == false);
        CHECK(vagaPCD.podeEstacionar(&carro, &clientePCD)   == true);
    }

    SUBCASE("Associar e liberar veiculo") {
        Vaga vaga(3, "Comum", "Carro");
        vaga.associarVeiculo(&carro);
        CHECK(vaga.estaOcupada() == true);
        CHECK(vaga.getVeiculo() == &carro);
        CHECK_FALSE(vaga.podeEstacionar(&carro, &clienteComum));
        vaga.liberarVaga();
        CHECK(vaga.estaOcupada() == false);
    }
}