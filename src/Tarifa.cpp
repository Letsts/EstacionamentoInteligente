#include "Tarifa.hpp"
#include <stdexcept>

Tarifa::Tarifa(double valorBase, double valorMensal) : valorBaseHora(0.0), valorMensalidade(0.0) {
    if (valorBase < 0 || valorMensal < 0) {
        throw std::invalid_argument("Valor base da hora nao pode ser negativo.");
    }
    valorBaseHora = valorBase;
    valorMensalidade = valorMensal;
}

double Tarifa::calcularPreco(double horas, double pesoVeiculo) const{
    return valorBaseHora * pesoVeiculo * horas;
}

double Tarifa::getValorBaseHora() const{
    return valorBaseHora;
}

void Tarifa::setValorBaseHora(double valorHora) {
    if (valorHora < 0) {
        throw std::invalid_argument("Valor base da hora nao pode ser negativo.");
    }
    valorBaseHora = valorHora;
}

double Tarifa::getValorMensalidade() const {
    return valorMensalidade;
}

void Tarifa::setValorMensalidade(double valor) {
    if (valor < 0) {
        throw std::invalid_argument("Valor da mensalidade nao pode ser negativo.");
    }
    valorMensalidade = valor;
}
