    #include <stdio.h>
    #include <stdlib.h>



    void mesclaVetores (int v1[],int v2[],int v3[],int tamanho){
        int i=0;
        int j=0;
        int k=0;


        while (i<tamanho && j<tamanho){
            if (v1[i]<v2[j]){
                v3[k++]=v1[i++]; //ex: v1[2]>v2[2] {v3[2]=v1[2]} q exercicio complexo mds
            } else {
                v3[k++]=v2[j++];
            }
        }
        // Copia o restante do vetor X (se sobrar)
        while (i < tamanho){
            v3[k++] = v1[i++];
        }


        // Copia o restante do vetor Y (se sobrar)
        while (j < tamanho){
            v3[k++] = v2[j++];
        }



        }



    int main()
    {
        int v1[5],v2[5],v3[10];
        int tamanho = 5;

        printf("Digite 5 valores para X de forma ordenada;\n");
        for ( int i = 0; i<tamanho;i++){
            scanf("%d",&v1[i]);
        }

        printf("Agora, digite 5 valores para Y de forma ordenada:\n");
        for(int b=0;b<tamanho;b++){
            scanf("%d",&v2[b]);
        }



        mesclaVetores(v1,v2,v3,tamanho);

       printf("V3 em ordem crescente (de acordo com os valores que voce atribuiu nos vetores anteriores ) :\n");
                for(int s = 0; s < 10;s++){
                    printf("%d\n", v3[s]);
                }


            return 0;

    }
