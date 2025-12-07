# Trabalho Prático: Análise Experimental de Algoritmos de Ordenação e Busca

**Disciplina:** Algoritmos e Estruturas de Dados  
**Autores:** Arthur Candido, João Augusto do Nascimento
**Data:** Dezembro de 2025

---

## 📋 Descrição do Projeto

Este projeto implementa e analisa empiricamente o desempenho de algoritmos de ordenação O(n²) e algoritmos de busca, utilizando dados armazenados em arquivos binários. O objetivo é compreender a discrepância entre complexidade teórica e comportamento real sob diferentes condições.

### Algoritmos Implementados

**Ordenação:**
- Selection Sort
- Insertion Sort
- Bubble Sort (Padrão)
- Bubble Sort Otimizado

**Busca:**
- Busca Sequencial
- Busca Binária

---

## 📁 Estrutura do Projeto

```
trabalho/
├── codigo/
│   ├── gerador_dados.c           # Gera arquivos binários de teste
│   ├── ordenacao.c               # Implementação dos algoritmos de ordenação
│   └── busca.c                   # Implementação dos algoritmos de busca
├── dados/
│   └── *.bin                     # Arquivos binários gerados (9 arquivos)
├── bin/
│   └── *                         # Executáveis compilados
├── Makefile                      # Automação da compilação e execução
└── README.md                     # Este arquivo
```

---

## 🔧 Pré-requisitos

### Software Necessário

1. **GCC (GNU Compiler Collection)**

2. **Make** (geralmente já vem instalado em sistemas Unix/Linux)

### Verificação da Instalação

```bash
gcc --version
make --version
```

---

## 🚀 Compilação e Execução

### Opção 1: Execução Completa (Recomendado)

Execute toda a análise com um único comando:

```bash
make run
```

Este comando irá:
1. Compilar todos os programas
2. Gerar os arquivos de dados binários (9 arquivos)
3. Executar análise de ordenação em todos os cenários
4. Executar análise de busca

### Opção 2: Execução Passo a Passo

```bash
# 1. Gerar apenas os arquivos de dados
make run_gerar-dados

# 2. Executar apenas análise de ordenação
make run_ordenacao

# 3. Executar apenas análise de busca
make run_busca
```

### Opção 3: Execução Manual

```bash
# Criar diretórios necessários
mkdir -p bin dados

# Compilar
gcc -Wall -Wextra -O2 -std=c99 codigo/gerador_dados.c -o bin/gerador_dados
gcc -Wall -Wextra -O2 -std=c99 codigo/ordenacao.c -o bin/ordenacao
gcc -Wall -Wextra -O2 -std=c99 codigo/busca.c -o bin/busca

# Executar
./bin/gerador_dados
./bin/ordenacao
./bin/busca
```

---

## 📊 Arquivos de Dados Gerados

O programa gera 9 arquivos binários combinando 3 tamanhos e 3 cenários:

**Tamanhos:**
- Pequeno: 1.000 elementos
- Médio: 10.000 elementos
- Grande: 100.000 elementos

**Cenários:**
- Aleatório: valores gerados randomicamente
- Crescente: valores já ordenados (melhor caso)
- Decrescente: valores ordenados inversamente (pior caso)

**Arquivos gerados:**
```
pequeno_aleatorio.bin    medio_aleatorio.bin    grande_aleatorio.bin
pequeno_crescente.bin    medio_crescente.bin    grande_crescente.bin
pequeno_decrescente.bin  medio_decrescente.bin  grande_decrescente.bin
```

---

## 🔍 Métricas Coletadas

Para cada execução, são registradas:

1. **Tempo de execução** - Em milissegundos (com precisão de clock)
2. **Número de comparações** - Contador de operações `if (a > b)`
3. **Número de trocas** - Contador de movimentações de elementos

---

## 🎯 Análise Crítica

### Questões Respondidas pelo Projeto

1. **Trocas vs. Tempo:**
   - Selection Sort: O(n) trocas, mas O(n²) comparações
   - Bubble Sort: O(n²) trocas e O(n²) comparações
   - Impacto: Bubble Sort é significativamente mais lento devido às trocas excessivas

2. **Bubble Sort Otimizado:**
   - No cenário **crescente**: ganho ENORME (vetor já ordenado = O(n))
   - No cenário **aleatório**: ganho pequeno ou nulo
   - No cenário **decrescente**: sem ganho (pior caso)

3. **Insertion Sort - Sensibilidade ao Cenário:**
   - **Crescente**: O(n) - extremamente rápido
   - **Aleatório**: O(n²) - desempenho médio
   - **Decrescente**: O(n²) - pior caso

4. **Busca: Sequencial vs. Binária:**
   - Busca Binária é O(log n) vs. O(n) da Sequencial
   - **MAS** requer ordenação prévia (custo O(n²) com nossos algoritmos)
   - **Conclusão**: Para uma única busca, pode não compensar
   - **Quando compensa**: Múltiplas buscas após uma ordenação inicial

---

## 🧹 Limpeza

```bash
# Remove todos os arquivos gerados (executáveis, dados, resultados)
make clean
```

---

## 📝 Comandos do Makefile

```bash
make run            # Compila e executa a análise completa
make run_gerar-dados# Apenas gera os arquivos de dados
make run_ordenacao  # Apenas executa análise de ordenação
make run_busca      # Apenas executa análise de busca
make clean          # Remove executáveis e arquivos gerados
```

---

## 📚 Complexidade dos Algoritmos

| Algoritmo | Melhor Caso | Caso Médio | Pior Caso | Trocas |
|-----------|------------|------------|-----------|--------|
| Selection Sort | O(n²) | O(n²) | O(n²) | O(n) |
| Insertion Sort | O(n) | O(n²) | O(n²) | O(n²) |
| Bubble Sort | O(n²) | O(n²) | O(n²) | O(n²) |
| Bubble Sort Otimizado | O(n) | O(n²) | O(n²) | O(n²) |
| Busca Sequencial | O(1) | O(n) | O(n) | - |
| Busca Binária | O(1) | O(log n) | O(log n) | - |

---
