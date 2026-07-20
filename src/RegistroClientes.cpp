#include "RegistroClientes.hpp"
#include "Veiculo.hpp"
#include "excecoes.hpp"
#include <stdexcept>
 
RegistroClientes::~RegistroClientes() {
    for (Cliente* cliente : clientesCadastrados) {
        delete cliente;
    }
}
 
void RegistroClientes::cadastrarCliente(Cliente* cliente) {
    if (cliente == nullptr) {
        throw FormatoInvalidoException("Ponteiro de cliente nulo");
    }

    for (Cliente* cadastrado : clientesCadastrados) {
        if (cadastrado != nullptr && cadastrado->getIdCliente() == cliente->getIdCliente()) {
            throw ClienteJaCadastradoException(cliente->getIdCliente());
        }
    }

    clientesCadastrados.push_back(cliente);
}
 
Cliente* RegistroClientes::buscarCliente(const std::string& id) const {
    for (Cliente* cliente : clientesCadastrados) {
        if (cliente != nullptr && cliente->getIdCliente() == id) {
            return cliente;
        }
    }

    throw ClienteNaoEncontradoException(id);
}

Veiculo* RegistroClientes::buscarVeiculoPorPlaca(const std::string& placa) const {
    if (placa.empty()) {
        return nullptr;
    }

    for (Cliente* cliente : clientesCadastrados) {
        if (cliente == nullptr) {
            continue;
        }

        for (Veiculo* veiculo : cliente->getVeiculos()) {
            if (veiculo != nullptr && veiculo->getPlaca() == placa) {
                return veiculo;
            }
        }
    }

    
    return nullptr; 
}
 
const std::vector<Cliente*>& RegistroClientes::getClientes() const {
    return clientesCadastrados;
}

int RegistroClientes::contarMensalistas() const {
    int contagem = 0;
    for (Cliente* c : clientesCadastrados) {
        if (c != nullptr && c->getTipoCliente() == "Mensalista") {
            contagem++;
        }
    }
    return contagem;
}
