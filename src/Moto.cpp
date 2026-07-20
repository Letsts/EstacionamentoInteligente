#include "Moto.hpp"

const double kPesoTarifaMoto = 0.5;

Moto::Moto(const std::string& placa, const std::string& marca, const std::string& modelo, Cliente* proprietario)
    : Veiculo(placa, marca, modelo, proprietario) {}

double Moto::obterPesoTarifa() const {
    return kPesoTarifaMoto;
}

std::string Moto::getTipoVeiculo() const {
    return "Moto";
}
