#compilador e flags
CC         := g++
CFLAGS     := -std=gnu++11 -Wall -Iinclude

#estrutura de diretórios
SRC_DIR    := src
INCLUDE_DIR:= include
TEST_DIR   := tests
BUILD_DIR  := build
BIN_DIR    := bin

#arquivos
#busca todos os .cpp na src e tests
SOURCES      := $(wildcard $(SRC_DIR)/*.cpp)
TEST_SOURCES := $(wildcard $(TEST_DIR)/*.cpp)

# Separação de escopo para evitar conflito de múltiplas funções main()
SOURCES_SEM_MAIN := $(filter-out $(SRC_DIR)/main.cpp, $(SOURCES))

#objetos separados por escopo de build
OBJECTS       := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SOURCES_SEM_MAIN))
TEST_OBJECTS  := $(patsubst $(TEST_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(TEST_SOURCES))
MAIN_OBJECT   := $(BUILD_DIR)/main.o

#nome dos executáveis finais
TARGET_TEST   := $(BIN_DIR)/executa_testes
TARGET_APP    := $(BIN_DIR)/estacionamento

# O alvo padrão 'all' agora compila tanto o sistema interativo quanto a suite de testes
all: $(TARGET_APP) $(TARGET_TEST)

# --- REGRA DO APLICATIVO INTERATIVO ---

# Compila o programa real unindo os objetos do pátio com o main de produção
$(TARGET_APP): $(OBJECTS) $(MAIN_OBJECT)
	@mkdir -p $(BIN_DIR)
	@echo "Linking Aplicativo: $@..."
	$(CC) $(CFLAGS) $^ -o $@

# Regra de compilação específica para o main de produção
$(BUILD_DIR)/main.o: $(SRC_DIR)/main.cpp
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# --- REGRAS DE TESTE E COBERTURA ---

# Regra 'test': Adiciona a flag de cobertura, limpa compilações antigas e roda os testes
test: CFLAGS += --coverage
test: clean_build $(TARGET_TEST)
	./$(TARGET_TEST)

# Regra 'coverage': Roda os testes e usa o gcovr ignorando branches ocultas do compilador
coverage: test
	@echo "Gerando relatorio de cobertura..."
	python -m gcovr --root . --exclude $(TEST_DIR)/ --exclude "include/doctest.h" --exclude-throw-branches --exclude-unreachable-branches --html --html-details -o $(BUILD_DIR)/coverage.html
	@echo "Relatório de cobertura gerado em: $(BUILD_DIR)/coverage.html"

# Une os objetos da src (sem o main) + objetos de teste
$(TARGET_TEST): $(OBJECTS) $(TEST_OBJECTS)
	@mkdir -p $(BIN_DIR)
	@echo "Linking Suite de Testes: $@..."
	$(CC) $(CFLAGS) $^ -o $@

# ----------------------------------------

#compilação dos arquivos de código da src
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

#compilação dos arquivos de teste
$(BUILD_DIR)/%.o: $(TEST_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# --- REGRAS DE EXECUÇÃO INTERATIVA ---

# CORREÇÃO: Agora o 'make run' roda o aplicativo interativo real (o menu)
run: $(TARGET_APP)
	./$(TARGET_APP)

#remove os arquivos temporários e binários
clean:
	@echo "Cleaning up..."
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# Limpeza focada apenas nos arquivos de build para recalcular cobertura do zero
clean_build:
	@rm -rf $(BUILD_DIR)/*.o $(BUILD_DIR)/*.gcda $(BUILD_DIR)/*.gcno $(BIN_DIR)/executa_testes

.PHONY: all clean run test coverage clean_build