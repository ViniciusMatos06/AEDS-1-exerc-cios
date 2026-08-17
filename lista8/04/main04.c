#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINHA 256
#define MAX_CATEGORIAS 100
#define MAX_NOME_CATEGORIA 50
#define NOME_ARQUIVO_ENTRADA "produtos.csv"

typedef struct {
    char nome[MAX_NOME_CATEGORIA];
    double soma_precos;
    double preco_total_inventario;
    int count_produtos;
    int quantidade_total;
} EstatisticasCategoria;


void salvar_estatisticas(const EstatisticasCategoria *stats) {
    FILE *arquivo_saida;
    char nome_arquivo[MAX_NOME_CATEGORIA + 10];

    snprintf(nome_arquivo, sizeof(nome_arquivo), "%s_stats.txt", stats->nome);

    arquivo_saida = fopen(nome_arquivo, "w");
    if (arquivo_saida == NULL) {
        printf("ERRO: Não foi possível criar o arquivo de saída \"%s\".\n", nome_arquivo);
        return;
    }

    double preco_medio = (stats->count_produtos > 0) ? (stats->soma_precos / stats->count_produtos) : 0.0;

    fprintf(arquivo_saida, "=== Estatísticas da Categoria: %s ===\n", stats->nome);
    fprintf(arquivo_saida, "1. Quantidade de Tipos de Produtos: %d\n", stats->count_produtos);
    fprintf(arquivo_saida, "2. Preço Total (Soma dos preços individuais): R$ %.2f\n", stats->soma_precos);
    fprintf(arquivo_saida, "3. Preço Médio: R$ %.2f\n", preco_medio);
    fprintf(arquivo_saida, "4. Quantidade Total em Estoque: %d unidades\n", stats->quantidade_total);

    fclose(arquivo_saida);
    printf("Estatísticas salvas em: %s\n", nome_arquivo);
}


void calcular_e_salvar_estatisticas() {
    FILE *entrada;
    char linha[MAX_LINHA];
    EstatisticasCategoria categorias[MAX_CATEGORIAS] = {0};
    int num_categorias = 0;

    entrada = fopen(NOME_ARQUIVO_ENTRADA, "r");
    if (entrada == NULL) {
        printf("ERRO: Não foi possível abrir o arquivo \"%s\". Certifique-se de que ele existe.\n", NOME_ARQUIVO_ENTRADA);
        return;
    }

    if (fgets(linha, MAX_LINHA, entrada) == NULL) {
        printf("AVISO: O arquivo de entrada está vazio.\n");
        fclose(entrada);
        return;
    }

    while (fgets(linha, MAX_LINHA, entrada) != NULL) {
        linha[strcspn(linha, "\n")] = '\0';
        char linha_copy[MAX_LINHA];
        strcpy(linha_copy, linha);


        char *token;
        char *categoria_str = NULL;
        char *preco_str = NULL;
        char *quantidade_str = NULL;

        token = strtok(linha_copy, ",");
        if (token == NULL) continue;

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        categoria_str = strtok(NULL, ",");
        if (categoria_str == NULL) continue;

        preco_str = strtok(NULL, ",");
        if (preco_str == NULL) continue;

        quantidade_str = strtok(NULL, ",");
        if (quantidade_str == NULL) continue;

        double preco = atof(preco_str);
        int quantidade = atoi(quantidade_str);

        int i;
        int categoria_index = -1;
        for (i = 0; i < num_categorias; i++) {
            if (strcmp(categorias[i].nome, categoria_str) == 0) {
                categoria_index = i;
                break;
            }
        }

        if (categoria_index == -1) {
            if (num_categorias < MAX_CATEGORIAS) {
                strncpy(categorias[num_categorias].nome, categoria_str, MAX_NOME_CATEGORIA - 1);
                categorias[num_categorias].nome[MAX_NOME_CATEGORIA - 1] = '\0';
                categoria_index = num_categorias;
                num_categorias++;
            } else {
                printf("AVISO: Limite de categorias atingido (%d).\n", MAX_CATEGORIAS);
                continue;
            }
        }

        categorias[categoria_index].soma_precos += preco;
        categorias[categoria_index].preco_total_inventario += (preco * quantidade);
        categorias[categoria_index].count_produtos++;
        categorias[categoria_index].quantidade_total += quantidade;
    }

    fclose(entrada);
    printf("\nIniciando o salvamento das estatísticas...\n");
    for (int i = 0; i < num_categorias; i++) {
        salvar_estatisticas(&categorias[i]);
    }
}

int main() {
    calcular_e_salvar_estatisticas();

    return 0;
}
