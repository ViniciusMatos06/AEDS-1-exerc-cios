#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void letraMaisFrequente(char texto[]) {
    int frequencia[26] = {0}; // vetor para contar ocorrências de cada letra
    int i;

    // percorre o texto
    for (i = 0; texto[i] != '\0'; i++) {
        char c = tolower(texto[i]); // vai converter para minúscula

        if (c >= 'a' && c <= 'z') { // só conta letras (MEU VETERANO ME AJUDOU NESSA KKK)
            frequencia[c - 'a']++;
        }
    }

    // aq é pra encontrar a letra mais frequente
    int max = 0;
    char letra = '\0';
    for (i = 0; i < 26; i++) {
        if (frequencia[i] > max) {
            max = frequencia[i];
            letra = 'a' + i;
        }
    }
    if (max > 0)
        printf("A letra que mais aparece e '%c' (%d vezes)\n", letra, max);
    else
        printf("Nenhuma letra encontrada.\n");
}

int main() {
    char texto[200];

    printf("Digite um texto: ");
    fgets(texto, sizeof(texto), stdin);
    letraMaisFrequente(texto);

    return 0;
}
