/**
 * Gerador de Dados Binários
 * Gera arquivos binários com vetores de inteiros em diferentes tamanhos e cenários
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Tamanhos dos vetores
#define PEQUENO 1000
#define MEDIO 10000
#define GRANDE 100000

/**
 * Gera um vetor com valores aleatórios
 */
void gerar_aleatorio(int *vetor, int tamanho)
{
    for (int i = 0; i < tamanho; i++)
    {
        vetor[i] = rand() % (tamanho * 10);
    }
}

/**
 * Gera um vetor com valores em ordem crescente
 */
void gerar_crescente(int *vetor, int tamanho)
{
    for (int i = 0; i < tamanho; i++)
    {
        vetor[i] = i;
    }
}

/**
 * Gera um vetor com valores em ordem decrescente
 */
void gerar_decrescente(int *vetor, int tamanho)
{
    for (int i = 0; i < tamanho; i++)
    {
        vetor[i] = tamanho - i - 1;
    }
}

/**
 * Salva o vetor em um arquivo binário
 */
int salvar_arquivo(const char *nome_arquivo, int *vetor, int tamanho)
{
    FILE *arquivo = fopen(nome_arquivo, "wb");
    if (arquivo == NULL)
    {
        printf("Erro ao criar arquivo %s\n", nome_arquivo);
        return 0;
    }

    // Escreve o tamanho do vetor
    fwrite(&tamanho, sizeof(int), 1, arquivo);

    // Escreve os elementos do vetor
    fwrite(vetor, sizeof(int), tamanho, arquivo);

    fclose(arquivo);
    printf("Arquivo %s gerado com sucesso (%d elementos)\n", nome_arquivo, tamanho);
    return 1;
}

/**
 * Gera todos os arquivos de dados
 */
void gerar_todos_arquivos()
{
    int tamanhos[] = {PEQUENO, MEDIO, GRANDE};
    const char *nomes_tamanhos[] = {"pequeno", "medio", "grande"};
    const char *nomes_cenarios[] = {"aleatorio", "crescente", "decrescente"};

    for (int i = 0; i < 3; i++)
    {
        int tamanho = tamanhos[i];
        int *vetor = (int *)malloc(tamanho * sizeof(int));

        if (vetor == NULL)
        {
            printf("Erro ao alocar memória para vetor de tamanho %d\n", tamanho);
            continue;
        }

        // Gera arquivo aleatório
        gerar_aleatorio(vetor, tamanho);
        char nome_arquivo[100];
        sprintf(nome_arquivo, "dados/%s_%s.bin", nomes_tamanhos[i], nomes_cenarios[0]);
        salvar_arquivo(nome_arquivo, vetor, tamanho);

        // Gera arquivo crescente
        gerar_crescente(vetor, tamanho);
        sprintf(nome_arquivo, "dados/%s_%s.bin", nomes_tamanhos[i], nomes_cenarios[1]);
        salvar_arquivo(nome_arquivo, vetor, tamanho);

        // Gera arquivo decrescente
        gerar_decrescente(vetor, tamanho);
        sprintf(nome_arquivo, "dados/%s_%s.bin", nomes_tamanhos[i], nomes_cenarios[2]);
        salvar_arquivo(nome_arquivo, vetor, tamanho);

        free(vetor);
    }
}

int main()
{
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    printf("=== Gerador de Dados para Análise de Algoritmos ===\n\n");
    printf("Gerando arquivos binários...\n\n");

    gerar_todos_arquivos();

    printf("\n=== Geração concluída! ===\n");
    printf("Total de arquivos gerados: 9\n");
    printf("Os arquivos estão no diretório: dados/\n");

    return 0;
}
