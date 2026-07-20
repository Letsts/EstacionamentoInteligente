#include "doctest.h"
#include "RegistroClientes.hpp"
#include "ClienteComum.hpp"
#include "excecoes.hpp"
#include <stdexcept>

TEST_CASE("RegistroClientes: cadastra e busca clientes") {
    RegistroClientes registro;
    ClienteComum* cliente = new ClienteComum("Alice", "00777777700", 0);

    registro.cadastrarCliente(cliente);

    CHECK(registro.getClientes().size() == 1);
    CHECK(registro.buscarCliente("00777777700") == cliente);
    CHECK_THROWS_AS(registro.buscarCliente("12345678900"), ClienteNaoEncontradoException);
}

TEST_CASE("RegistroClientes: exceções de cadastro e buscas vazias") {
    RegistroClientes registro;
    ClienteComum* c1 = new ClienteComum("Bia", "11100000000", 0);
    ClienteComum* c2 = new ClienteComum("Max", "11100000000", 0);

    registro.cadastrarCliente(c1);

    //cobre as linhas de validação de erros do RegistroClientes.cpp
    CHECK_THROWS_AS(registro.cadastrarCliente(nullptr), FormatoInvalidoException);
    CHECK_THROWS_AS(registro.cadastrarCliente(c2), ClienteJaCadastradoException);
    CHECK(registro.buscarVeiculoPorPlaca("") == nullptr);

    delete c2; //evita leak do objeto rejeitado
}