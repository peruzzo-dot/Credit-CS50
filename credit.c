#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // 1. Solicita o número ao usuário
    long numero = get_long("Número: ");

    // 2. Variáveis para o cálculo e identificação
    long n = numero;
    int soma_produtos = 0;
    int soma_restantes = 0;
    int contador_digitos = 0;
    int primeiro_digito = 0;
    int dois_primeiros = 0;

    // 3. Algoritmo de Luhn e contagem de dígitos
    while (n > 0)
    {
        int ultimo_digito = n % 10;
        contador_digitos++;

        if (contador_digitos % 2 == 0)
        {
            int produto = ultimo_digito * 2;
            soma_produtos += (produto % 10) + (produto / 10);
        }
        else
        {
            soma_restantes += ultimo_digito;
        }

        // Guarda os dígitos iniciais
        if (n >= 10 && n <= 99)
        {
            dois_primeiros = n;
        }
        if (n >= 1 && n <= 9)
        {
            primeiro_digito = n;
        }

        n = n / 10;
    }

    // 4. Verificação final
    int total = soma_produtos + soma_restantes;

    if (total % 10 == 0)
    {
        // AMEX: 15 dígitos, começa com 34 ou 37
        if (contador_digitos == 15 && (dois_primeiros == 34 || dois_primeiros == 37))
        {
            printf("AMEX\n");
        }
        // MASTERCARD: 16 dígitos, começa com 51-55
        else if (contador_digitos == 16 && (dois_primeiros >= 51 && dois_primeiros <= 55))
        {
            printf("MASTERCARD\n");
        }
        // VISA: 13 ou 16 dígitos, começa com 4
        else if ((contador_digitos == 13 || contador_digitos == 16) && primeiro_digito == 4)
        {
            printf("VISA\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
    {
        printf("INVALID\n");
    }

    return 0;
}
