#include "PatioFisico.hpp"
#include "excecoes.hpp"
#include <stdexcept>

PatioFisico::PatioFisico(int qtdMoto, int qtdCarroComum, int qtdCarroPCD, int qtdCarroIdoso, int qtdCaminhaoOnibus) {
    if (qtdMoto < 0 || qtdCarroComum < 0 || qtdCarroPCD < 0 || qtdCarroIdoso < 0 || qtdCaminhaoOnibus < 0) {
        throw FormatoInvalidoException("Quantidades de vagas nao podem ser negativas.");
    }

    int contadorId = 1;

    for (int i = 0; i < qtdMoto; ++i) {
        vagas.push_back(new Vaga(contadorId++, 0, 1));
    }
    for (int i = 0; i < qtdCarroComum; ++i) {
        vagas.push_back(new Vaga(contadorId++, 0, 0));
    }
    for (int i = 0; i < qtdCarroPCD; ++i) {
        vagas.push_back(new Vaga(contadorId++, 2, 0));
    }
    for (int i = 0; i < qtdCarroIdoso; ++i) {
        vagas.push_back(new Vaga(contadorId++, 1, 0));
    }
    for (int i = 0; i < qtdCaminhaoOnibus; ++i) {
        vagas.push_back(new Vaga(contadorId++, 0, 2));
    }
}

PatioFisico::~PatioFisico() {
    for (Vaga* vaga : vagas) {
        delete vaga;
    }
}

Vaga* PatioFisico::obterVagaPorId(int id) const {
    for (Vaga* v : vagas) {
        if (v != nullptr && v->getIdVaga() == id) {
            return v;
        }
    }
    throw VagaInvalidaException(id);
}

Vaga* PatioFisico::buscarVagaCompativel(Veiculo* veiculo, Cliente* cliente) const {
    if (veiculo == nullptr) {
        return nullptr;
    }

    for (Vaga* vaga : vagas) {
        if (vaga != nullptr && vaga->podeEstacionar(veiculo, cliente)) {
            return vaga;
        }
    }
    return nullptr;
}

Vaga* PatioFisico::alocarVaga(Veiculo* veiculo, Cliente* cliente) {
    Vaga* vagaCompativel = buscarVagaCompativel(veiculo, cliente);

    if (vagaCompativel == nullptr) {
        throw EstacionamentoLotadoException();
    } 
    
    vagaCompativel->associarVeiculo(veiculo);
    return vagaCompativel;
}

bool PatioFisico::liberarVaga(int idVaga) {
    try {
        Vaga* v = obterVagaPorId(idVaga);
        v->liberarVaga();
        return true;
    } catch (const VagaInvalidaException& e) {
        return false;
    }
}

const std::vector<Vaga*>& PatioFisico::getVagas() const {
    return vagas;
}
