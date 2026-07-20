#include "doctest.h"
#include "ClienteComum.hpp"

TEST_CASE("ClienteComum: validacao dos dados cadastrais") {
    ClienteComum c("Mariana", "12302130321", 0);

    SUBCASE("Verificacao de atributos basicos") {
        CHECK(c.getNome() == "Mariana");
        CHECK(c.getIdCliente() == "12302130321");
        CHECK(c.getTipoCliente() == "Comum");
        CHECK(c.getCredencialVaga() == "Comum");
    }

    SUBCASE("Multiplicador de desconto integral") {
        CHECK(c.obterMultiplicadorDesconto() == doctest::Approx(1.0));
    }

    SUBCASE("Registro de uso do cliente") {
        c.registrarUso();

        CHECK(c.getTotalUsos() == 1);
    }

    SUBCASE("Alteracao da credencial de vaga") {
        c.setCredencialVaga("PCD");
        
        CHECK(c.getCredencialVaga() == "PCD");
    }

    SUBCASE("Lista de veiculos comeca vazia") {
        CHECK(c.getVeiculos().empty());
    }
}