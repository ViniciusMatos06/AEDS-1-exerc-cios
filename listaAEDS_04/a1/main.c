#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void contarProdutos (char *nomeArquivo){
    FILE *arquivo;
    int linha=0;
    int linhaNaoVazia=0;
    int caractere;
    arquivo = fopen(nomeArquivo, "r");
    while (caractere=fgetc(arquivo)!= EOF){
        if (caractere=="\n"){
            linha++;
            linhaNaoVazia=0;
        } else {
            linhaNaoVazia=1;
        }
    }
    if (linhaNaoVazia){
        linha++;
    }
    fclose(arquivo);
    printf("Numero de produtos de %s = %d",nomeArquivo,linha);

}


int main()
{
  char nome[20];
  printf("Digite o nome que voce quer para o arquivo (tem que possuir .txt):\n");
  scanf("%19s",nome);

  contarProdutos(nome);
  return 0;
}
