#include <stdio.h>
#include <math.h>
#include <locale.h>

double soma_exata(int n, double x) // soma exata
{
    return x * n;
}

double somatorio(int n, double x) // soma termo a termo
{
    double soma = 0.0;
    for (int i = 0; i < n; i++)
    {
        soma += x;
    }
    return soma;
}

int main()
{
    setlocale(LC_ALL, "portuguese");

    int n = 30000000;

    double x1 = 0.5, x2 = 0.11;
    double soma_exata_x1, soma_somatorio_x1;
    double soma_exata_x2, soma_somatorio_x2;

    printf("--- Analise para x = %.2f ---\n", x1);
    soma_exata_x1 = soma_exata(n, x1);
    soma_somatorio_x1 = somatorio(n, x1);
    printf("Soma exata: %.15f\n", soma_exata_x1);
    printf("Soma termo a termo: %.15f\n\n", soma_somatorio_x1);

    double erro_absoluto_x1 = fabs(soma_exata_x1 - soma_somatorio_x1);
    double erro_relativo_x1 = fabs(erro_absoluto_x1 / soma_exata_x1);

    printf("Erro absoluto: %.15f\n", erro_absoluto_x1);
    printf("Erro relativo: %.15f\n\n", erro_relativo_x1);

    printf("--- Analise para x = %.2f ---\n", x2);
    soma_exata_x2 = soma_exata(n, x2);
    soma_somatorio_x2 = somatorio(n, x2);
    printf("Soma exata: %.15f\n", soma_exata_x2);
    printf("Soma termo a termo: %.15f\n\n", soma_somatorio_x2);

    double erro_absoluto_x2 = fabs(soma_exata_x2 - soma_somatorio_x2);
    double erro_relativo_x2 = fabs(erro_absoluto_x2 / soma_exata_x2);

    printf("Erro absoluto: %.15f\n", erro_absoluto_x2);
    printf("Erro relativo: %.15f\n\n", erro_relativo_x2);

    return 0;
}