#ifndef CAIXA_ESTACIONAMENTO_HPP
#define CAIXA_ESTACIONAMENTO_HPP

#include <vector>
#include <string>
#include "Ticket.hpp"
#include "Tarifa.hpp"

class Vaga;
class Veiculo;

/**
 * @class CaixaEstacionamento
 * @brief Responsável por emissão, encerramento e histórico financeiro de tickets.
 */
class CaixaEstacionamento {
    private:
        std::vector<Ticket*> ticketsAtivos;
        std::vector<Ticket*> historicoTickets;
        Tarifa tabelaTarifa;
        int proximoIdTicket;

    public:
        /**
         * @brief Construtor do CaixaEstacionamento.
         */
        CaixaEstacionamento();

        /**
         * @brief Destrutor que desaloca tickets criados pelo caixa.
         */
        ~CaixaEstacionamento();

        /**
         * @brief Gera um novo ticket para um veículo que acabou de ocupar uma vaga.
         * @param veiculo Veículo que está entrando.
         * @param vaga Vaga alocada para o veículo.
         * @param horarioEntrada Horário de entrada no formato "HH:MM".
         * @return Ticket* gerado.
         */
        Ticket* gerarTicket(Veiculo* veiculo, Vaga* vaga, const std::string& horarioEntrada);

        /**
         * @brief Encerra o ticket, calcula a cobrança e transfere para o histórico.
         * @param idTicket Identificador do ticket a ser encerrado.
         * @param horarioSaida Horário de saída no formato "HH:MM".
         * @return Ticket* encerrado, ou nullptr se não encontrado.
         */
        Ticket* encerrarTicket(int idTicket, const std::string& horarioSaida);

        /**
         * @brief Busca um ticket ativo pelo identificador.
         * @param idTicket Identificador do ticket.
         * @return Ticket* encontrado, ou nullptr.
         */
        Ticket* buscarTicketAtivo(int idTicket) const;

        /**
         * @brief Retorna o valor base da hora da tarifa atual.
         */
        double getValorBaseTarifa() const;

        /**
         * @brief Define o valor base da hora da tarifa.
         * @param valorHora Novo valor base por hora.
         */
        void setValorBaseTarifa(double valorHora);

        /** @brief Retorna tickets ainda não encerrados. */
        const std::vector<Ticket*>& getTicketsAtivos() const;

        /** @brief Retorna tickets encerrados. */
        const std::vector<Ticket*>& getHistorico() const;

        /**
         * @brief Retorna valor atual da mensalidade.
         * @return double Valor da mensalidade em reais.
         */
        double getValorMensalidade() const;

        /**
         * @brief Altera o valor padrao cobrado pela mensalidade.
         * @param valor Novo valor em reais.
         * @throw TarifaInvalidaException se o valor for negativo.
         */
        void setValorMensalidade(double valor);

        /** @brief  Retorna o valor arrecadado com base na quantidade de mensalistas e mensalidade (R$)*/
        double calcularReceitaMensalidades(int qtdMensalistas) const;
};

#endif
