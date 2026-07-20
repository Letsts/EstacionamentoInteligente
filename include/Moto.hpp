#ifndef MOTO_HPP
#define MOTO_HPP

#include "Veiculo.hpp"

/**
 * @class Moto
 * @brief Veículo de duas rodas com peso tarifário reduzido.
 */
class Moto : public Veiculo {
    public:
        /**
         * @brief Cria uma moto vinculada a um cliente.
         */
        Moto(const std::string& placa, const std::string& marca, const std::string& modelo, Cliente* proprietario);

        /**
         * @brief Implementação do cálculo de tarifa para motos.
         * @return double Retorna o multiplicador padrão da moto.
         */
        double obterPesoTarifa() const override;

        /**
         * @brief Retorna o tipo do veículo.
         * @return std::string "Moto".
         */
        std::string getTipoVeiculo() const override;
};

#endif
