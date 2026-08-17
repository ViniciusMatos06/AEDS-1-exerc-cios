#include <stdio.h>
#include <stdlib.h>



void preencheVetor(float nota[], int quantidade ){
    printf("Preencha as notas de 15 alunos\n");
    for(int i = 0;i<quantidade;i++){
        printf("Digite a nota do aluno %d\n", i+1);
        scanf("%f",&nota[i]);
    }
}

float retornaMaiorNota (float nota[], int quantidade){
         float maior = nota[0];
         for(int i=1;i<quantidade;i++){ // aq eu coloquei pra iniciar no 1 pq o maior ja é igual a nota[0]
            if ( nota[i]>maior){ //se eu iniciasse com 0 no for, aq nunca seria verdadeiro, pq nota[0] > nota [0];
                maior = nota[i];
            }
         }
         return maior;
    }


void exibeAPorcentagem(float nota[],int quantidade,float maior){
    printf("A maior nota é %.2f\n",maior);
    printf("Percentuais em relacao a %.2f\n",maior);

    for(int i = 0; i<quantidade; i++){
        float porcentagem = (nota[i]/maior)*100;
        printf("Aluno %2d: Nota = %.2f -> %.2f%% da maior nota\n", i + 1, nota[i], porcentagem);
    }
}

int main()
{
   int quantidade = 15;
   float nota[15];
   float maior;

   preencheVetor(nota,quantidade);
   maior = retornaMaiorNota(nota,quantidade);
   exibeAPorcentagem(nota,quantidade,maior);

    return 0;
}
