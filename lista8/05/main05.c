#include <stdio.h>
#include <stdlib.h>

#define ARQUIVO_ENTRADA "produtos.csv"
#define ARQUIVO_SAIDA_BINARIO "produtos.bin"

void copiar_para_binario() {
    FILE *entrada;
    FILE *saida;
    int caractere;

    entrada = fopen(ARQUIVO_ENTRADA, "r");
    if (entrada == NULL) {
        printf("ERRO: Não foi possível abrir o arquivo de entrada \"%s\".\n", ARQUIVO_ENTRADA);
        return;
    }
    saida = fopen(ARQUIVO_SAIDA_BINARIO, "wb");
    if (saida == NULL) {
        printf("ERRO: Não foi possível criar o arquivo binário de saída \"%s\".\n", ARQUIVO_SAIDA_BINARIO);
        fclose(entrada);
        return;
    }

    printf("Iniciando a cópia de \"%s\" para \"%s\"...\n", ARQUIVO_ENTRADA, ARQUIVO_SAIDA_BINARIO);

    while ((caractere = fgetc(entrada)) != EOF) {

        if (fputc(caractere, saida) == EOF) {
            printf("ERRO: Falha ao escrever dados no arquivo binário.\n");
            break;
        }
    }

    fclose(entrada);
    fclose(saida);

    printf("Cópia concluída com sucesso. O arquivo \"%s\" foi criado.\n", ARQUIVO_SAIDA_BINARIO);
}

int main() {
    copiar_para_binario();

    return 0;
}
