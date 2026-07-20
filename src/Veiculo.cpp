#include "Veiculo.hpp"
#include "Cliente.hpp"
#include "excecoes.hpp"
#include <stdexcept>
#include <cctype>

Veiculo::Veiculo(const std::string& p_placa, const std::string& p_marca, const std::string& p_modelo, Cliente* p_proprietario)
    : placa(p_placa), marca(p_marca), modelo(p_modelo), proprietario(p_proprietario) {

    if (p_placa.empty() || p_marca.empty() || p_modelo.empty()) {
        throw std::invalid_argument("Placa, marca e/ou modelo nao podem estar vazios.");
    }

    auto apenasEspacos = [](const std::string& str) {
        for (char c : str) {
            if (!std::isspace(static_cast<unsigned char>(c))) return false;
        }
        return true;
    };

    if (apenasEspacos(p_marca) || apenasEspacos(p_modelo)) {
        throw FormatoInvalidoException("Marca e modelo nao podem ser preenchidos apenas com espacos em branco.");
    }

    // Padrão brasileiro da placa de 7 caracteres
    if (p_placa.length() != 7) {
        throw std::invalid_argument("Placa invalida! Deve conter exatamente 7 caracteres.");
    }

    for (char c : p_placa) {
        if (!std::isalnum(static_cast<unsigned char>(c))) {
            throw FormatoInvalidoException("A placa deve conter apenas letras e numeros, sem espacos ou hifens.");
        }
    }
}

std::string Veiculo::getPlaca() const {
    return placa;
}

std::string Veiculo::getMarca() const {
    return marca;
}

std::string Veiculo::getModelo() const {
    return modelo;
}

Cliente* Veiculo::getProprietario() const {
    return proprietario;
}