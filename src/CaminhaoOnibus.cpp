#include "CaminhaoOnibus.hpp"

const double kPesoTarifaCaminhao = 2.0;

CaminhaoOnibus::CaminhaoOnibus(const std::string& placa, const std::string& marca, const std::string& modelo, Cliente* proprietario)
    : Veiculo(placa, marca, modelo, proprietario) {}

double CaminhaoOnibus::obterPesoTarifa() const {
    return kPesoTarifaCaminhao;
}

std::string CaminhaoOnibus::getTipoVeiculo() const {
    return "CaminhaoOnibus";
}
