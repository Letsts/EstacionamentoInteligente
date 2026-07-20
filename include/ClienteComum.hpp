#ifndef CLIENTE_COMUM_HPP
#define CLIENTE_COMUM_HPP

#include "Cliente.hpp"

/**
 * @class ClienteComum
 * @brief Representa um cliente rotativo que paga o valor integral da tarifa.
 */
class ClienteComum : public Cliente {
    public:
        /**
         * @brief Construtor do Cliente Comum. Repassa os dados para a classe mãe.
         */
        ClienteComum(const std::string& nome, const std::string& id, int opcaoCredencialVaga);

        /**
         * @brief Implementa a regra de negócio sem desconto.
         * @return double 1.0 (100% do valor da tarifa).
         */
        double obterMultiplicadorDesconto() const override;

        /**
         * @brief Retorna a identificação do plano.
         * @return std::string "Comum".
         */
        std::string getTipoCliente() const override;
};

#endif
