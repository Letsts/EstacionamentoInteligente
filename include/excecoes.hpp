#ifndef EXCECOES_HPP
#define EXCECOES_HPP

#include <stdexcept>
#include <string>

/**
 * @brief Classe base para todas as exceções de domínio do sistema de Estacionamento.
 * @details Herda de std::runtime_error para facilitar o uso do método what() na main.
 */
class EstacionamentoException : public std::runtime_error {
public:
    explicit EstacionamentoException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

// ==========================================
// EXCEÇÕES DE DOMÍNIO: PÁTIO E VAGAS
// ==========================================

/**
 * @brief Excecao lancada quando o patio atinge a capacidade maxima.
 */
class EstacionamentoLotadoException : public EstacionamentoException {
public:
    EstacionamentoLotadoException()
        : EstacionamentoException("Operacao falhou: Estacionamento lotado para este tipo de veiculo ou credencial.") {}
};

/**
 * @brief Excecao lancada ao tentar dar entrada em um veiculo que ja esta no patio.
*/
class VeiculoJaEstacionadoException : public EstacionamentoException {
public:
    explicit VeiculoJaEstacionadoException(const std::string& placa)
        : EstacionamentoException("Violacao de regra: O veiculo de placa " + placa + " ja esta no patio.") {}
};

/**
 * @brief Excecao lancada ao acessar um ID de vaga inexistente.
 */
class VagaInvalidaException : public EstacionamentoException {
public:
    explicit VagaInvalidaException(int id)
        : EstacionamentoException("Erro de alocacao: A vaga de ID " + std::to_string(id) + " nao existe ou e invalida.") {}
};

// ==========================================
// EXCEÇÕES DE DOMÍNIO: CAIXA E TICKETS
// ==========================================

/**
 * @brief Excecao lancada quando um ticket ativo nao eh encontrado.
 */
class TicketNaoEncontradoException : public EstacionamentoException {
public:
    explicit TicketNaoEncontradoException(int idTicket)
        : EstacionamentoException("Busca falhou: Nenhum ticket ativo encontrado com o ID " + std::to_string(idTicket) + ".") {}
};

/**
 *  @brief Excecao lancada quando a data/hora de saida e anterior a entrada.
 */
class HorarioIncompativelException : public EstacionamentoException {
public:
    HorarioIncompativelException()
        : EstacionamentoException("Dados invalidos: O horario de saida fornecido e anterior ao horario de entrada.") {}
};

/**
 * @brief Excecao lancada para configuracoes monetarias negativas.
 */
class TarifaInvalidaException : public EstacionamentoException {
public:
    TarifaInvalidaException()
        : EstacionamentoException("Configuracao invalida: O valor da tarifa base nao pode ser negativo.") {}
};

// ==========================================
// EXCEÇÕES DE DOMÍNIO: CLIENTES E VEÍCULOS
// ==========================================

/**
 * @brief Excecao lancada na tentativa de duplicar CPF.
 */
class ClienteJaCadastradoException : public EstacionamentoException {
public:
    explicit ClienteJaCadastradoException(const std::string& id)
        : EstacionamentoException("Cadastro duplicado: Ja existe um cliente com a identificacao " + id + ".") {}
};

/**
 * @brief Excecao lancada quando a busca por CPF falha.
 */
class ClienteNaoEncontradoException : public EstacionamentoException {
public:
    explicit ClienteNaoEncontradoException(const std::string& id)
        : EstacionamentoException("Busca falhou: Cliente com identificacao " + id + " nao encontrado no registro.") {}
};

/** 
 * @brief Excecao lancada na tentativa de duplicar Placa no mesmo cliente.
 */
class VeiculoDuplicadoException : public EstacionamentoException {
public:
    explicit VeiculoDuplicadoException(const std::string& placa)
        : EstacionamentoException("Cadastro duplicado: O veiculo de placa " + placa + " ja esta vinculado a este cliente.") {}
};

// ==========================================
// EXCEÇÕES DE VALIDAÇÃO GERAL
// ==========================================

/** 
 * @brief Excecao lancada em inputs com formato errado ou nulo.
 */
class FormatoInvalidoException : public EstacionamentoException {
public:
    explicit FormatoInvalidoException(const std::string& campo)
        : EstacionamentoException("Formato incorreto detectado no campo: " + campo + ".") {}
};

#endif // EXCECOES_HPP