#include "Relatorio.hpp"
#include "Ticket.hpp"
#include "Vaga.hpp"
#include "Veiculo.hpp"
#include "Cliente.hpp"
#include <iostream>
#include <iomanip>

void Relatorio::gerarRelatorioFinanceiro(const std::vector<Ticket*>& historicoTickets, double receitaMensalidades) const {
    double totalArrecadado = 0.0;
    int totalCarros        = 0;
    int totalMotos         = 0;
    int totalCaminhoes     = 0;

    for (Ticket* ticket : historicoTickets) {
        if (ticket == nullptr || ticket->getVeiculo() == nullptr) continue;

        totalArrecadado += ticket->getValorFinal();

        std::string tipo = ticket->getVeiculo()->getTipoVeiculo();
        if (tipo == "Carro")              totalCarros++;
        else if (tipo == "Moto")          totalMotos++;
        else if (tipo == "CaminhaoOnibus") totalCaminhoes++;
    }

double totalGeral = totalArrecadado + receitaMensalidades;

std::cout << "===== RELATORIO FINANCEIRO =====" << std::endl;
    std::cout << "Receitas:" << std::endl;
    std::cout << "  Arrecadado com Tickets:       R$ " << std::fixed << std::setprecision(2) << totalArrecadado << std::endl;
    std::cout << "  Arrecadado com Mensalidades:  R$ " << std::fixed << std::setprecision(2) << receitaMensalidades << std::endl;
    std::cout << "  TOTAL GERAL OBTIDO:           R$ " << std::fixed << std::setprecision(2) << totalGeral << std::endl;
    std::cout << "--------------------------------" << std::endl;
    std::cout << "Veiculos rotativos por categoria:" << std::endl;
    std::cout << "  Carros:           " << totalCarros    << std::endl;
    std::cout << "  Motos:            " << totalMotos     << std::endl;
    std::cout << "  Caminhoes/Onibus: " << totalCaminhoes << std::endl;
    std::cout << "================================" << std::endl;
}

void Relatorio::exibirOcupacaoAtual(const std::vector<Vaga*>& listaVagas) const {
    int ocupadas = 0;
    int livres   = 0;

    std::cout << "===== OCUPACAO ATUAL =====" << std::endl;

    for (Vaga* vaga : listaVagas) {
        if (vaga == nullptr) continue;

        if (vaga->estaOcupada()) {
            ocupadas++;
        } else {
            livres++;
        }

        std::cout << "Vaga " << vaga->getIdVaga()
                  << " [" << vaga->getTipoVeiculoPermitido() << "]"
                  << " [" << vaga->getRestricaoUso() << "]"
                  << " - " << (vaga->estaOcupada() ? "Ocupada" : "Livre")
                  << std::endl;
    }

    std::cout << "Total ocupadas: " << ocupadas << std::endl;
    std::cout << "Total livres:   " << livres   << std::endl;
    std::cout << "==========================" << std::endl;
}

void Relatorio::verificarAlertaLotacao(const std::vector<Vaga*>& listaVagas) const {
    for (Vaga* vaga : listaVagas) {
        if (vaga != nullptr && !vaga->estaOcupada()) {
            return;
        }
    }
    std::cout << "ALERTA: Estacionamento com lotacao maxima!" << std::endl;
}

void Relatorio::relatorioHistoricoCliente(const std::string& idCliente, const std::vector<Ticket*>& historicoTickets) const {
    std::cout << "===== HISTORICO DO CLIENTE " << idCliente << " =====" << std::endl;

    bool encontrou = false;

    for (Ticket* ticket : historicoTickets) {
        if (ticket == nullptr || ticket->getVeiculo() == nullptr) continue;
        if (ticket->getVeiculo()->getProprietario() == nullptr) continue;
        if (ticket->getVeiculo()->getProprietario()->getIdCliente() != idCliente) continue;

        encontrou = true;
        std::cout << "Ticket #" << ticket->getId()
                  << " | Entrada: " << ticket->getHorarioEntrada()
                  << " | Saida: "   << ticket->getHorarioSaida()
                  << " | Valor: R$ " << std::fixed << std::setprecision(2) << ticket->getValorFinal()
                  << std::endl;
    }

    if (!encontrou) {
        std::cout << "Nenhum registro encontrado para este cliente." << std::endl;
    }

    std::cout << "========================================" << std::endl;
}
