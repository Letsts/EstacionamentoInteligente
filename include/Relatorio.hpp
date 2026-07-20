#ifndef RELATORIO_HPP
#define RELATORIO_HPP

#include "Ticket.hpp"
#include "Vaga.hpp"
#include <vector>
#include <string>

/**
 * @class Relatorio
 * @brief Consolida dados e imprime estatísticas do estacionamento.
 * @details Não altera tickets nem vagas, só consulta informações já registradas.
 */
class Relatorio {
    public:
        /**
         * @brief Gera um relatório financeiro.
         * @details Soma todos os valores pagos nos tickets finalizados e lista a quantidade
         * de veículos por categoria.
         * @param historicoTickets Vetor com todos os tickets de entrada/saida.
         * @param receitaMensalidades Valor total arrecadado com os clientes mensalistas.
         */
        void gerarRelatorioFinanceiro(const std::vector<Ticket*>& historicoTickets, double receitaMensalidades) const;//atualizar doxygen
        
        /**
         * @brief Exibe o status atual de ocupação do estacionamento.
         * @details Mostra o total de vagas livres e ocupadas, divididas por tipo.
         * @param listaVagas Vetor contendo todas as vagas cadastradas no sistema.
         */
        void exibirOcupacaoAtual(const std::vector<Vaga*>& listaVagas) const;

        /**
         * @brief Verifica e emite alerta de lotação máxima.
         * @details Caso não haja vagas disponíveis em nenhuma categoria, imprime um aviso.
         * @param listaVagas Vetor de vagas para verificação.
         */
        void verificarAlertaLotacao(const std::vector<Vaga*>& listaVagas) const;
        
            /**
         * @brief Gera um resumo do histórico de um cliente específico.
         * @param idCliente Identificador único do cliente para busca.
         * @param historicoTickets Vetor de tickets para filtragem.
         */
        void relatorioHistoricoCliente(const std::string& idCliente, const std::vector<Ticket*>& historicoTickets) const;
};

#endif
