#include <stdio.h>
#include <stdlib.h>

//procedimento que vai ler o vetor

void leVetor (int vetor[], int tamanho , char nome){
    printf("Preencha o vetor %c\n",nome);
    for (int i = 0; i<tamanho;i++ ){
        printf("Preencha o vetor numero %d:\n",i+1); //importante pois se nao vai iniciar aq no 0.
        scanf("%d", &vetor[i]);
        }
    }


 //soma os vetores
void somarVetores(int v1[], int v2[],int somaVetor[],int tamanho){
        for (int i=0; i<tamanho; i++){
            somaVetor [i]= v1[i]+ v2[i];
        }
}


//essa funcao aq vai mostrar o valor do vetor no indice i
void exibeVetor(int vetor[],int tamanho,char nome){
    printf("\nVetor %c:",nome);
    for (int i = 0; i<tamanho;i++){
        printf(" %d ",vetor[i]);
    }
}



int main()
{
  int v1[10],v2[10],somaVetor[10],tamanho=10;

  leVetor(v1,tamanho,'X');
  leVetor(v2,tamanho ,'Y');

  somarVetores(v1,v2,somaVetor,tamanho);

  exibeVetor(v1,tamanho,'X');
  exibeVetor(v2,tamanho,'Y');
  exibeVetor(somaVetor,tamanho,'Z'); //esse vetor é somente a soma de v1 com o v2.


  return 0;

}
//boa :)
