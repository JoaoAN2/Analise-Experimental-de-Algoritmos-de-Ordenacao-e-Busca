# Makefile para o Trabalho Prático de Algoritmos e Estruturas de Dados
# Análise de Algoritmos de Ordenação e Busca

CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
BIN_DIR = bin
SRC_DIR = codigo

# Executáveis
GERADOR = $(BIN_DIR)/gerador_dados
ORDENACAO = $(BIN_DIR)/ordenacao
BUSCA = $(BIN_DIR)/busca

.PHONY: run run_gerar-dados run_ordenacao run_busca clean

# Compila e executa tudo
run: $(GERADOR) $(ORDENACAO) $(BUSCA)
	@mkdir -p dados
	@echo "Gerando dados..."
	@$(GERADOR)
	@echo ""
	@echo "Executando ordenação..."
	@$(ORDENACAO)
	@echo ""
	@echo "Executando busca..."
	@$(BUSCA)

# Compilação dos programas
$(GERADOR): $(SRC_DIR)/gerador_dados.c
	@mkdir -p $(BIN_DIR)
	@$(CC) $(CFLAGS) $< -o $@

$(ORDENACAO): $(SRC_DIR)/ordenacao.c
	@mkdir -p $(BIN_DIR)
	@$(CC) $(CFLAGS) $< -o $@

$(BUSCA): $(SRC_DIR)/busca.c
	@mkdir -p $(BIN_DIR)
	@$(CC) $(CFLAGS) $< -o $@

# Executa apenas o gerador de dados
run_gerar-dados: $(GERADOR)
	@mkdir -p dados
	@$(GERADOR)

# Executa apenas a análise de ordenação
run_ordenacao: $(ORDENACAO)
	@$(ORDENACAO)

# Executa apenas a análise de busca
run_busca: $(BUSCA)
	@$(BUSCA)

# Limpeza
clean:
	@rm -rf $(BIN_DIR)
	@rm -rf dados/*.bin
	@echo "Limpeza concluída!"
