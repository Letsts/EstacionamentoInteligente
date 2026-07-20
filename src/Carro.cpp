#include "Carro.hpp"

const double kPesoTarifaCarro = 1.0;

Carro::Carro(const std::string& placa, const std::string& marca, const std::string& modelo, Cliente* proprietario)
    : Veiculo(placa, marca, modelo, proprietario) {}

double Carro::obterPesoTarifa() const {
    return kPesoTarifaCarro;
}

std::string Carro::getTipoVeiculo() const {
    return "Carro";
}
