#include <stdio.h>
#include <stdlib.h>
i
void contarProdutos(const char *nomeArquivo);

int main() {
    char nomeArquivo[100];


    printf("Digite o nome do arquivo (ex: produtos.csv): ");
    if (scanf("%99s", nomeArquivo) != 1) {
        printf("Erro ao ler o nome do arquivo.\n");
        return 1;
    }
    contarProdutos(nomeArquivo);

    return 0;
}

void contarProdutos(const char *nomeArquivo) {
    FILE *arquivo;
    int caractere;
    int countLinhas = 0;
    int linhaNaoVazia = 0;
    arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo");
        return;
    }

    // pesquisei e descobri que esse EOF é o end of file, ou seja fim do arquivo
    while ((caractere = fgetc(arquivo)) != EOF) {
        // se o caractere lido for uma quebra de linha ('\n'),
        // incrementa o contador de linhas
        if (caractere == '\n') {
            countLinhas++;
            linhaNaoVazia = 0;
        } else {
            // se um caractere que não seja '\n' for lido,
            // significa que tem uma linha (ou parte dela) q nn ta vazia
            linhaNaoVazia = 1;
        }
    }

    if (linhaNaoVazia) {
        countLinhas++;
    }

    fclose(arquivo);

    printf("\n--- Resultado da Contagem ---\n");
    printf("O arquivo '%s' contem **%d** produtos (linhas).\n", nomeArquivo, countLinhas);
    printf("------------------------------\n");
}

