#include "ClienteComum.hpp"

ClienteComum::ClienteComum(const std::string& nome, const std::string& id, int opcaoCredencialVaga)
    : Cliente(nome, id, opcaoCredencialVaga) {}

double ClienteComum::obterMultiplicadorDesconto() const{
    return 1.0;
}
std::string ClienteComum::getTipoCliente() const{
    return "Comum";
}