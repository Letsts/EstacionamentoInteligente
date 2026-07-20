#include <iostream>
#include <string>
#include <limits>
#include "GerenciadorEstacionamento.hpp"
#include "ClienteComum.hpp"
#include "ClienteMensalista.hpp"
#include "Carro.hpp"
#include "Moto.hpp"
#include "CaminhaoOnibus.hpp"
#include "Relatorio.hpp"
#include "excecoes.hpp"

void limparBufferDoCin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static void opcaoCadastroCliente(GerenciadorEstacionamento& sistema){
    std::string nome, cpf;
    int plano, credencial;

    std::cout << std::endl <<  "_____ CADASTRO DE NOVO CLIENTE _____" << std::endl;

    std::cout << "Nome: "; 
    std::getline(std::cin, nome);
    
    for (char n : nome) {
       if (std::isdigit(n)) {
           throw std::invalid_argument("Nome invalido! Nao pode conter numeros.");
       }
    }

    std::cout << "CPF (11 digitos, sem pontuacao): "; 
    std::getline(std::cin, cpf);

    if (cpf.length() != 11) {
       throw std::invalid_argument("CPF invalido! Insira 11 digitos exatos.");
    }
    for (char c : cpf) {
       if (!std::isdigit(c)) {
           throw std::invalid_argument("CPF invalido! Deve conter apenas numeros.");
       }
    }

    std::cout << std::endl << "Plano: " << std::endl << "[1] - Comum" << std::endl << "[2] - Mensalista" << std::endl << "Escolha: ";
    std::cin >> plano;

    std::cout << std::endl << "Credencial: " << std::endl << "[0] - Comum" << std::endl <<  "[1] - PCD" << std::endl <<  "[2] - Idoso" << std::endl << "Escolha: ";
    std::cin >> credencial;

    Cliente* novoCliente = nullptr;
    if (plano == 1) {
        novoCliente = new ClienteComum(nome, cpf, credencial); 
    } else if(plano == 2){
        novoCliente = new ClienteMensalista(nome, cpf, credencial);
    } else{
        throw FormatoInvalidoException("Plano selecionado");                       
    }
    
    sistema.getRegistroClientes().cadastrarCliente(novoCliente);
    std::cout << std::endl << "___ * Sucesso! Cliente cadastrado. * ___" << std::endl;
}


static void opcaoCadastroVeiculo(GerenciadorEstacionamento& sistema){
    std::string cpf, placa, marca, modelo;
    int tipo;

    std::cout << std::endl << "_____ CADASTRO DE VEICULO DO CLIENTE _____" << std::endl;
    
    std::cout << "CPF do Proprietario: ";
    std::getline(std::cin, cpf);
    
    Cliente* dono = sistema.getRegistroClientes().buscarCliente(cpf);

    std::cout << "Placa (7 caracteres): "; 
    std::getline(std::cin, placa);

    std::cout << "Marca: "; 
    std::getline(std::cin, marca);

    std::cout << "Modelo: ";
    std::getline(std::cin, modelo);

    std::cout << "Tipo do Veiculo: " << std::endl << "[0] - Carro" << std::endl << "[1] - Moto" << std::endl << "[2] - Caminhao ou Onibus" << std::endl << "Escolha: ";
    std::cin >> tipo;

    Veiculo* novoVeiculo = nullptr;
    if (tipo == 0) {
        novoVeiculo = new Carro(placa, marca, modelo, dono);
    } else if (tipo == 1) {
        novoVeiculo = new Moto(placa, marca, modelo, dono);
    } else if (tipo == 2) {
        novoVeiculo = new CaminhaoOnibus(placa, marca, modelo, dono);
    } else {
        throw FormatoInvalidoException("Tipo de veiculo");
    }

    dono->adicionarVeiculo(novoVeiculo); 
    std::cout << std::endl << "___ * Sucesso! Veiculo vinculado ao cliente. * ___" << std::endl;
}


