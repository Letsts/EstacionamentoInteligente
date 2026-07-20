#include "doctest.h"
#include "Ticket.hpp"
#include "Tarifa.hpp"
#include "Vaga.hpp"
#include "Carro.hpp"
#include "ClienteComum.hpp"

TEST_CASE("Ticket: calcula permanencia e valor com veiculo") {
    ClienteComum cliente("Joao", "12300000123", 0);
    Carro carro("AEI0099", "Fiat", "Uno", &cliente);
    Vaga vaga(1, "Comum", "Carro");
    Tarifa tarifa(10.0);
    Ticket ticket(1, "10:00", &carro, &vaga);

    ticket.registrarSaida("12:30");
    ticket.calcularValorFinal(tarifa);

    CHECK(ticket.getId() == 1);
    CHECK(ticket.getHorarioEntrada() == "10:00");
    CHECK(ticket.getHorarioSaida() == "12:30");
    CHECK(ticket.getTempoPermanencia() == doctest::Approx(2.5));
    CHECK(ticket.getValorFinal() == doctest::Approx(25.0));
    CHECK(ticket.getVeiculo() == &carro);
    CHECK(ticket.getVagaOcupada()  == &vaga);
}

TEST_CASE("Ticket: status de pagamento") {
    ClienteComum cliente("Ana", "45600000000", 0);
    Carro carro("ABC1234", "Toyota", "Corolla", &cliente);
    Vaga vaga(2, "Comum", "Carro");
    Ticket ticket(2, "09:00", &carro, &vaga);

    CHECK(ticket.getStatusPagamento() == false);

    ticket.setStatusPagamento(true);
    
    CHECK(ticket.getStatusPagamento() == true);
}

TEST_CASE("Ticket: Retorno prematuro com ponteiros nulos") {
    Tarifa tarifa(10.0);
    Ticket t(99, "10:00", nullptr, nullptr);
    
    t.calcularValorFinal(tarifa);
    CHECK(t.getValorFinal() == doctest::Approx(0.0));
}