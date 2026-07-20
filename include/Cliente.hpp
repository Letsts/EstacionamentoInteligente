#ifndef CLIENTE_HPP
#define CLIENTE_HPP

#include <string>
#include <vector>

class Veiculo;

/**
 * @class Cliente
 * @brief Classe base abstrata que representa uma pessoa registada no estacionamento.
 * @details Gere os dados pessoais e a credencial de estacionamento, mas delega a 
 * regra de negócio de cobrança para as subclasses através de polimorfismo.
 */
class Cliente {
    private:
        std::string nome;
        std::string id;
        std::string credencialVaga; // "Comum", "Idoso" ou "PCD"
        int totalUsos;
        std::vector<Veiculo*> veiculos;

    public:
        /**
         * @brief Construtor da classe base Cliente.
         * @param nome Nome do cliente.
         * @param id Identificação única do cliente (ex: CPF).
         * @param credencialVaga Credencial física para uso no pátio (padrão: "Comum").
         */
        Cliente(const std::string& nome, const std::string& id, int opcaoCredencialVaga);

        /** 
         * @brief Destrutor virtual padrão para garantir a correta destruição das subclasses. 
         */
        virtual ~Cliente(); //destrutor agora destroí os veículos que guarda

        /** @brief Retorna o total de usos do cliente. */
        int getTotalUsos() const;

        /** @brief Retorna o nome do cliente. */
        std::string getNome() const;

        /** @brief Retorna o ID do cliente. */
        std::string getIdCliente() const;

        /** @brief Retorna a credencial de vaga do cliente. */
        std::string getCredencialVaga() const;
        
        /**
         * @brief Incrementa o contador de utilizações do estacionamento pelo cliente.
         */
        void registrarUso();

        /**
         * @brief Atualiza a credencial física de acesso a vagas especiais do cliente.
         * @param novaCredencial A nova categoria/tipo de credencial (ex: "PCD", "Idoso", "Comum").
         */
        void setCredencialVaga(const std::string& novaCredencial);

        /**
         * @brief Vincula um novo veículo ao perfil do cliente.
         * @param v Ponteiro para o objeto Veiculo a ser adicionado.
         * @throw std::invalid_argument Caso o veículo seja nulo ou já esteja cadastrado para este cliente.
         */
        void adicionarVeiculo(Veiculo* v);

        /**
         * @brief Retorna a lista de veículos vinculados ao cliente.
         * @return Referência constante ao vetor contendo os ponteiros para os veículos.
         */
       const std::vector<Veiculo*>& getVeiculos() const;
        
        /**
         * @brief Define o multiplicador de desconto do cliente no momento do pagamento.
         * @return 1.0 (paga valor integral) ou 0.0 (isenção total/mensalista).
         */
      virtual double obterMultiplicadorDesconto() const = 0;

        /**
         * @brief Retorna a string exata do tipo de plano financeiro do cliente.
         * @return "Comum" ou "Mensalista".
         */
        virtual std::string getTipoCliente() const = 0;
};

#endif
