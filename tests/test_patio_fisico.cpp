#include "doctest.h"
#include "PatioFisico.hpp"
#include "Carro.hpp"
#include "Moto.hpp"
#include "ClienteComum.hpp"
#include "excecoes.hpp"
#include <stdexcept>

TEST_CASE("PatioFisico: cria vagas por categoria") {
    PatioFisico patio(1, 2, 1, 1, 1);

    CHECK(patio.getVagas().size() == 6);
    CHECK(patio.getVagas()[0]->getTipoVeiculoPermitido() == "Moto");
    CHECK(patio.getVagas()[1]->getTipoVeiculoPermitido() == "Carro");
}

TEST_CASE("PatioFisico: busca, aloca e libera vaga compativel") {
    PatioFisico patio(1, 1, 0, 0, 0);
    ClienteComum cliente("Isa", "00000000001", 0);
    Moto  moto ("MOT1221", "Honda", "Biz",  &cliente);
    Carro carro("CAR3443", "Fiat",  "Argo", &cliente);

    Vaga* vagaMoto = patio.buscarVagaCompativel(&moto, &cliente);
    REQUIRE(vagaMoto != nullptr);
    CHECK(vagaMoto->getTipoVeiculoPermitido() == "Moto");

    CHECK(patio.alocarVaga(&moto, &cliente) == vagaMoto);
    CHECK(vagaMoto->estaOcupada());
    CHECK(patio.buscarVagaCompativel(&moto, &cliente) == nullptr);

    CHECK(patio.alocarVaga(&carro, &cliente) != nullptr);
    CHECK(patio.liberarVaga(vagaMoto->getIdVaga()));
    CHECK_FALSE(vagaMoto->estaOcupada());
    CHECK_FALSE(patio.liberarVaga(999));
}

TEST_CASE("PatioFisico: construtor com valores negativos lanca excecao") {
    CHECK_THROWS_AS(PatioFisico(-1, 0, 0, 0, 0), FormatoInvalidoException);
}

TEST_CASE("PatioFisico: alocarVaga em patio cheio lanca excecao") {
    PatioFisico patioVazio(0, 0, 0, 0, 0); 
    ClienteComum cliente("Rayssa", "12345678901", 0);
    Carro carro("RAY1234", "Toyota", "Yaris", &cliente);

    CHECK_THROWS_AS(patioVazio.alocarVaga(&carro, &cliente), EstacionamentoLotadoException);
}