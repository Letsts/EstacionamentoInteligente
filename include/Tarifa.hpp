#ifndef TARIFA_HPP
#define TARIFA_HPP

/**
 * @class Tarifa
 * @brief Gerencia o valor base de cobrança.
 * @details A classe não conhece Vaga nem Veiculo. Ela apenas aplica a matemática
 * sobre o valor base usando os multiplicadores fornecidos via polimorfismo.
 */
class Tarifa {
    private:
        double valorBaseHora;
        double valorMensalidade;

    public:
        /**
        * @brief Construtor que inicializa o valor base da hora.
        * @param valorBase Valor em reais cobrado por hora de permanência.
        * @throw std::invalid_argument Se o valor fornecido for negativo.
        */
        Tarifa(double valorBase, double valorMensalidade = 150.0);

        /**
         * @brief Calcula o preço total considerando o tempo e os multiplicadores.
         * @param horas Tempo total de permanência.
         * @param pesoVeiculo Multiplicador do tipo do veículo (vindo do polimorfismo).
         * @return double Valor total a ser pago.
         */
        double calcularPreco(double horas, double pesoVeiculo = 1.0) const;

        //getter 

        /** 
         * @brief Retorna o valor base da hora. 
         * */
        double getValorBaseHora() const;

        //setter 
        
        /**
         * @brief Define ou altera o valor base da hora do estacionamento.
         */
        void setValorBaseHora(double valorHora);

        /**
         * @brief Retorna o valor da mensalidade configurado.
         * @param double valor da mensalidade.
         */
        double getValorMensalidade() const;

        /**
         * @brief Define um novo valor para a mensalidade.
         * @param valor Novo valor da mensalidade em reais.
         * @throw std::invalid_argument Se o valor for negativo.
         */
        void setValorMensalidade(double valor);
};

#endif
