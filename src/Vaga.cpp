#include "Vaga.hpp"
#include "Veiculo.hpp"
#include "Cliente.hpp"
#include <stdexcept>

Vaga::Vaga(int identificacao, int opcaoRestricaoVaga, int opcaoVeiculo)
    : identificacao(identificacao), ocupada(false), veiculo(nullptr) {
    
    if (opcaoRestricaoVaga < 0 || opcaoRestricaoVaga > 2){
        throw std::invalid_argument("Restricao de vaga invalida! Digite 0 para Comum, 1 para Idoso, 2 para PCD.");
    }

    if (opcaoVeiculo < 0 || opcaoVeiculo > 3){
        throw std::invalid_argument("Tipo de veiculo invalido! Digite 0 para Carro, 1 para Moto, 2 para Caminhao/Onibus");
    } 

    const std::string vetorRestricoesVaga[] = {"Comum", "Idoso", "PCD"};
    const std::string vetorTipoVeiculos[] = {"Carro", "Moto", "CaminhaoOnibus", "Qualquer"};

    this->restricaoUso = vetorRestricoesVaga[opcaoRestricaoVaga];
    this->tipoVeiculoPermitido = vetorTipoVeiculos[opcaoVeiculo];
}

Vaga::Vaga(int identificacao, const std::string& restricaoUso, const std::string& tipoVeiculoPermitido)
    : identificacao(identificacao), restricaoUso(restricaoUso), tipoVeiculoPermitido(tipoVeiculoPermitido), ocupada(false), veiculo(nullptr) {}

int Vaga::getIdVaga() const {
    return identificacao;
}

std::string Vaga::getRestricaoUso() const {
    return restricaoUso;
}

std::string Vaga::getTipoVeiculoPermitido() const {
    return tipoVeiculoPermitido;
}

bool Vaga::estaOcupada() const {
    return ocupada;
}

Veiculo* Vaga::getVeiculo() const {
    return veiculo;
}

bool Vaga::podeEstacionar(const Veiculo* v, const Cliente* cliente) const {
    if (ocupada) return false;
    if (tipoVeiculoPermitido != "Qualquer" && v->getTipoVeiculo() != tipoVeiculoPermitido) return false;
    if (restricaoUso == "PCD" && cliente->getCredencialVaga() != "PCD") return false;
    if (restricaoUso == "Idoso" && cliente->getCredencialVaga() != "Idoso") return false;
    return true;
}

double Vaga::obterMultiplicadorTarifa() const {
    return 1.0;
}

void Vaga::associarVeiculo(Veiculo* v) {
    veiculo = v;
    ocupada = true;
}

void Vaga::liberarVaga() {
    veiculo = nullptr;
    ocupada = false;
}