static void opcaoEntradaVeiculo(GerenciadorEstacionamento& sistema){
    std::string cpf, placa, horario;

    std::cout << std::endl << "_____ REGISTRO DE ENTRADA DO VEICULO _____" << std::endl;

    std::cout << "CPF do motorista: ";
    std::getline(std::cin, cpf);

    std::cout << "Placa do veiculo: ";
    std::getline(std::cin, placa);

    std::cout << "Horario de entrada (HH:MM): ";
    std::getline(std::cin, horario);

    Ticket* ticketGerado = sistema.processarEntrada(cpf, placa, horario);
    
    std::cout << std::endl << "*** ENTRADA LIBERADA ***" << std::endl;
    std::cout << "Vaga Alocada: " << ticketGerado->getVagaOcupada()->getIdVaga() << std::endl;
    std::cout << "ID do Ticket: " << ticketGerado->getId() << std::endl;
}


static void opcaoSaidaVeiculo(GerenciadorEstacionamento& sistema){
    int idTicket;
    std::string horario;
    std::cout << std::endl << "_____ REGISTRO DE SAIDA DO VEICULO _____" << std::endl;

    std::cout << "ID do Ticket: "; std::cin >> idTicket;
    limparBufferDoCin();
    std::cout << "Horario de saida (HH:MM): "; std::getline(std::cin, horario);

    sistema.processarSaida(idTicket, horario); 
    std::cout << std::endl << "*** SAIDA REGISTRADA! VEICULO LIBERADO. ***" << std::endl;
}


static void operacoesPatio(GerenciadorEstacionamento& sistema){
    int opcaoPatio;
 
    std::cout << std::endl << "======= PATIO =======" << std::endl;
    std::cout << "(1) Entrada de veiculo" << std::endl;
    std::cout << "(2) Saida de veiculo" << std::endl;
    std::cout << "Escolha: ";
    std::cin >> opcaoPatio;
    limparBufferDoCin();
 
    if (opcaoPatio == 1) {
        opcaoEntradaVeiculo(sistema);
    } else if (opcaoPatio == 2) {
        opcaoSaidaVeiculo(sistema);
    } else {
        throw FormatoInvalidoException("Opcao do patio");
    }
}


static void menuRelatorios(const GerenciadorEstacionamento& sistema){
    Relatorio relatorio;
    int opcaoRelatorio = -1;
    while (opcaoRelatorio != 0) {
        std::cout << std::endl << "===== PAINEL DE RELATORIOS E MONITORAMENTO =====" << std::endl;
        std::cout << "(1) Gerar Relatorio Financeiro Geral" << std::endl;
        std::cout << "(2) Visualizar Ocupacao de Vagas em Tempo Real" << std::endl;
        std::cout << "(3) Consultar Historico de Estadias por Cliente" << std::endl;
        std::cout << "(0) Voltar ao Menu Anterior" << std::endl;
        std::cout << "=================================================" << std::endl;
        std::cout << "Escolha uma opcao: ";

        if (!(std::cin >> opcaoRelatorio)) {
            limparBufferDoCin();
            continue;
        }
        limparBufferDoCin();

if (opcaoRelatorio == 1) {
            const auto& historico = sistema.getCaixa().getHistorico();
            
            int qtdMensalistas = sistema.getRegistroClientes().contarMensalistas();
            double precoMensalidade = sistema.getCaixa().getValorMensalidade();
            double receitaDasMensalidades = qtdMensalistas * precoMensalidade;

            relatorio.gerarRelatorioFinanceiro(historico, receitaDasMensalidades);
            
        } else if (opcaoRelatorio == 2) {
            relatorio.exibirOcupacaoAtual(sistema.getPatio().getVagas());
            relatorio.verificarAlertaLotacao(sistema.getPatio().getVagas());
        } else if (opcaoRelatorio == 3) {
            std::string cpfBusca;
            std::cout << "Digite o CPF do cliente: ";
            std::getline(std::cin, cpfBusca);
            relatorio.relatorioHistoricoCliente(cpfBusca, sistema.getCaixa().getHistorico());
        } else if (opcaoRelatorio != 0) {
            std::cout << "Opcao invalida!!" << std::endl;
        }
    }
}



