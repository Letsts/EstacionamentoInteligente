#include "doctest.h"
#include "ClienteMensalista.hpp"

TEST_CASE("ClienteMensalista: validacao dos dados cadastrais") {
    
    ClienteMensalista c("Joao", "45600000000", 0);

    SUBCASE("Verificacao de atributos basicos") {
        CHECK(c.getNome() == "Joao");
        CHECK(c.getIdCliente() == "45600000000");
        CHECK(c.getTipoCliente() == "Mensalista");
        CHECK(c.getCredencialVaga() == "Comum");
    }

    SUBCASE("Multiplicador de desconto zerado (mensalista e isento)") {
        CHECK(c.obterMultiplicadorDesconto() == doctest::Approx(0.0));
    }

    SUBCASE("Registro de uso do cliente") {
        c.registrarUso();

        CHECK(c.getTotalUsos() == 1);
    }

    SUBCASE("Alteracao da credencial de vaga") {
        c.setCredencialVaga("Idoso");

        CHECK(c.getCredencialVaga() == "Idoso");
    }
}