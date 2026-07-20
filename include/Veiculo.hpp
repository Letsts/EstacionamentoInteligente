#ifndef VEICULO_HPP
#define VEICULO_HPP

#include <string>

class Cliente; 

/**
 * @class Veiculo
 * @brief CLasse abstrata para os veículos aceitos pelo estacionamento.
 * @details A classe guarda apenas dados cadastrais comuns. Regras específicas de
 * categoria, como peso na tarifa, ficam nas subclasses.
 */
class Veiculo {
    private:
        std::string placa;
        std::string marca;
        std::string modelo;
        Cliente* proprietario;

    public:
        /**
         * @brief Construtor da classe Veiculo.
         * @param p_placa Placa do veículo.
         * @param p_marca Marca do veículo.
         * @param p_modelo Modelo do veículo.
         * @param p_proprietario Cliente dono do veículo. Pode ser nullptr para veículo avulso.
         */
        Veiculo(const std::string& p_placa, const std::string& p_marca, const std::string& p_modelo, Cliente* p_proprietario);

        /**
         * @brief Destrutor virtual padrão.
         */
        virtual ~Veiculo() = default;

        /**
         * @brief Obtém a placa do veículo.
         * @return std::string contendo a placa.
         */
        std::string getPlaca() const;

        /**
         * @brief Obtém a marca do veículo.
         * @return std::string contendo a marca.
         */
        std::string getMarca() const;

        /**
         * @brief Obtém o modelo do veículo.
         * @return std::string contendo o modelo.
         */
        std::string getModelo() const;

        /**
         * @brief Obtém o proprietário do veículo.
         * @return Ponteiro para o Cliente.
         */
        Cliente* getProprietario() const;

        /**
         * @brief Obtém o multiplicador tarifário específico do tipo de veículo.
         * @return double com o fator multiplicador aplicável à tarifa base.
         */
        virtual double obterPesoTarifa() const = 0;

        /**
         * @brief Obtém o tipo textual da subclasse.
         * @return std::string Descrição do tipo (ex: "Carro", "Moto").
         */
        virtual std::string getTipoVeiculo() const = 0;
};

#endif
