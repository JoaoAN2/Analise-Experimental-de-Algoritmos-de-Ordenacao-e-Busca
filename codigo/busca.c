/**
 * Implementação de Algoritmos de Busca
 * Busca Sequencial e Busca Binária com análise de desempenho
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Estrutura para armazenar métricas de busca
typedef struct
{
    long long comparacoes;
    double tempo_ms;
    int encontrado;
} MetricasBusca;

/**
 * Busca Sequencial
 * Complexidade: O(n)
 * Funciona em vetores ordenados ou não ordenados
 */
int busca_sequencial(int *vetor, int tamanho, int valor, MetricasBusca *metricas)
{
    metricas->comparacoes = 0;
    metricas->encontrado = 0;

    clock_t inicio = clock();

    for (int i = 0; i < tamanho; i++)
    {
        metricas->comparacoes++;
        if (vetor[i] == valor)
        {
            metricas->encontrado = 1;
            clock_t fim = clock();
            metricas->tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
            return i;
        }
    }

    clock_t fim = clock();
    metricas->tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
    return -1;
}

/**
 * Busca Binária
 * Complexidade: O(log n)
 * Requer vetor ordenado
 */
int busca_binaria(int *vetor, int tamanho, int valor, MetricasBusca *metricas)
{
    metricas->comparacoes = 0;
    metricas->encontrado = 0;

    clock_t inicio = clock();

    int esquerda = 0;
    int direita = tamanho - 1;

    while (esquerda <= direita)
    {
        int meio = esquerda + (direita - esquerda) / 2;

        metricas->comparacoes++;
        if (vetor[meio] == valor)
        {
            metricas->encontrado = 1;
            clock_t fim = clock();
            metricas->tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
            return meio;
        }

        metricas->comparacoes++;
        if (vetor[meio] < valor)
        {
            esquerda = meio + 1;
        }
        else
        {
            direita = meio - 1;
        }
    }

    clock_t fim = clock();
    metricas->tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
    return -1;
}

/**
 * Selection Sort (necessário para ordenar antes da busca binária)
 */
void selection_sort(int *vetor, int tamanho)
{
    for (int i = 0; i < tamanho - 1; i++)
    {
        int min_idx = i;

        for (int j = i + 1; j < tamanho; j++)
        {
            if (vetor[j] < vetor[min_idx])
            {
                min_idx = j;
            }
        }

        if (min_idx != i)
        {
            int temp = vetor[i];
            vetor[i] = vetor[min_idx];
            vetor[min_idx] = temp;
        }
    }
}

/**
 * Carrega um vetor de um arquivo binário
 */
int *carregar_arquivo(const char *nome_arquivo, int *tamanho)
{
    FILE *arquivo = fopen(nome_arquivo, "rb");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir arquivo %s\n", nome_arquivo);
        return NULL;
    }

    fread(tamanho, sizeof(int), 1, arquivo);

    int *vetor = (int *)malloc((*tamanho) * sizeof(int));
    if (vetor == NULL)
    {
        printf("Erro ao alocar memória\n");
        fclose(arquivo);
        return NULL;
    }

    fread(vetor, sizeof(int), *tamanho, arquivo);

    fclose(arquivo);
    return vetor;
}

/**
 * Salva os resultados em um arquivo CSV
 */
void salvar_resultados_busca(const char *arquivo_saida, const char *algoritmo,
                             const char *tipo_busca, int tamanho, int valor,
                             MetricasBusca *metricas, double tempo_ordenacao)
{
    FILE *arquivo = fopen(arquivo_saida, "a");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir arquivo de resultados\n");
        return;
    }

    fprintf(arquivo, "%s,%s,%d,%d,%d,%lld,%.6f,%.6f\n",
            algoritmo, tipo_busca, tamanho, valor,
            metricas->encontrado, metricas->comparacoes,
            metricas->tempo_ms, tempo_ordenacao);

    fclose(arquivo);
}

/**
 * Programa principal
 */
