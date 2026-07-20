#include "doctest.h"
#include "CaixaEstacionamento.hpp"
#include "Carro.hpp"
#include "ClienteComum.hpp"
#include "Vaga.hpp"
#include "excecoes.hpp"
#include <stdexcept>

TEST_CASE("CaixaEstacionamento: gera, busca e encerra tickets") {
    CaixaEstacionamento caixa;
    
    caixa.setValorBaseTarifa(10.0); 

    ClienteComum cliente("Leticia", "00000000001", 0);
    Carro carro("LET0101", "Volvo", "XC90", &cliente);
    Vaga  vaga(1, "Comum", "Carro");

    Ticket* ticket = caixa.gerarTicket(&carro, &vaga, "08:00");

    REQUIRE(ticket != nullptr);
    CHECK(ticket->getId() == 1);
    
    Ticket* encerrado = caixa.encerrarTicket(ticket->getId(), "10:00");

    REQUIRE(encerrado != nullptr);
    CHECK(encerrado->getValorFinal() == doctest::Approx(20.0));
    CHECK(caixa.getTicketsAtivos().empty());
    CHECK(caixa.getHistorico().size() == 1);
    CHECK(caixa.buscarTicketAtivo(ticket->getId()) == nullptr);
}

TEST_CASE("CaixaEstacionamento: validacao de ticket inexistente lanca excecao") {
    CaixaEstacionamento caixa;

    CHECK(caixa.buscarTicketAtivo(99) == nullptr);
    CHECK_THROWS_AS(caixa.encerrarTicket(99, "10:00"), TicketNaoEncontradoException);
}

TEST_CASE("CaixaEstacionamento: gerarTicket com parametros invalidos") {
    CaixaEstacionamento caixa;
    ClienteComum cliente("Leticia", "00000000001", 0);
    Carro carro("LET0101", "Volvo", "XC90", &cliente);
    Vaga vaga(1, "Comum", "Carro");

    CHECK_THROWS_AS(caixa.gerarTicket(nullptr, &vaga, "08:00"), FormatoInvalidoException);
    CHECK_THROWS_AS(caixa.gerarTicket(&carro, nullptr, "08:00"), FormatoInvalidoException);
    CHECK_THROWS_AS(caixa.gerarTicket(&carro, &vaga, ""), FormatoInvalidoException);
}

TEST_CASE("CaixaEstacionamento: encerrarTicket com horario vazio lanca excecao") {
    CaixaEstacionamento caixa;
    ClienteComum cliente("Leticia", "00000000001", 0);
    Carro carro("LET0101", "Volvo", "XC90", &cliente);
    Vaga vaga(1, "Comum", "Carro");

    Ticket* ticket = caixa.gerarTicket(&carro, &vaga, "08:00");
    
    CHECK_THROWS_AS(caixa.encerrarTicket(ticket->getId(), ""), FormatoInvalidoException);
}

TEST_CASE("CaixaEstacionamento: Validacao de horarios e tarifas") {
    CaixaEstacionamento caixa;
    ClienteComum cliente("Joao", "12345678900", 0);
    Carro carro("ABC1234", "Fiat", "Uno", &cliente);
    Vaga vaga(1, "Comum", "Carro");

    Ticket* ticket = caixa.gerarTicket(&carro, &vaga, "10:00");

    SUBCASE("Horario de saida retroativo lanca excecao") {
        CHECK_THROWS_AS(caixa.encerrarTicket(ticket->getId(), "09:00"), HorarioIncompativelException);
    }

    SUBCASE("Definir tarifa negativa lanca excecao") {
        CHECK_THROWS_AS(caixa.setValorBaseTarifa(-5.0), TarifaInvalidaException);
    }
    
    SUBCASE("Getter da tarifa base") {
        caixa.setValorBaseTarifa(15.0);
        CHECK(caixa.getValorBaseTarifa() == doctest::Approx(15.0));
    }
}