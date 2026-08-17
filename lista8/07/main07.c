#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_LIVROS 5
#define MAX_STRING 100
#define NOME_ARQUIVO "livros.bin"

typedef struct {
    char titulo[MAX_STRING];
    char autor[MAX_STRING];
    int ano_publicacao;
    int num_paginas;
} Livro;

void ler_e_processar_livros(Livro livros[]);
void encontrar_e_exibir_estatisticas(const Livro livros[]);
void salvar_dados_binario(const Livro livros[]);
void visualizar_dados_binario();

int main() {
    int opcao;
    Livro biblioteca[NUM_LIVROS];

    do {
        printf("\n=== Menu Biblioteca ===\n");
        printf("1. Ler, Processar e Salvar dados de %d livros (Arquivo Binário)\n", NUM_LIVROS);
        printf("2. Visualizar dados no arquivo binário\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("opcao inválida. Tente novamente.\n");
            while (getchar() != '\n');
            opcao = -1;
            continue;
        }
        while (getchar() != '\n');

        switch (opcao) {
            case 1:
                ler_e_processar_livros(biblioteca);
                encontrar_e_exibir_estatisticas(biblioteca);
                salvar_dados_binario(biblioteca);
                break;
            case 2:
                visualizar_dados_binario();
                break;
            case 0:
                printf("Saindo do programa.\n");
                break;
            default:
                printf("opcao inválida. Escolha 1, 2 ou 0.\n");
        }
    } while (opcao != 0);

    return 0;
}

void ler_e_processar_livros(Livro livros[]) {
    printf("\n--- Leitura dos Dados dos %d Livros ---\n", NUM_LIVROS);

    for (int i = 0; i < NUM_LIVROS; i++) {
        printf("\nLivro %d de %d:\n", i + 1, NUM_LIVROS);

        printf("Título: ");
        if (fgets(livros[i].titulo, MAX_STRING, stdin) != NULL) {
            livros[i].titulo[strcspn(livros[i].titulo, "\n")] = '\0';
        }

        printf("Autor: ");
        if (fgets(livros[i].autor, MAX_STRING, stdin) != NULL) {
            livros[i].autor[strcspn(livros[i].autor, "\n")] = '\0';
        }

        printf("Ano de Publicação (int): ");
        if (scanf("%d", &livros[i].ano_publicacao) != 1) {
            printf("Erro na leitura do ano. \n");
            i--;
        }
        printf("Número de Páginas (int): ");
        if (scanf("%d", &livros[i].num_paginas) != 1) {
            printf("Erro na leitura das páginas. \n");
            i--;
        }
        while (getchar() != '\n');
    }
}

void encontrar_e_exibir_estatisticas(const Livro livros[]) {
    int indice_mais_antigo = 0;
    int indice_mais_paginas = 0;

    for (int i = 1; i < NUM_LIVROS; i++) {
        if (livros[i].ano_publicacao < livros[indice_mais_antigo].ano_publicacao) {
            indice_mais_antigo = i;
        }

        if (livros[i].num_paginas > livros[indice_mais_paginas].num_paginas) {
            indice_mais_paginas = i;
        }
    }

    printf("\n--- Estatísticas Encontradas ---\n");
    printf("Livro mais antigo:\n");
    printf("  Título: **%s**\n", livros[indice_mais_antigo].titulo);
    printf("  Autor: %s\n", livros[indice_mais_antigo].autor);
    printf("  Ano: **%d**\n", livros[indice_mais_antigo].ano_publicacao);

    printf("\nLivro com maior número de páginas:\n");
    printf("  Título: **%s**\n", livros[indice_mais_paginas].titulo);
    printf("  Autor: %s\n", livros[indice_mais_paginas].autor);
    printf("  Páginas: **%d**\n", livros[indice_mais_paginas].num_paginas);
    printf("--------------------------------\n");
}

void salvar_dados_binario(const Livro livros[]) {
    FILE *arquivo = fopen(NOME_ARQUIVO, "wb");

    if (arquivo == NULL) {
        printf("ERRO: Não foi possível abrir o arquivo binário para escrita.\n");
        return;
    }

    size_t escritos = fwrite(livros, sizeof(Livro), NUM_LIVROS, arquivo);

    fclose(arquivo);

    if (escritos == NUM_LIVROS) {
        printf("Dados de %d livros salvos com sucesso no arquivo BINÁRIO: \"%s\".\n", NUM_LIVROS, NOME_ARQUIVO);
    } else {
        printf("ERRO: Ocorreu um erro ao escrever todos os dados no arquivo binário.\n");
    }
}

void visualizar_dados_binario() {
    FILE *arquivo = fopen(NOME_ARQUIVO, "rb");
    Livro livro_lido;
    int count = 0;

    if (arquivo == NULL) {
        printf("ERRO: Não foi possível abrir o arquivo \"%s\" para leitura.\n", NOME_ARQUIVO);
        printf("Execute a Opção 1 para criar o arquivo.\n");
        return;
    }

    printf("\n--- Conteúdo do Arquivo Binário: %s ---\n", NOME_ARQUIVO);
    printf("--------------------------------------------------------------------------\n");
    printf("| %-30s | %-15s | Ano | Páginas |\n", "Título", "Autor");
    printf("--------------------------------------------------------------------------\n");

    while (fread(&livro_lido, sizeof(Livro), 1, arquivo) == 1) {
        printf("| %-30s | %-15s | %-3d | %-7d |\n",
               livro_lido.titulo,
               livro_lido.autor,
               livro_lido.ano_publicacao,
               livro_lido.num_paginas);
        count++;
    }

    printf("--------------------------------------------------------------------------\n");
    printf("Total de %d registros lidos.\n", count);

    fclose(arquivo);
}
