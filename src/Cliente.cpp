#include "Cliente.hpp"
#include "Veiculo.hpp"
#include "excecoes.hpp"
#include <stdexcept>

Cliente::Cliente(const std::string& nome, const std::string& id, int opcaoCredencialVaga)
    : nome(nome), id(id), totalUsos(0) {

    if(nome.empty() || id.empty()){
        throw std::invalid_argument("Nome e ID nao podem ser vazios.");
    }

    for (char n : nome) {
        if (std::isdigit(n)) {
            throw std::invalid_argument("Nome invalido! Nao pode conter numeros.");
        }
    }

    if (id.length() != 11) {
        throw std::invalid_argument("CPF invalido! Insira 11 digitos exatos no CPF.");
    }

    for (char c : id) {
        if (!std::isdigit(c)) {
            throw std::invalid_argument("CPF invalido! Deve conter apenas numeros positivos.");
        }
    }

    if (opcaoCredencialVaga < 0 || opcaoCredencialVaga > 2) {
        throw std::invalid_argument("Credencial invalida! Digite 0 para Comum, 1 para Idoso ou 2 para PCD.");
    }

    const std::string vetorCredencialVaga[] = {"Comum", "Idoso", "PCD"};

    this->credencialVaga = vetorCredencialVaga[opcaoCredencialVaga];
}

std::string Cliente::getNome() const {
    return nome;
}

std::string Cliente::getIdCliente() const {
    return id;
}

std::string Cliente::getCredencialVaga() const {
    return credencialVaga;
}

int Cliente::getTotalUsos() const {
    return totalUsos;
}

void Cliente::registrarUso() {
    totalUsos++;
}

void Cliente::setCredencialVaga(const std::string& novaCredencial) {
    credencialVaga = novaCredencial;
}

void Cliente::adicionarVeiculo(Veiculo* v) {
    if (v == nullptr) {
        throw FormatoInvalidoException("Ponteiro de veiculo nulo");
    }
    for (Veiculo* cadastrado : veiculos) {
        if (cadastrado->getPlaca() == v->getPlaca()) {
            throw VeiculoDuplicadoException(v->getPlaca());
        }
    }
    veiculos.push_back(v);
}

const std::vector<Veiculo*>& Cliente::getVeiculos() const {
    return veiculos;
}

Cliente::~Cliente(){
    for(Veiculo* v : veiculos){
        delete v;
    }
    veiculos.clear(); // Para o destrutor agir sobre veículos
}
