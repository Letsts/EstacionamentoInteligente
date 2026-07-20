#include "doctest.h"
#include "ClienteComum.hpp"
#include "Carro.hpp"
#include "excecoes.hpp"
#include <stdexcept>

TEST_CASE("Cliente: Validacoes de construtor e metodos") {
    
    SUBCASE("Validacoes basicas de entrada") {
        CHECK_THROWS_AS(ClienteComum("", "12345678901", 0), std::invalid_argument);
        CHECK_THROWS_AS(ClienteComum("Ana", "", 0), std::invalid_argument);
        CHECK_THROWS_AS(ClienteComum("Ana123", "12345678901", 0), std::invalid_argument);
        CHECK_THROWS_AS(ClienteComum("Ana", "123", 0), std::invalid_argument);
        CHECK_THROWS_AS(ClienteComum("Ana", "1234567890a", 0), std::invalid_argument);
        CHECK_THROWS_AS(ClienteComum("Ana", "12345678901", 5), std::invalid_argument);
        CHECK_THROWS_AS(ClienteComum("Ana", "12345678901", -1), std::invalid_argument);
    }
    
    SUBCASE("Adicionar veiculo nulo ou repetido lanca erro") {
        ClienteComum* c = new ClienteComum("Ana", "12345678901", 0);
        Carro* carro = new Carro("ABC1234", "Fiat", "Uno", c);
        
        CHECK_THROWS_AS(c->adicionarVeiculo(nullptr), FormatoInvalidoException);
        
        c->adicionarVeiculo(carro);
        CHECK_THROWS_AS(c->adicionarVeiculo(carro), VeiculoDuplicadoException);

        delete c;
    }
}