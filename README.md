# Estacionamento Inteligente - TP PDS2 2026/1

## Integrantes do Grupo
* **Cecília Scofield Carneiro**
* **Isabela Cocka Delgado Alves**
* **Letícia Schmidt Tolentino Santos**
* **Mariana de Dutra Branco**
* **Rayssa Juliana Marques Martins da Silva**

---

## Descrição do Problema
O projeto consiste no desenvolvimento de um sistema de **Estacionamento Inteligente**, capaz de simular o gerenciamento de vagas e veículos em um ambiente automatizado. O sistema deve controlar a ocupação do estacionamento, registrar entradas e saídas de veículos e aplicar regras de cobrança de acordo com diferentes critérios.
A proposta envolve a modelagem de diferentes tipos de vagas (como vagas comuns e especiais) e veículos (como carros, motos e caminhões), considerando suas particularidades e restrições. Além disso, o sistema deve ser capaz de organizar a alocação eficiente das vagas disponíveis e manter o controle atualizado do estado do estacionamento.


## Objetivos Principais
* Implementar o cadastro de **vagas, veículos e clientes** com diferentes categorias.
* Simular os processos de **entrada e saída de veículos**.
* Desenvolver um sistema de **cálculo de tarifas**, considerando:
    * Tipo de veículo;
    * Tipo de vaga;
    * Tempo de permanência.
* Realizar o **controle e alocação automática de vagas**.
* Gerar **relatórios** sobre ocupação e faturamento.


## Motivação para escolha
A escolha do tema "Estacionamento Inteligente" foi motivada pela sua relevância prática e pela possibilidade de aplicar conceitos fundamentais de desenvolvimento em um problema próximo da realidade. Sistemas desse tipo são amplamente utilizados e apresentam desafios interessantes relacionados à organização e eficiência.


## Documentação e Execução

### Ferramentas

 As seguintes linguagem, ferramentas e bibliotecas foram usadas no projeto:

* Linguagem: [C++11](https://cplusplus.com/doc/)
* Compilação: [Make](https://www.gnu.org/software/make/)
* Documentação: [Doxygen](https://doxygen.nl/)
* Testes Unitários: [Doctest](https://github.com/doctest/doctest)
* Cobertura: [gcovr](https://gcovr.com/)

### Doxygen
A documentação técnica detalhada pode ser gerada com os seguintes passos:
1. Certifique-se de possuir o **Doxygen** instalado
2. Execute o comando na raiz: `doxygen -g`
3. Abaixo a lista de flags que foram modificadas no arquivo original.

```bash

PROJECT_NAME           = "Estacionamento Inteligente"

OUTPUT_DIRECTORY       = ./doc

RECURSIVE              = YES

EXTRACT_PRIVATE        = YES

EXCLUDE_PATTERNS       = *doctest.h

USE_MDFILE_AS_MAINPAGE = README.md
```

4. Execute na raiz o comando `doxygen Doxyfile` para gerar a documentação

5. Abra o arquivo `./doc/html/index.html`

**Atenção**: Criar antes um diretório _./doc/_

### Makefile

#### Compilação
```bash
$ make
```
**Atenção**: Criar antes um diretório _./build/_

#### Execução

```bash
$ make run
```

#### Compilação dos Testes

```bash
$ make test
```

#### Relatório de Cobertura

Para imprimir o relatório simplificado no próprio Terminal, utilizar:
```bash
$ make coverage
```
**Atenção**: Caso esteja utilizando Linux, vá no `Makefile` e altere na Regra 'coverage' de `python` para `python3`

#### Remover arquivos auxiliares
```bash
$ make clean
```

## Referências
* **Requisitos**: User Stories em `design/userstories_grupo2_pds2.pdf`
* **Modelagem**: Cartões CRC em `design/cartoescrc_grupo2_pds2.pdf`
