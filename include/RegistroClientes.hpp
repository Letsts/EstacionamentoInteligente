#ifndef REGISTRO_CLIENTES_HPP
#define REGISTRO_CLIENTES_HPP

#include <vector>
#include <string>
#include "Cliente.hpp"

class Veiculo;

/**
 * @class RegistroClientes
 * @brief Responsável pelo cadastro e busca de clientes.
 */
class RegistroClientes {
    private:
        std::vector<Cliente*> clientesCadastrados;

    public:
        /**
         * @brief Cria um registro vazio.
         */
        RegistroClientes() = default;

        /**
         * @brief Destrutor que desaloca os clientes cadastrados pelo registro.
         */
        ~RegistroClientes();

        /**
         * @brief Adiciona um novo cliente ao sistema.
         * @param cliente Ponteiro para o objeto Cliente recém-criado.
         */
        void cadastrarCliente(Cliente* cliente);

        /**
         * @brief Busca um cliente pelo ID.
         * @param id CPF ou identificador único do cliente.
         * @return Cliente* Ponteiro para o cliente encontrado.
         * @throw ClienteNaoEncontradoException Se o ID não estiver registrado.
         */
        Cliente* buscarCliente(const std::string& id) const;

        /**
         * @brief Busca um veículo em todos os clientes pela placa.
         * @param placa Placa do veículo procurado.
         * @return Veiculo* Ponteiro para o veículo encontrado ou nullptr.
         */
        Veiculo* buscarVeiculoPorPlaca(const std::string& placa) const;

        /** @brief Retorna todos os clientes cadastrados. */
        const std::vector<Cliente*>& getClientes() const;

        /** @brief Retorna a quantidade de clientes com plano Mensalista */
        int contarMensalistas() const;
};

#endif
