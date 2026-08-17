#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char* pegarURL(char url[]) {
    static char corpo[200];
    char *prefixo1 = "http://";
    char *prefixo2 = "https://";

    if (strncmp(url, prefixo1, strlen(prefixo1)) == 0) {
        strcpy(corpo, url + strlen(prefixo1));
        return corpo;
    }
    else if (strncmp(url, prefixo2, strlen(prefixo2)) == 0) {
        strcpy(corpo, url + strlen(prefixo2));
        return corpo;
    }
    else {
        strcpy(corpo, "");
        return corpo;
    }
}
int main() {
    char url[200];

    printf("Digite a URL: ");
    scanf("%199s", url);

    char *resultado = pegarURL(url);

    if (strlen(resultado) > 0)
        printf("Corpo da URL: %s\n", resultado);
    else
        printf("URL invalida (nao comeca com http:// ou https://)\n");

    return 0;
}