int main() {        
    try {
        int motos, carros, pcd, idoso, caminhoes;
        std::cout << std::endl << "--------------------------------------------------" << std::endl;
        std::cout << "*.*.*.* BOAS-VINDAS AO SEU ESTACIONAMENTO! *.*.*.*" << std::endl;
        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "------PASSO 1: Defina a QUANTIDADE de VAGAS----------" << std::endl;

        std::cout << "Vagas para MOTOS: "; std::cin >> motos;
        std::cout << "Vagas para CARROS (comuns): "; std::cin >> carros;
        std::cout << "Vagas com credencial PCD: "; std::cin >> pcd;
        std::cout << "Vagas com credencial IDOSO: "; std::cin >> idoso;
        std::cout << "Vagas para CAMINHOES/ONIBUS: "; std::cin >> caminhoes;
        limparBufferDoCin();

        GerenciadorEstacionamento sistema(motos, carros, pcd, idoso, caminhoes);


        std::cout << std::endl << "------PASSO 2: Defina as CONFIGURACOES FINANCEIRAS-------" << std::endl;
        double valorHora, valorMensalidade;
        
        std::cout << "Preco base por hora (R$): ";
        std::cin >> valorHora;
        
        std::cout << "Preco da mensalidade (R$): ";
        std::cin >> valorMensalidade;
        
        if (std::cin.fail() || std::cin.peek() != '\n') {
            limparBufferDoCin(); 
            throw FormatoInvalidoException("Formato invalido! Utilize ponto (.) para casas decimais e nao digite letras.");
        }

        sistema.setValorBaseHora(valorHora);
        sistema.setValorMensalidade(valorMensalidade);

        std::cout << std::endl << "********** ESTACIONAMENTO INICIALIZADO COM: *************" << std::endl;
        int totVagas = motos + carros + pcd + idoso + caminhoes;
        std::cout << "|| " << totVagas << " VAGAS ";
        std::cout << "|| R$" << valorHora << " por hora || " << "R$" << valorMensalidade << " de mensalidade ||" << std::endl;
        std::cout << "*********************************************************" << std::endl;

        int opcao = -1;
        while (opcao != 0) {
            std::cout << std::endl << "=========================================" << std::endl;
            std::cout << "-------- MENU DO ESTACIONAMENTO ---------" << std::endl;
            std::cout << "=========================================" << std::endl;
            std::cout << "(1) Cadastrar Novo Cliente" << std::endl;
            std::cout << "(2) Cadastrar Veiculo para Cliente" << std::endl;
            std::cout << "(3) Operacoes do Patio (ENTRADA/SAIDA)" << std::endl;
            std::cout << "(4) Exibir Relatorios" << std::endl;
            std::cout << "(0) Sair" << std::endl;
            std::cout << "=========================================" << std::endl;
            std::cout << "Escolha uma opcao: ";
            
            if (!(std::cin >> opcao)) {
                std::cout << "Entrada invalida. Digite um numero valido entre as opcoes." << std::endl;
                limparBufferDoCin();
                continue;
            }
            limparBufferDoCin();


            try {
                switch(opcao){
                    case 1:
                        opcaoCadastroCliente(sistema); 
                        break;
                    case 2:
                        opcaoCadastroVeiculo(sistema);
                        break;
                    case 3:
                        operacoesPatio(sistema);
                        break;
                    case 4:
                        menuRelatorios(sistema);
                        break;
                    case 0:
                        std::cout << "Saindo do sistema..." << std::endl;
                        break;
                    default:
                        std::cout << "Opcao Invalida!!" << std::endl;
                        break;
                }
            } 
            catch (const EstacionamentoException& e) {
                std::cerr << std::endl << ">> [ALERTA DE NEGOCIO]: " << e.what() << std::endl;
            }
            catch (const std::exception& e) {
                std::cerr << std::endl << ">> [ERRO DE VALIDACAO]: " << e.what() << std::endl;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "ERRO FATAL NA INICIALIZACAO: " << e.what() << std::endl;
    }

    std::cout << "Sistema do Estacionamento Inteligente encerrado." << std::endl;
    return 0;
}
