#ifndef CAMINHAOONIBUS_HPP
#define CAMINHAOONIBUS_HPP

#include "Veiculo.hpp"

/**
 * @class CaminhaoOnibus
 * @brief Veículo pesado, como caminhão ou ônibus.
 * @details Usa um fator tarifário maior devido ao espaço ocupado.
 */
class CaminhaoOnibus : public Veiculo {
    public:
        /**
         * @brief Cria um caminhão ou ônibus vinculado a um cliente.
         */
        CaminhaoOnibus(const std::string& placa, const std::string& marca, const std::string& modelo, Cliente* proprietario);

        /**
         * @brief Retorna o multiplicador de veículos pesados.
         */
        double obterPesoTarifa() const override;

        /**
         * @brief Retorna o tipo do veículo.
         * @return std::string Retorna "CaminhaoOnibus".
         */
        std::string getTipoVeiculo() const override;
};

#endif
