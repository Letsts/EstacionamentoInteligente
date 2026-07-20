#include "GerenciadorEstacionamento.hpp"
#include "excecoes.hpp"

GerenciadorEstacionamento::GerenciadorEstacionamento(int qtdMoto, int qtdCarroComum, int qtdCarroPCD, int qtdCarroIdoso, int qtdCaminhao)
    : patio(qtdMoto, qtdCarroComum, qtdCarroPCD, qtdCarroIdoso, qtdCaminhao), registroClientes(), caixa() {}

Ticket* GerenciadorEstacionamento::processarEntrada(const std::string& idCliente, const std::string& placa, const std::string& horarioEntrada) {
    if (idCliente.empty() || placa.empty() || horarioEntrada.empty()) {
        throw FormatoInvalidoException("Campos de entrada vazios");
    }

    Cliente* cliente = registroClientes.buscarCliente(idCliente);

    Veiculo* veiculo = registroClientes.buscarVeiculoPorPlaca(placa);
    if (veiculo == nullptr) {
        throw FormatoInvalidoException("Veiculo de placa " + placa + " nao encontrado no sistema");
    }

    for (Ticket* t : caixa.getTicketsAtivos()) {
        if (t->getVeiculo()->getPlaca() == placa) {
            throw VeiculoJaEstacionadoException(placa);
        }
    }

    Vaga* vaga = patio.alocarVaga(veiculo, cliente);
    if (vaga == nullptr) {
        throw EstacionamentoLotadoException(); 
    }

    return caixa.gerarTicket(veiculo, vaga, horarioEntrada);
}

void GerenciadorEstacionamento::processarSaida(int idTicket, const std::string& horarioSaida) {
    if (horarioSaida.empty()) {
        throw FormatoInvalidoException("Horario de saida vazio");
    }

    Ticket* ticket = caixa.encerrarTicket(idTicket, horarioSaida);
    
    if (ticket == nullptr) {
        throw TicketNaoEncontradoException(idTicket);
    }

    if (ticket->getVagaOcupada() != nullptr) {
        ticket->getVagaOcupada()->liberarVaga();
    }

    ticket->setStatusPagamento(true);
}

void GerenciadorEstacionamento::setValorBaseHora(double valor) {
    caixa.setValorBaseTarifa(valor);
}

void GerenciadorEstacionamento::setValorMensalidade(double valor) {
    caixa.setValorMensalidade(valor);
}

double GerenciadorEstacionamento::calcularReceitaMensalidades() const {
    int qtdMensalistas = registroClientes.contarMensalistas();
    return caixa.calcularReceitaMensalidades(qtdMensalistas);
}

RegistroClientes& GerenciadorEstacionamento::getRegistroClientes() {
    return registroClientes;
}

const RegistroClientes& GerenciadorEstacionamento::getRegistroClientes() const{
    return registroClientes;
}

const CaixaEstacionamento& GerenciadorEstacionamento::getCaixa() const {
    return caixa;
}

const PatioFisico& GerenciadorEstacionamento::getPatio() const {
    return patio;
}
