#include "doctest.h"
#include "GerenciadorEstacionamento.hpp"
#include "ClienteComum.hpp"
#include "ClienteMensalista.hpp"
#include "Carro.hpp"
#include "excecoes.hpp"
#include <stdexcept>

TEST_CASE("GerenciadorEstacionamento: fluxos de sucesso e tratamentos de erro") {
    GerenciadorEstacionamento gerenciador(0, 1, 0, 0, 0);

    ClienteComum* cliente = new ClienteComum("Rayssa", "12345678900", 0);
    Carro* carro = new Carro("ABC1234", "Toyota", "Corolla", cliente);
    cliente->adicionarVeiculo(carro);

    SUBCASE("Fluxo sem cliente cadastrado ou placa incorreta lanca excecao") {
        CHECK_THROWS_AS(gerenciador.processarEntrada("99999999999", "ABC1234", "08:00"), ClienteNaoEncontradoException);
        
        gerenciador.getRegistroClientes().cadastrarCliente(cliente);
        CHECK_THROWS_AS(gerenciador.processarEntrada("12345678900", "PLACA-ERRADA", "08:00"), FormatoInvalidoException);
    }

    SUBCASE("Argumentos vazios lancam FormatoInvalidoException") {
        CHECK_THROWS_AS(gerenciador.processarEntrada("", "ABC1234", "08:00"), FormatoInvalidoException);
        CHECK_THROWS_AS(gerenciador.processarEntrada("12345678900", "", "08:00"), FormatoInvalidoException);
        CHECK_THROWS_AS(gerenciador.processarEntrada("12345678900", "ABC1234", ""), FormatoInvalidoException);
        CHECK_THROWS_AS(gerenciador.processarSaida(1, ""), FormatoInvalidoException);
    }

    SUBCASE("Fluxo completo de entrada e saida bem sucedida") {
        gerenciador.getRegistroClientes().cadastrarCliente(cliente);

        Ticket* t = gerenciador.processarEntrada("12345678900", "ABC1234", "10:00");
        REQUIRE(t != nullptr);
        CHECK(t->getVagaOcupada() != nullptr);
        CHECK(t->getVagaOcupada()->estaOcupada() == true);

        gerenciador.processarSaida(t->getId(), "12:00");
        CHECK(t->getStatusPagamento() == true);
    }

    SUBCASE("Tentativa de entrada com patio completamente lotado lanca excecao") {
        gerenciador.getRegistroClientes().cadastrarCliente(cliente);

        Ticket* t1 = gerenciador.processarEntrada("12345678900", "ABC1234", "10:00");
        REQUIRE(t1 != nullptr);

        Carro* carro2 = new Carro("XYZ9999", "Honda", "Civic", cliente);
        cliente->adicionarVeiculo(carro2);

        CHECK_THROWS_AS(gerenciador.processarEntrada("12345678900", "XYZ9999", "11:00"), EstacionamentoLotadoException);
    }
}

TEST_CASE("GerenciadorEstacionamento: processarSaida com ID inexistente lanca excecao") {
    GerenciadorEstacionamento gerenciador(1, 1, 1, 1, 1);
    
    CHECK_THROWS_AS(gerenciador.processarSaida(999, "12:00"), TicketNaoEncontradoException);
}

TEST_CASE("GerenciadorEstacionamento: Acessores (Getters)") {
    GerenciadorEstacionamento gerenciador(1, 1, 1, 1, 1);
    
    CHECK(&gerenciador.getCaixa() != nullptr);
    CHECK(&gerenciador.getPatio() != nullptr);
}

TEST_CASE("GerenciadorEstacionamento: calculo de receita de mensalidades") {
    GerenciadorEstacionamento gerenciador(1, 1, 1, 1, 1);
    
    gerenciador.setValorMensalidade(100.0);
    
    CHECK(gerenciador.calcularReceitaMensalidades() == doctest::Approx(0.0));
    
    ClienteMensalista* c1 = new ClienteMensalista("Leticia", "10191817161", 0);
    ClienteMensalista* c2 = new ClienteMensalista("Luana",  "23232323232", 0);
    
    gerenciador.getRegistroClientes().cadastrarCliente(c1);
    gerenciador.getRegistroClientes().cadastrarCliente(c2);
    
    CHECK(gerenciador.calcularReceitaMensalidades() == doctest::Approx(200.0));
}