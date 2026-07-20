#include "doctest.h"
#include "Relatorio.hpp"
#include "Ticket.hpp"
#include "Vaga.hpp"
#include "Carro.hpp"
#include "Moto.hpp"
#include "CaminhaoOnibus.hpp"
#include "ClienteComum.hpp"
#include "Tarifa.hpp"
#include <vector>
#include <iostream>
#include <sstream>

TEST_CASE("Relatorio: fluxos de impressao e estatisticas de cobertura") {
    Relatorio relatorio;
    ClienteComum cliente("Isabela Alves", "12345678910", 0);
    Carro carro("BRA2E19", "Ford", "Ka",  &cliente);
    Moto moto("MOT1234", "Honda", "Biz", &cliente);
    CaminhaoOnibus caminhao("BUS5678", "Volvo", "FH", &cliente);

    Vaga vagaCarro(1, "Comum", "Carro");
    Vaga vagaMoto (2, "Comum", "Moto");
    Tarifa tarifa(10.0);

    //instanciação de tickets simulados para popular o histórico
    Ticket* t1 = new Ticket(1, "08:00", &carro, &vagaCarro);
    t1->registrarSaida("10:00");
    t1->calcularValorFinal(tarifa);

    Ticket* t2 = new Ticket(2, "09:00", &moto, &vagaMoto);
    t2->registrarSaida("09:30");
    t2->calcularValorFinal(tarifa);

    Ticket* t3 = new Ticket(3, "14:00", &caminhao, nullptr); //testando ponteiro de vaga nulo
    t3->registrarSaida("15:00");
    t3->calcularValorFinal(tarifa);

    std::vector<Ticket*> historicoCompleto = { t1, t2, t3, nullptr }; //inclui um nulo para testar a resiliência
    std::vector<Vaga*> listaVagas = { &vagaCarro, &vagaMoto };

    SUBCASE("Gerar Relatorio Financeiro com multiplicadores e contagem por tipo") {
        //redireciona o std::cout para capturar a saída de texto e não poluir o terminal do teste
        std::streambuf* oldCout = std::cout.rdbuf();
        std::ostringstream capturaSaida;
        std::cout.rdbuf(capturaSaida.rdbuf());

        relatorio.gerarRelatorioFinanceiro(historicoCompleto, 0.0);

        std::cout.rdbuf(oldCout); //restaura o cout original

        std::string resultado = capturaSaida.str();
        CHECK(resultado.find("RELATORIO FINANCEIRO")    != std::string::npos);
        CHECK(resultado.find("Carros:           1")     != std::string::npos);
        CHECK(resultado.find("Motos:            1")     != std::string::npos);
        CHECK(resultado.find("Caminhoes/Onibus: 1")     != std::string::npos);
    }

    SUBCASE("Exibir Ocupacao Atual e Alerta de Lotacao") {
        std::streambuf* oldCout = std::cout.rdbuf();
        std::ostringstream capturaSaida;
        std::cout.rdbuf(capturaSaida.rdbuf());

        //estacionamento com vagas livres
        relatorio.exibirOcupacaoAtual(listaVagas);
        relatorio.verificarAlertaLotacao(listaVagas);

        //forçando lotação máxima para cobrir todas as linhas do alerta
        vagaCarro.associarVeiculo(&carro);
        vagaMoto.associarVeiculo(&moto);
        relatorio.verificarAlertaLotacao(listaVagas);

        std::cout.rdbuf(oldCout);

        std::string resultado = capturaSaida.str();
        CHECK(resultado.find("Total ocupadas:") != std::string::npos);
        CHECK(resultado.find("ALERTA: Estacionamento com lotacao maxima!") != std::string::npos);
    }

    SUBCASE("Relatorio de Historico por ID de Cliente") {
        std::streambuf* oldCout = std::cout.rdbuf();
        std::ostringstream capturaSaida;
        std::cout.rdbuf(capturaSaida.rdbuf());

        //testa busca de cliente existente e de id inexistente (cobre o branch 'if (!encontrou)')
        relatorio.relatorioHistoricoCliente("12345678910",  historicoCompleto);
        relatorio.relatorioHistoricoCliente("00000000000",  historicoCompleto);

        std::cout.rdbuf(oldCout);

        std::string resultado = capturaSaida.str();
        CHECK(resultado.find("Ticket #1") != std::string::npos);
        CHECK(resultado.find("Nenhum registro encontrado para este cliente.") != std::string::npos);
    }

    //limpeza manual da memória usada no ambiente controlado de testes
    delete t1;
    delete t2;
    delete t3;
}
