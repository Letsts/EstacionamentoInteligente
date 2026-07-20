#ifndef TICKET_HPP
#define TICKET_HPP

#include <string>

class Veiculo;
class Vaga;
class Tarifa;

/**
 * @class Ticket
 * @brief Registra a estadia de um veículo, da entrada ao pagamento.
 * @details Ticket conhece os dados da estadia, mas delega cálculo de preço para Tarifa.
 */
class Ticket {
    private:
        int id;
        std::string horarioEntrada;
        std::string horarioSaida;
        double tempoPermanencia;
        double valorFinal;
        bool statusPagamento; ///< true = pago, false = pendente

        Vaga* vagaOcupada;    ///< Vaga ocupada neste registro.
        Veiculo* veiculo;     ///< Veículo associado ao ticket.

        /**
         * @brief Valida se a string fornecida está no formato HH:MM e se os valores são lógicos.
         * @details Verifica se a string tem exatamente 5 caracteres, se o separador ':' está na posição correta, 
         * se contém apenas dígitos e se as horas (0-23) e minutos (0-59) são viáveis.
         * @param horario String contendo o horário no formato "HH:MM".
         * @throw std::invalid_argument Se o formato estiver incorreto ou os valores de tempo forem impossíveis.
         */
        void validarFormatoHorario(const std::string& horario) const; //private porque so a classe que usa e evita codigo muito repetido

    public:
        /**
         * @brief Construtor da classe Ticket.
         * @param p_id Identificador único do ticket.
         * @param p_horarioEntrada Horário em que o veículo entrou.
         * @param p_veiculo Veículo estacionado.
         * @param p_vagaOcupada Ponteiro para a vaga que o veículo ocupou.
         */
        Ticket(int p_id, const std::string& p_horarioEntrada, Veiculo* p_veiculo, Vaga* p_vagaOcupada);

        /**
         * @brief Registra o horário de saída e calcula o tempo de permanência.
         * @param p_horarioSaida Horário em que o veículo está saindo.
         */
        void registrarSaida(const std::string& p_horarioSaida);

        /**
         * @brief Calcula e armazena o valor final a ser pago com base na tarifa.
         * @param tabelaTarifa Referência para o objeto Tarifa com as regras de preço.
         */
        void calcularValorFinal(const Tarifa& tabelaTarifa);

        /** @brief Retorna o identificador do ticket. */
        int getId() const;

        /** @brief Retorna o horário de entrada. */
        std::string getHorarioEntrada() const;

        /** @brief Retorna o horário de saída, ou string vazia se ainda ativo. */
        std::string getHorarioSaida() const;

        /** @brief Retorna o tempo de permanência em horas. */
        double getTempoPermanencia() const;

        /** @brief Retorna o valor total calculado para a estadia. */
        double getValorFinal() const;

        /** @brief Retorna true se o ticket já foi pago. */
        bool getStatusPagamento() const;

        /** @brief Retorna a vaga associada ao ticket. */
        Vaga* getVagaOcupada() const;

        /** @brief Retorna o veículo associado ao ticket. */
        Veiculo* getVeiculo() const;

        /**
         * @brief Atualiza o status de pagamento da estadia.
         * @param pago true se o cliente efetuou o pagamento.
         */
        void setStatusPagamento(bool pago);
};

#endif