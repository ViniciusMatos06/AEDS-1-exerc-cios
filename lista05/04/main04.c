#include <stdio.h>
#include <string.h>   // Para a função strlen
#include <stdbool.h>  // Para usar 'bool' (opcional, mas boa prática)
#include <locale.h>   // Opcional, para acentos



#define MAX_TAMANHO 16

//para verificar se um caractere é uma letra ou número
bool eh_valido(char c) {

    if (c >= 'a' && c <= 'z') {
        return true;
    }
    if (c >= 'A' && c <= 'Z') {
        return true;
    }
    if (c >= '0' && c <= '9') {
        return true;
    }
    if (c == '_') {
        return true;
    }

    return false;
}

//  para verificar se o caractere é apenas uma letra (para o primeiro caractere)
bool eh_letra(char c) {
    if (c >= 'a' && c <= 'z') {
        return true;
    }
    if (c >= 'A' && c <= 'Z') {
        return true;
    }

    return false;
}


int validar_usuario(const char *usuario) {
    int tamanho = strlen(usuario);

    //1. Critério: Ter entre 5 e 15 caracteres.
    if (tamanho < 5 || tamanho > 15) {
        return 0;
    }

    //3. Critério: Deve obrigatoriamente começar com uma letra.
    if (!eh_letra(usuario[0])) {
        return 0;
    }

    for (int i = 0; i < tamanho; i++) {
        char c = usuario[i];


        if (!eh_valido(c)) {
            return 0;
        }
    }

    return 1;
}

int main() {
    setlocale(LC_ALL, "Portuguese");

    char nome_usuario[MAX_TAMANHO];
    int resultado_validacao;

    printf("Digite o nome de usuário (máx. %d caracteres): ", MAX_TAMANHO - 1);
    scanf("%15s", nome_usuario);

    resultado_validacao = validar_usuario(nome_usuario);

    printf("\nNome de Usuário digitado: %s\n", nome_usuario);
    printf("Resultado da validação: %d\n", resultado_validacao);

    if (resultado_validacao == 1) {
        printf("Status: Nome de usuário VÁLIDO!\n");
    } else {
        printf("Status: Nome de usuário INVÁLIDO.\n");
    }

    return 0;
}
