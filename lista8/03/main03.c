#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINHA 256
#define NOME_ARQUIVO_ENTRADA "produtos.csv"

void separar_dados_por_categoria() {
    FILE *entrada;
    FILE *saida_eletronicos = NULL;
    FILE *saida_alimentos = NULL;
    FILE *saida_limpeza = NULL;
    char linha[MAX_LINHA];
    char linha_copia[MAX_LINHA];
    char *categoria = NULL;
    char *cabecalho = NULL;

    entrada = fopen(NOME_ARQUIVO_ENTRADA, "r");
    if (entrada == NULL) {
        printf("ERRO: Não foi possível abrir o arquivo \"%s\". Certifique-se de que ele existe.\n", NOME_ARQUIVO_ENTRADA);
        return;
    }

    saida_eletronicos = fopen("eletronicos.csv", "w");
    saida_alimentos = fopen("alimentos.csv", "w");
    saida_limpeza = fopen("limpeza.csv", "w");

    if (saida_eletronicos == NULL || saida_alimentos == NULL || saida_limpeza == NULL) {
        printf("ERRO: Não foi possível criar um ou mais arquivos de saída.\n");
        // Fechar arquivos já abertos antes de sair
        if (entrada) fclose(entrada);
        if (saida_eletronicos) fclose(saida_eletronicos);
        if (saida_alimentos) fclose(saida_alimentos);
        if (saida_limpeza) fclose(saida_limpeza);
        return;
    }

    if (fgets(linha, MAX_LINHA, entrada) != NULL) {
        linha[strcspn(linha, "\n")] = '\0';

        cabecalho = strdup(linha); // strdup cria uma cópia dinâmica da string

        if (cabecalho != NULL) {
            fprintf(saida_eletronicos, "%s\n", cabecalho);
            fprintf(saida_alimentos, "%s\n", cabecalho);
            fprintf(saida_limpeza, "%s\n", cabecalho);
            free(cabecalho);
        }
    } else {
        printf("AVISO: O arquivo de entrada está vazio.\n");
    }


    // 4. Ler o restante das linhas e separar
    while (fgets(linha, MAX_LINHA, entrada) != NULL) {

        strcpy(linha_copia, linha);

        // Remover a quebra de linha para análise da categoria com strtok (mas manter na linha_copia)
        linha[strcspn(linha, "\n")] = '\0';

        // Usar strtok para encontrar a Categoria (3º campo)
        char *token;

        // 1. ID_Produto
        token = strtok(linha, ",");
        if (token == NULL) continue;

        // 2. Nome
        token = strtok(NULL, ",");
        if (token == NULL) continue;

        // 3. Categoria
        categoria = strtok(NULL, ",");
        if (categoria == NULL) continue;

        // 5. Comparar a categoria e escrever a linha completa na saída correta
        if (strcmp(categoria, "Eletronicos") == 0) {
            fprintf(saida_eletronicos, "%s", linha_copia);
        } else if (strcmp(categoria, "Alimentos") == 0) {
            fprintf(saida_alimentos, "%s", linha_copia);
        } else if (strcmp(categoria, "Limpeza") == 0) {
            fprintf(saida_limpeza, "%s", linha_copia);
        }
    }

    fclose(entrada);
    fclose(saida_eletronicos);
    fclose(saida_alimentos);
    fclose(saida_limpeza);

    printf("\nDados separados com sucesso nos seguintes arquivos:\n");
    printf("- eletronicos.csv\n");
    printf("- alimentos.csv\n");
    printf("- limpeza.csv\n");
}

int main() {
    printf("Iniciando a separação dos dados de \"%s\"...\n", NOME_ARQUIVO_ENTRADA);
    separar_dados_por_categoria();

    return 0;
}
