#ifndef CLIENTE_MENSALISTA_HPP
#define CLIENTE_MENSALISTA_HPP

#include "Cliente.hpp"

/**
 * @class ClienteMensalista
 * @brief Representa um cliente com plano pré-pago, isento de cobrança por hora.
 */
class ClienteMensalista : public Cliente {
    public:
        /**
         * @brief Construtor do Cliente Mensalista. Repassa os dados para a classe mãe.
         */
        ClienteMensalista(const std::string& nome, const std::string& id, int opcaoCredencialVaga);

        /**
         * @brief Implementa a regra de isenção total.
         * @return double 0.0 (0% do valor da tarifa, anulando o custo final).
         */
        double obterMultiplicadorDesconto() const override;

        /**
         * @brief Retorna a identificação do plano.
         * @return std::string "Mensalista".
         */
        std::string getTipoCliente() const override;
};

#endif
