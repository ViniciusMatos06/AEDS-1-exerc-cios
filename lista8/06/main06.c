#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_ALUNOS 10
#define MAX_NOME 50
#define MAX_LINHA 256 // CONSTANTE ADICIONADA PARA RESOLVER O ERRO DE COMPILAÇÃO
#define NOME_ARQUIVO "relatorio_alunos.txt"

typedef struct {
    int matricula;
    char nome[MAX_NOME];
    float p1, p2, p3;
    float media_individual;
} Aluno;

void ler_e_processar_dados(Aluno alunos[]);
void salvar_dados_e_media_geral(const Aluno alunos[], float media_geral_turma);
void visualizar_dados();

int main() {
    int opcao;
    Aluno turma[NUM_ALUNOS];

    do {
        printf("\n=== Menu Principal ===\n");
        printf("1. Ler, Processar e Salvar dados de %d alunos\n", NUM_ALUNOS);
        printf("2. Visualizar dados no arquivo\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Opção inválida. Tente novamente.\n");
            while (getchar() != '\n');
            opcao = -1;
            continue;
        }

        while (getchar() != '\n');

        switch (opcao) {
            case 1:
                ler_e_processar_dados(turma);
                break;
            case 2:
                visualizar_dados();
                break;
            case 0:
                printf("Saindo do programa. Até mais!\n");
                break;
            default:
                printf("Opção inválida. Por favor, escolha 1, 2 ou 0.\n");
        }
    } while (opcao != 0);

    return 0;
}

void ler_e_processar_dados(Aluno alunos[]) {
    float soma_medias = 0.0;

    printf("\n--- Leitura de Dados dos %d Alunos ---\n", NUM_ALUNOS);

    for (int i = 0; i < NUM_ALUNOS; i++) {
        printf("\nAluno %d de %d:\n", i + 1, NUM_ALUNOS);

        printf("Matrícula (inteiro): ");
        if (scanf("%d", &alunos[i].matricula) != 1) {
            printf("Erro na leitura da matrícula. Reiniciando a entrada para este aluno.\n");
            while (getchar() != '\n');
            i--;
            continue;
        }
        while (getchar() != '\n');

        printf("Nome: ");
        if (fgets(alunos[i].nome, MAX_NOME, stdin) != NULL) {
            alunos[i].nome[strcspn(alunos[i].nome, "\n")] = '\0';
        } else {
             printf("Erro na leitura do nome.\n");
             i--;
             continue;
        }

        printf("Nota P1: ");
        scanf("%f", &alunos[i].p1);
        printf("Nota P2: ");
        scanf("%f", &alunos[i].p2);
        printf("Nota P3: ");
        scanf("%f", &alunos[i].p3);
        while (getchar() != '\n');

        alunos[i].media_individual = (alunos[i].p1 + alunos[i].p2 + alunos[i].p3) / 3.0;
        soma_medias += alunos[i].media_individual;
    }

    float media_geral_turma = soma_medias / NUM_ALUNOS;

    salvar_dados_e_media_geral(alunos, media_geral_turma);
}

void salvar_dados_e_media_geral(const Aluno alunos[], float media_geral_turma) {
    FILE *arquivo = fopen(NOME_ARQUIVO, "w");

    if (arquivo == NULL) {
        printf("ERRO: Não foi possível abrir o arquivo para escrita.\n");
        return;
    }

    fprintf(arquivo, "========================================================\n");
    fprintf(arquivo, "| %-35s | %-9s | %-16s |\n", "Nome do Aluno", "Matrícula", "Média Individual");
    fprintf(arquivo, "========================================================\n");

    for (int i = 0; i < NUM_ALUNOS; i++) {
        fprintf(arquivo, "| %-35s | %-9d | %-16.2f |\n",
                alunos[i].nome,
                alunos[i].matricula,
                alunos[i].media_individual);
    }

    fprintf(arquivo, "--------------------------------------------------------\n");
    fprintf(arquivo, "| Média Geral da Turma: %-37.2f |\n", media_geral_turma);
    fprintf(arquivo, "--------------------------------------------------------\n");


    fclose(arquivo);
    printf("\nDados processados e salvos com sucesso no arquivo \"%s\".\n", NOME_ARQUIVO);
}

void visualizar_dados() {
    FILE *arquivo = fopen(NOME_ARQUIVO, "r");
    char linha[MAX_LINHA];

    if (arquivo == NULL) {
        printf("ERRO: Não foi possível abrir o arquivo \"%s\" para leitura.\n", NOME_ARQUIVO);
        printf("Certifique-se de ter executado a Opção 1 antes de tentar visualizar.\n");
        return;
    }

    printf("\n--- Conteúdo do Arquivo: %s ---\n", NOME_ARQUIVO);

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        printf("%s", linha);
    }

    printf("-----------------------------------------\n");

    fclose(arquivo);
}
