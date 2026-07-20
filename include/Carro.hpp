#ifndef CARRO_HPP
#define CARRO_HPP
#include "Veiculo.hpp"

/**
 * @class Carro
 * @brief Veículo de passeio com peso tarifário padrão.
 */
class Carro : public Veiculo {
    public:
        /**
         * @brief Cria um carro vinculado a um cliente.
         */
        Carro(const std::string& placa, const std::string& marca, const std::string& modelo, Cliente* proprietario);

        /**
         * @brief Retorna o multiplicador padrão de carro.
         */
        double obterPesoTarifa() const override;

        /**
         * @brief Retorna o tipo do veículo.
         * @return std::string "Carro".
         */
        std::string getTipoVeiculo() const override;
};

#endif
