#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIAS 100
#define MAX_LINHA 256
#define MAX_NOME_CATEGORIA 50


typedef struct {
    char nome[MAX_NOME_CATEGORIA];
    int quantidade;
} ContagemCategoria;

void processar_dados(const char *nome_arquivo) {
    FILE *arquivo;
    char linha[MAX_LINHA];
    ContagemCategoria categorias[MAX_CATEGORIAS];
    int num_categorias = 0;


    arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        printf("ERRO: Não foi possível abrir o arquivo \"%s\".\n", nome_arquivo);
        return;
    }

    if (fgets(linha, MAX_LINHA, arquivo) == NULL) {
        printf("ERRO: O arquivo está vazio ou não possui cabeçalho.\n");
        fclose(arquivo);
        return;
    }


    while (fgets(linha, MAX_LINHA, arquivo) != NULL) {
        linha[strcspn(linha, "\n")] = 0;

        char *token;
        char *categoria = NULL;
        int campo_atual = 0;

        // 1. ID_Produto
        token = strtok(linha, ",");
        if (token == NULL) continue;

        // 2. Nome
        token = strtok(NULL, ",");
        if (token == NULL) continue;

        // 3. Categoria
        categoria = strtok(NULL, ",");
        if (categoria == NULL) continue;

        // 4. Preco
        token = strtok(NULL, ",");
        if (token == NULL) continue;

        // 5. Quantidade (Essa é a quantidade em estoque, não a contagem de tipos de produtos)
        char *quantidade_str = strtok(NULL, ",");
        if (quantidade_str == NULL) continue;


        int i;
        int categoria_encontrada = 0;
        for (i = 0; i < num_categorias; i++) {
            if (strcmp(categorias[i].nome, categoria) == 0) {
                categorias[i].quantidade++;
                categoria_encontrada = 1;
                break;
            }
        }

        if (!categoria_encontrada) {
            if (num_categorias < MAX_CATEGORIAS) {
                strncpy(categorias[num_categorias].nome, categoria, MAX_NOME_CATEGORIA - 1);
                categorias[num_categorias].nome[MAX_NOME_CATEGORIA - 1] = '\0';
                categorias[num_categorias].quantidade = 1;
                num_categorias++;
            } else {
                printf("AVISO: Limite de categorias atingido (%d). Contagem parcial.\n", MAX_CATEGORIAS);
                break;
            }
        }
    }

    fclose(arquivo);

    printf("\n--- Quantidade de Tipos de Produtos por Categoria ---\n");
    if (num_categorias == 0) {
        printf("Nenhuma categoria encontrada no arquivo.\n");
    } else {
        for (int i = 0; i < num_categorias; i++) {
            printf("| %-20s | %-10d |\n", categorias[i].nome, categorias[i].quantidade);
        }
    }
    printf("----------------------------------------------------\n");
}

int main() {
    char nome_arquivo_digitado[100];

    printf("Digite o nome do arquivo CSV (ex: produtos.csv): ");

    if (fgets(nome_arquivo_digitado, sizeof(nome_arquivo_digitado), stdin) != NULL) {

        nome_arquivo_digitado[strcspn(nome_arquivo_digitado, "\n")] = 0;
    } else {

        printf("Erro na leitura do nome do arquivo.\n");
        return 1;
    }

    processar_dados(nome_arquivo_digitado);

    return 0;
}
