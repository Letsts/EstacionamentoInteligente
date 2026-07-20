#ifndef PATIOFISICO_HPP
#define PATIOFISICO_HPP

#include <vector>
#include "Vaga.hpp"
#include "Veiculo.hpp"
#include "Cliente.hpp"

/**
 * @class PatioFisico
 * @brief Responsável pelo conjunto de vagas e pela alocação física.
 */
class PatioFisico {
private:
    std::vector<Vaga*> vagas;

public:
    /**
     * @brief Construtor que inicializa o pátio automaticamente.
     * @param qtdMoto Quantidade de vagas para motos.
     * @param qtdCarroComum Quantidade de vagas para carros comuns.
     * @param qtdCarroPCD Quantidade de vagas para carros PCD.
     * @param qtdCarroIdoso Quantidade de vagas para carros de idosos.
     * @param qtdCaminhaoOnibus Quantidade de vagas para caminhões e ônibus.
     */
    PatioFisico(int qtdMoto, int qtdCarroComum, int qtdCarroPCD, int qtdCarroIdoso, int qtdCaminhaoOnibus);

    /**
     * @brief Destrutor que libera a memória alocada para as vagas.
     */
    ~PatioFisico();

    /**
     * @brief Localiza uma vaga compatível com o veículo e a restrição do tipo de cliente.
     * @param veiculo Ponteiro para o veículo que precisa de vaga.
     * @param cliente Ponteiro para o dono do veículo (para checar credenciais PCD/Idoso).
     * @return Vaga* Ponteiro para a vaga livre encontrada, ou nullptr se o pátio estiver cheio.
     */
    Vaga* buscarVagaCompativel(Veiculo* veiculo, Cliente* cliente) const;

    /**
     * @brief Aloca a primeira vaga compatível encontrada.
     * @param veiculo Veículo a ser estacionado.
     * @param cliente Cliente dono do veículo.
     * @return Vaga* Ponteiro para a vaga recém-ocupada.
     * @throw EstacionamentoLotadoException Se não houver vagas compatíveis disponíveis.
     */
    Vaga* alocarVaga(Veiculo* veiculo, Cliente* cliente);

    /**
     * @brief Libera uma vaga pelo identificador.
     * @param idVaga ID numérico da vaga.
     * @return true se a vaga foi liberada com sucesso, false caso contrário.
     */
    bool liberarVaga(int idVaga);

    /**
     * @brief Busca uma vaga específica pelo seu identificador.
     * @param id Identificador da vaga.
     * @return Vaga* encontrada.
     * @throw VagaInvalidaException se a vaga não for encontrada.
     */
    Vaga* obterVagaPorId(int id) const;

    //getter

    /** @brief Retorna todas as vagas cadastradas no pátio. */
    const std::vector<Vaga*>& getVagas() const;
};

#endif