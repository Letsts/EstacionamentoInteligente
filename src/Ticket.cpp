#include "Ticket.hpp"
#include "Cliente.hpp"
#include "Vaga.hpp"
#include "Veiculo.hpp"
#include "Tarifa.hpp"
#include <stdexcept>
#include <cctype>

void Ticket::validarFormatoHorario(const std::string& horario) const {
    if (horario.length() != 5 || horario[2] != ':') {
        throw std::invalid_argument("Formato de horario invalido. Utilize HH:MM");
    }

    if (!isdigit(horario[0]) || !isdigit(horario[1]) || !isdigit(horario[3]) || !isdigit(horario[4])) {
        throw std::invalid_argument("Horario deve conter apenas numeros e : (ex: 16:30).");
    }

    int horas = std::stoi(horario.substr(0, 2));
    int minutos = std::stoi(horario.substr(3, 2));

    if (horas < 0 || horas > 23) {
        throw std::invalid_argument("Hora invalida! Digite um valor entre 00 e 23.");
    }
    if (minutos < 0 || minutos > 59) {
        throw std::invalid_argument("Minutos invalidos! Digite um valor entre 00 e 59.");
    }
}

Ticket::Ticket(int p_id, const std::string& p_horarioEntrada, Veiculo* p_veiculo, Vaga* p_vagaOcupada)
    : id(p_id), horarioEntrada(p_horarioEntrada), horarioSaida(""),
      tempoPermanencia(0.0), valorFinal(0.0), statusPagamento(false),
      vagaOcupada(p_vagaOcupada), veiculo(p_veiculo) {

    
    validarFormatoHorario(p_horarioEntrada);
}

void Ticket::registrarSaida(const std::string& p_horarioSaida) {
    validarFormatoHorario(p_horarioSaida);
    
    int horaEntrada  = std::stoi(horarioEntrada.substr(0, 2));
    int minEntrada   = std::stoi(horarioEntrada.substr(3, 2));
    int horaSaida    = std::stoi(p_horarioSaida.substr(0, 2));
    int minSaida     = std::stoi(p_horarioSaida.substr(3, 2));

    int totalMinutos = (horaSaida * 60 + minSaida) - (horaEntrada * 60 + minEntrada);

    if (totalMinutos < 0) {
        totalMinutos += 24 * 60; // virada de meia-noite pro estacionamento 24h
    }
    
    horarioSaida     = p_horarioSaida;
    tempoPermanencia = totalMinutos / 60.0;
}

void Ticket::calcularValorFinal(const Tarifa& tabelaTarifa) {
    if (veiculo == nullptr || vagaOcupada == nullptr) return;

    double precoBase = tabelaTarifa.calcularPreco(tempoPermanencia, veiculo->obterPesoTarifa())
        * vagaOcupada->obterMultiplicadorTarifa();

    double desconto = 1.0;
    if (veiculo->getProprietario() != nullptr) {
        desconto = veiculo->getProprietario()->obterMultiplicadorDesconto();
        veiculo->getProprietario()->registrarUso();
    }

    valorFinal = precoBase * desconto;
}

int Ticket::getId() const {
    return id;
}

std::string Ticket::getHorarioEntrada() const {
    return horarioEntrada;
}

std::string Ticket::getHorarioSaida() const {
    return horarioSaida;
}

double Ticket::getTempoPermanencia() const {
    return tempoPermanencia;
}

double Ticket::getValorFinal() const {
    return valorFinal;
}

bool Ticket::getStatusPagamento() const {
    return statusPagamento;
}

Vaga* Ticket::getVagaOcupada() const {
    return vagaOcupada;
}

Veiculo* Ticket::getVeiculo() const {
    return veiculo;
}

void Ticket::setStatusPagamento(bool pago) {
    statusPagamento = pago;
}
