/**
 * Implementação de Algoritmos de Ordenação O(n²)
 * Com contadores de comparações e trocas
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura para armazenar métricas de desempenho
typedef struct
{
    long long comparacoes;
    long long trocas;
    double tempo_ms;
} Metricas;

/**
 * Selection Sort
 * Complexidade: O(n²) em todos os casos
 * Características: Sempre faz O(n²) comparações, mas apenas O(n) trocas
 */
void selection_sort(int *vetor, int tamanho, Metricas *metricas)
{
    metricas->comparacoes = 0;
    metricas->trocas = 0;

    clock_t inicio = clock();

    for (int i = 0; i < tamanho - 1; i++)
    {
        int min_idx = i;

        for (int j = i + 1; j < tamanho; j++)
        {
            metricas->comparacoes++;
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
            metricas->trocas++;
        }
    }

    clock_t fim = clock();
    metricas->tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
}

/**
 * Insertion Sort
 * Complexidade: O(n²) pior caso, O(n) melhor caso
 * Características: Eficiente para dados quase ordenados
 */
void insertion_sort(int *vetor, int tamanho, Metricas *metricas)
{
    metricas->comparacoes = 0;
    metricas->trocas = 0;

    clock_t inicio = clock();

    for (int i = 1; i < tamanho; i++)
    {
        int chave = vetor[i];
        int j = i - 1;

        while (j >= 0)
        {
            metricas->comparacoes++;
            if (vetor[j] > chave)
            {
                vetor[j + 1] = vetor[j];
                metricas->trocas++;
                j--;
            }
            else
            {
                break;
            }
        }

        vetor[j + 1] = chave;
    }

    clock_t fim = clock();
    metricas->tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
}

/**
 * Bubble Sort (Padrão)
 * Complexidade: O(n²) em todos os casos (sem otimização)
 * Características: Muitas trocas, ineficiente
 */
void bubble_sort(int *vetor, int tamanho, Metricas *metricas)
{
    metricas->comparacoes = 0;
    metricas->trocas = 0;

    clock_t inicio = clock();

    for (int i = 0; i < tamanho - 1; i++)
    {
        for (int j = 0; j < tamanho - i - 1; j++)
        {
            metricas->comparacoes++;
            if (vetor[j] > vetor[j + 1])
            {
                int temp = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = temp;
                metricas->trocas++;
            }
        }
    }

    clock_t fim = clock();
    metricas->tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
}

/**
 * Bubble Sort Otimizado
 * Complexidade: O(n²) pior caso, O(n) melhor caso
 * Características: Para se não houver trocas (vetor já ordenado)
 */
void bubble_sort_otimizado(int *vetor, int tamanho, Metricas *metricas)
{
    metricas->comparacoes = 0;
    metricas->trocas = 0;

    clock_t inicio = clock();

    int houve_troca;

    for (int i = 0; i < tamanho - 1; i++)
    {
        houve_troca = 0;

        for (int j = 0; j < tamanho - i - 1; j++)
        {
            metricas->comparacoes++;
            if (vetor[j] > vetor[j + 1])
            {
                int temp = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = temp;
                metricas->trocas++;
                houve_troca = 1;
            }
        }

        // Se não houve trocas, o vetor já está ordenado
        if (!houve_troca)
        {
            break;
        }
    }

    clock_t fim = clock();
    metricas->tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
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

    // Lê o tamanho do vetor
    fread(tamanho, sizeof(int), 1, arquivo);

    // Aloca memória para o vetor
    int *vetor = (int *)malloc((*tamanho) * sizeof(int));
    if (vetor == NULL)
    {
        printf("Erro ao alocar memória\n");
        fclose(arquivo);
        return NULL;
    }

    // Lê os elementos do vetor
    fread(vetor, sizeof(int), *tamanho, arquivo);

    fclose(arquivo);
    return vetor;
}

/**
 * Cria uma cópia de um vetor
 */
int *copiar_vetor(int *vetor, int tamanho)
{
    int *copia = (int *)malloc(tamanho * sizeof(int));
    if (copia == NULL)
    {
        printf("Erro ao alocar memória para cópia\n");
        return NULL;
    }
    memcpy(copia, vetor, tamanho * sizeof(int));
    return copia;
}

/**
 * Verifica se o vetor está ordenado
 */
int verificar_ordenacao(int *vetor, int tamanho)
{
    for (int i = 0; i < tamanho - 1; i++)
    {
        if (vetor[i] > vetor[i + 1])
        {
            return 0;
        }
    }
    return 1;
}

/**
 * Testa um algoritmo específico
 */
void testar_algoritmo(const char *nome_arquivo, const char *nome_algoritmo,
                      const char *tamanho_nome, const char *cenario,
                      void (*algoritmo)(int *, int, Metricas *))
{
    int tamanho;
    int *vetor_original = carregar_arquivo(nome_arquivo, &tamanho);

    if (vetor_original == NULL)
    {
        return;
    }

    int *vetor = copiar_vetor(vetor_original, tamanho);
    if (vetor == NULL)
    {
        free(vetor_original);
        return;
    }

    Metricas metricas;

    printf("  Executando %s... ", nome_algoritmo);
    fflush(stdout);

    algoritmo(vetor, tamanho, &metricas);

    // Verifica se está ordenado
    if (verificar_ordenacao(vetor, tamanho))
    {
        printf("OK - Tempo: %.3f ms | Comparações: %lld | Trocas: %lld\n",
               metricas.tempo_ms, metricas.comparacoes, metricas.trocas);
    }
    else
    {
        printf("ERRO - Vetor não está ordenado!\n");
    }

    free(vetor);
    free(vetor_original);
}

/**
 * Programa principal
 */
int main()
{
    printf("=== Análise de Algoritmos de Ordenação ===\n\n");

    const char *tamanhos[] = {"pequeno", "medio", "grande"};
    const char *cenarios[] = {"aleatorio", "crescente", "decrescente"};

    // Testa todos os algoritmos em todos os arquivos
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            char nome_arquivo[100];
            sprintf(nome_arquivo, "dados/%s_%s.bin", tamanhos[i], cenarios[j]);

            printf("\n--- Arquivo: %s_%s.bin ---\n", tamanhos[i], cenarios[j]);

            testar_algoritmo(nome_arquivo, "SelectionSort", tamanhos[i], cenarios[j], selection_sort);
            testar_algoritmo(nome_arquivo, "InsertionSort", tamanhos[i], cenarios[j], insertion_sort);
            testar_algoritmo(nome_arquivo, "BubbleSort", tamanhos[i], cenarios[j], bubble_sort);
            testar_algoritmo(nome_arquivo, "BubbleSortOtimizado", tamanhos[i], cenarios[j], bubble_sort_otimizado);
        }
    }

    printf("\n=== Análise concluída! ===\n");

    return 0;
}
