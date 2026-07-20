#include "ClienteMensalista.hpp"

ClienteMensalista::ClienteMensalista(const std::string& nome, const std::string& id, int opcaoCredencialVaga)
    : Cliente(nome, id, opcaoCredencialVaga) {}

double ClienteMensalista::obterMultiplicadorDesconto() const{
    return 0.0;
}

std::string ClienteMensalista::getTipoCliente() const{
    return "Mensalista";
}