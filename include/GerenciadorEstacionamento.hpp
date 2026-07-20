#ifndef GERENCIADOR_ESTACIONAMENTO_HPP
#define GERENCIADOR_ESTACIONAMENTO_HPP

#include "PatioFisico.hpp"
#include "RegistroClientes.hpp"
#include "CaixaEstacionamento.hpp"

/**
 * @class GerenciadorEstacionamento
 * @brief Classe central/controladora que integra os módulos de pátio, registro de clientes e caixa para gerenciar o fluxo completo do estacionamento.
 * @details Essa classe que dialogará com a main.
 */

class GerenciadorEstacionamento {
    private:
        PatioFisico patio;
        RegistroClientes registroClientes;
        CaixaEstacionamento caixa;

    public:
        /**
         * @brief Construtor do GerenciadorEstacionamento. Inicializa os módulos internos com as quantidades de vagas especificadas.
         * @param qtdMoto Quantidade de vagas para motos.
         * @param qtdCarroComum Quantidade de vagas para carros comuns.    
         * @param qtdCarroPCD Quantidade de vagas para carros de PCD.
         * @param qtdCarroIdoso Quantidade de vagas para carros de idosos.
         * @param qtdCaminhao Quantidade de vagas para caminhões. 
         */
        GerenciadorEstacionamento(int qtdMoto, int qtdCarroComum, int qtdCarroPCD, int qtdCarroIdoso, int qtdCaminhao);

        /**
         * @brief Processa a entrada de um veículo, buscando o cliente, alocando uma vaga e gerando um ticket.
         * @param idCliente CPF ou identificador do cliente.
         * @param placa Placa do veículo que está entrando.
         * @param horarioEntrada Horário no formato "HH:MM".
         * @return Ticket* gerado.
         * @throw FormatoInvalidoException, ClienteNaoEncontradoException, EstacionamentoLotadoException.
         */
        Ticket* processarEntrada(const std::string& idCliente, const std::string& placa, const std::string& horarioEntrada);
 
        /**
         * @brief Processa a saída de um veículo, encerrando o ticket e liberando a vaga.
         * @param idTicket ID numérico do ticket ativo.
         * @param horarioSaida Horário no formato "HH:MM".
         * @throw TicketNaoEncontradoException, FormatoInvalidoException.
         */
        void processarSaida(int idTicket, const std::string& horarioSaida);

        /**
         * @brief Altera o valor base da hora de estacionamento.
         */
        void setValorBaseHora(double valor);

        /**
         * @brief Altera o valor da mensalidade.
         */
        void setValorMensalidade(double valor);

        /**
         * @brief Pega as informações das classes e retorna a receita total arrecadada com mensalidades.
         */
        double calcularReceitaMensalidades() const;
 
        /**
         * @brief Retorna referência ao registro de clientes.
         * @details Necessário para que a main cadastre clientes e seus veículos antes de iniciar o fluxo de entradas.
         */
        RegistroClientes& getRegistroClientes();

        /**
         * @brief Retorna uma referência constante ao registro de clientes.
         * @details Usada por módulos de leitura, como os relatórios.
         */

        const RegistroClientes& getRegistroClientes() const;

        /**
        * @brief Retorna uma referência constante ao módulo de caixa.
         * @details Permite que classes externas, como Relatório, consultem dados financeiros 
        * e o histórico de tickets sem modificar o estado do GerenciadorEstacionamento.
        * @return Referência constante para o objeto CaixaEstacionamento.
        */
        const CaixaEstacionamento& getCaixa() const;

        /**
         * @brief Retorna uma referência constante ao pátio físico do estacionamento.
         * @return Const PatioFisico& Objeto que gerencia o conjunto de vagas.
         */
        const PatioFisico& getPatio() const;
};

#endif