int main()
{
    printf("=== Análise de Algoritmos de Busca ===\n\n");

    // Cria/limpa o arquivo de resultados
    FILE *arquivo = fopen("../resultados/resultados_busca.csv", "w");
    if (arquivo != NULL)
    {
        fprintf(arquivo, "Algoritmo,TipoBusca,Tamanho,Valor,Encontrado,Comparacoes,TempoBuscaMS,TempoOrdenacaoMS\n");
        fclose(arquivo);
    }

    // Carrega o arquivo grande aleatório
    printf("Carregando arquivo grande_aleatorio.bin...\n");
    int tamanho;
    int *vetor_original = carregar_arquivo("dados/grande_aleatorio.bin", &tamanho);

    if (vetor_original == NULL)
    {
        return 1;
    }

    printf("Arquivo carregado com %d elementos\n\n", tamanho);

    // Define valores para buscar
    int valor_existente = vetor_original[tamanho / 2]; // Valor do meio
    int valor_inexistente = tamanho * 10 + 1;          // Valor que não existe

    printf("Valor existente escolhido: %d\n", valor_existente);
    printf("Valor inexistente escolhido: %d\n\n", valor_inexistente);

    // ========== BUSCA SEQUENCIAL ==========
    printf("--- Busca Sequencial (Vetor não ordenado) ---\n");

    // Busca valor existente
    MetricasBusca metricas;
    printf("  Buscando valor existente (%d)... ", valor_existente);
    int pos = busca_sequencial(vetor_original, tamanho, valor_existente, &metricas);
    printf("%s\n", metricas.encontrado ? "ENCONTRADO" : "NÃO ENCONTRADO");
    printf("    Posição: %d | Comparações: %lld | Tempo: %.6f ms\n", pos, metricas.comparacoes, metricas.tempo_ms);
    salvar_resultados_busca("../resultados/resultados_busca.csv", "BuscaSequencial",
                            "ValorExistente", tamanho, valor_existente, &metricas, 0.0);

    // Busca valor inexistente
    printf("  Buscando valor inexistente (%d)... ", valor_inexistente);
    pos = busca_sequencial(vetor_original, tamanho, valor_inexistente, &metricas);
    printf("%s\n", metricas.encontrado ? "ENCONTRADO" : "NÃO ENCONTRADO");
    printf("    Comparações: %lld | Tempo: %.6f ms\n", metricas.comparacoes, metricas.tempo_ms);
    salvar_resultados_busca("../resultados/resultados_busca.csv", "BuscaSequencial",
                            "ValorInexistente", tamanho, valor_inexistente, &metricas, 0.0);

    // ========== BUSCA BINÁRIA ==========
    printf("\n--- Busca Binária (Requer ordenação) ---\n");

    // Cria cópia do vetor para ordenar
    int *vetor_ordenado = (int *)malloc(tamanho * sizeof(int));
    if (vetor_ordenado == NULL)
    {
        printf("Erro ao alocar memória\n");
        free(vetor_original);
        return 1;
    }

    for (int i = 0; i < tamanho; i++)
    {
        vetor_ordenado[i] = vetor_original[i];
    }

    // Ordena o vetor e mede o tempo
    printf("  Ordenando vetor... ");
    fflush(stdout);
    clock_t inicio_ord = clock();
    selection_sort(vetor_ordenado, tamanho);
    clock_t fim_ord = clock();
    double tempo_ordenacao = ((double)(fim_ord - inicio_ord) / CLOCKS_PER_SEC) * 1000.0;
    printf("OK (%.3f ms)\n", tempo_ordenacao);

    // Busca valor existente
    printf("  Buscando valor existente (%d)... ", valor_existente);
    pos = busca_binaria(vetor_ordenado, tamanho, valor_existente, &metricas);
    printf("%s\n", metricas.encontrado ? "ENCONTRADO" : "NÃO ENCONTRADO");
    printf("    Posição: %d | Comparações: %lld | Tempo: %.6f ms\n", pos, metricas.comparacoes, metricas.tempo_ms);
    salvar_resultados_busca("../resultados/resultados_busca.csv", "BuscaBinaria",
                            "ValorExistente", tamanho, valor_existente, &metricas, tempo_ordenacao);

    // Busca valor inexistente
    printf("  Buscando valor inexistente (%d)... ", valor_inexistente);
    pos = busca_binaria(vetor_ordenado, tamanho, valor_inexistente, &metricas);
    printf("%s\n", metricas.encontrado ? "ENCONTRADO" : "NÃO ENCONTRADO");
    printf("    Comparações: %lld | Tempo: %.6f ms\n", metricas.comparacoes, metricas.tempo_ms);
    salvar_resultados_busca("../resultados/resultados_busca.csv", "BuscaBinaria",
                            "ValorInexistente", tamanho, valor_inexistente, &metricas, tempo_ordenacao);

    // ========== ANÁLISE COMPARATIVA ==========
    printf("\n=== Análise Comparativa ===\n");
    printf("Tamanho do vetor: %d elementos\n", tamanho);
    printf("Tempo de ordenação: %.3f ms\n", tempo_ordenacao);
    printf("\nBusca Binária é mais rápida, mas requer ordenação prévia.\n");
    printf("Se você precisa fazer múltiplas buscas, o custo da ordenação\n");
    printf("pode ser amortizado. Para uma única busca, considere o custo total.\n");

    printf("\n=== Análise concluída! ===\n");
    printf("Resultados salvos em: ../resultados/resultados_busca.csv\n");

    free(vetor_original);
    free(vetor_ordenado);

    return 0;
}
