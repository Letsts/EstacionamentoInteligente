#include "CaixaEstacionamento.hpp"
#include "Veiculo.hpp"
#include "Vaga.hpp"
#include "excecoes.hpp"
#include <stdexcept>

const double kValorBaseTarifaPadrao = 0.0;
const double kValorMensalidadePadrao = 0.0;

CaixaEstacionamento::CaixaEstacionamento()
    : tabelaTarifa(kValorBaseTarifaPadrao, kValorMensalidadePadrao), proximoIdTicket(1) {}

CaixaEstacionamento::~CaixaEstacionamento() {
    for (Ticket* ticket : ticketsAtivos) {
        delete ticket;
    }
    for (Ticket* ticket : historicoTickets) {
        delete ticket;
    }
}

Ticket* CaixaEstacionamento::gerarTicket(Veiculo* veiculo, Vaga* vaga, const std::string& horarioEntrada) {
    if (veiculo == nullptr || vaga == nullptr || horarioEntrada.empty()) {
        throw FormatoInvalidoException("Dados de entrada para ticket invalidos.");
    }

    Ticket* ticket = new Ticket(proximoIdTicket++, horarioEntrada, veiculo, vaga);
    ticketsAtivos.push_back(ticket);
    return ticket;
}

Ticket* CaixaEstacionamento::buscarTicketAtivo(int idTicket) const {
    for (Ticket* ticket : ticketsAtivos) {
        if (ticket != nullptr && ticket->getId() == idTicket) {
            return ticket;
        }
    }
    return nullptr;
}

Ticket* CaixaEstacionamento::encerrarTicket(int idTicket, const std::string& horarioSaida) {
    if (horarioSaida.empty()) {
        throw FormatoInvalidoException("Horario de saida vazio.");
    }

    Ticket* ticket = buscarTicketAtivo(idTicket);
    
    if (ticket == nullptr) {
        throw TicketNaoEncontradoException(idTicket);
    }

    if (horarioSaida < ticket->getHorarioEntrada()) {
        throw HorarioIncompativelException();
    }

    ticket->registrarSaida(horarioSaida);
    ticket->calcularValorFinal(tabelaTarifa); 
    ticket->setStatusPagamento(true);

    for (size_t i = 0; i < ticketsAtivos.size(); ++i) {
        if (ticketsAtivos[i] != nullptr && ticketsAtivos[i]->getId() == idTicket) {
            ticketsAtivos.erase(ticketsAtivos.begin() + i);
            break;
        }
    }
    historicoTickets.push_back(ticket);
    
    return ticket;
}

double CaixaEstacionamento::getValorBaseTarifa() const {
    return tabelaTarifa.getValorBaseHora();
}

void CaixaEstacionamento::setValorBaseTarifa(double valorHora) {
    if (valorHora < 0) {
        throw TarifaInvalidaException();
    }
    tabelaTarifa.setValorBaseHora(valorHora);
}

const std::vector<Ticket*>& CaixaEstacionamento::getTicketsAtivos() const {
    return ticketsAtivos;
}

const std::vector<Ticket*>& CaixaEstacionamento::getHistorico() const {
    return historicoTickets;
}

double CaixaEstacionamento::getValorMensalidade() const {
    return tabelaTarifa.getValorMensalidade();
}

void CaixaEstacionamento::setValorMensalidade(double valor) {
    if (valor < 0) {
        throw TarifaInvalidaException();
    }
    tabelaTarifa.setValorMensalidade(valor);
}

double CaixaEstacionamento::calcularReceitaMensalidades(int qtdMensalistas) const {
    return qtdMensalistas * tabelaTarifa.getValorMensalidade();
}