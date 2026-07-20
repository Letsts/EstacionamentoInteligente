#ifndef VAGA_HPP
#define VAGA_HPP

#include <string>

class Veiculo;
class Cliente;

/**
 * @class Vaga
 * @brief Representa uma vaga física e suas restrições de uso.
 */
class Vaga {
    private:
        int identificacao;
        std::string restricaoUso;
        std::string tipoVeiculoPermitido;
        bool ocupada;
        Veiculo* veiculo;

    public:
        /**
         * @brief Cria uma vaga comum compatível com qualquer tipo de veículo.
         * @param identificacao Número ou ID da vaga.
         * @param tipoVaga Restrição de uso da vaga, como "Comum", "PCD" ou "Idoso".
         */
        Vaga(int identificacao, const std::string& tipoVaga);

        /**
         * @brief Cria uma vaga com restrição e tipo de veículo definidos por índice numérico.
         * @param identificacao Número ou ID da vaga.
         * @param opcaoRestricaoVaga 0 = Comum, 1 = Idoso, 2 = PCD.
         * @param opcaoVeiculo 0 = Carro, 1 = Moto, 2 = CaminhaoOnibus.
         * @throw std::invalid_argument Se os índices estiverem fora do intervalo válido.
         */
        Vaga(int identificacao, int opcaoRestricaoVaga, int opcaoVeiculo);

        /**
         * @brief Cria uma vaga com restrição de uso e tipo de veículo permitido.
         * @param identificacao Número ou ID da vaga.
         * @param restricaoUso Restrição de uso da vaga.
         * @param tipoVeiculoPermitido Tipo aceito, como "Carro", "Moto" ou "CaminhaoOnibus".
         */
        Vaga(int identificacao, const std::string& restricaoUso, const std::string& tipoVeiculoPermitido);

        /** @brief Retorna o ID da vaga. */
        int getIdVaga() const;

        /** @brief Retorna a restrição de uso da vaga. */
        std::string getRestricaoUso() const;

        /** @brief Retorna o tipo de veículo permitido na vaga. */
        std::string getTipoVeiculoPermitido() const;

        /** @brief Verifica se a vaga está ocupada. */
        bool estaOcupada() const;

        /** @brief Retorna o veículo atualmente associado ou nullptr. */
        Veiculo* getVeiculo() const;

        /**
         * @brief Verifica se o veículo e o cliente respeitam as restrições da vaga.
         * @param v Veículo a ser verificado.
         * @param cliente Cliente a ser verificado.
         * @return true se pode estacionar, false caso contrário.
         */
        bool podeEstacionar(const Veiculo* v, const Cliente* cliente) const;

        /**
         * @brief Retorna o multiplicador tarifário específico associado à vaga física.
         * @details Permite taxações diferenciadas baseadas na categoria física da vaga ocupada.
         * @return double Fator multiplicador aplicado ao preço base (padrão: 1.0).
         */
        double obterMultiplicadorTarifa() const;

        /** @brief Associa um veículo à vaga, caso ela esteja livre. */
        void associarVeiculo(Veiculo* v);

        /** @brief Remove o veículo e libera a vaga. */
        void liberarVaga();
};

#endif
