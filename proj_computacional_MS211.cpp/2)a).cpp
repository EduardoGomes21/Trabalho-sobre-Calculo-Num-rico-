#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <locale.h>

double f(double x)
{
    return pow(x, 3) - 9 * x + 3;
}

double df(double x)
{
    return 3 * pow(x, 2) - 9;
}

bool criterio1_satisfeito(double x, double epsilon1)
{
    return fabs(f(x)) < epsilon1;
}

bool criterio2_satisfeito(double x, double x_ant, double epsilon2)
{
    return (fabs(x - x_ant) / fabs(x)) < epsilon2;
}

int main()
{
    setlocale(LC_ALL, "portuguese");

    double epsilon1 = 1e-10;
    double epsilon2 = 1e-10;

    double x_atual;
    double x_anterior = 0.5; // chute inicial

    int k = 0;
    int n_max = 100;

    printf("--- Metodo de Newton-Raphson para f(x) = x^3 - 9x + 3 ---\n");
    printf("x0 = %.5f, epsilon1 = %e, epsilon2 = %e\n\n", x_anterior, epsilon1, epsilon2);

    printf("-----------------------------------------------------------------------------\n");
    printf("%-5s | %-20s | %-20s | %-20s\n", "k", "x_k", "f(x_k)", "Erro Relativo");
    printf("-----------------------------------------------------------------------------\n");
    printf("%-5d | %-20.10f | %-20.10f | %-20s\n", k, x_anterior, f(x_anterior), "---");

    for (k = 1; k <= n_max; k++)
    {
        // formula de newton
        x_atual = x_anterior - f(x_anterior) / df(x_anterior);

        // Calcula o erro relativo
        double erro_rel = fabs((x_atual - x_anterior) / x_anterior);

        printf("%-5d | %-20.10f | %-20.10f | %-20.10e\n", k, x_atual, f(x_atual), erro_rel);

        if (criterio1_satisfeito(x_atual, epsilon1) && criterio2_satisfeito(x_atual, x_anterior, epsilon2))
        {
            printf("-----------------------------------------------------------------------------\n");
            printf("\nCONVERGENCIA ATINGIDA!\n\n");
            printf("--- RESULTADO FINAL ---\n");
            printf("Raiz encontrada: x = %.10f\n", x_atual);
            printf("Numero de iteracoes: %d\n", k);

            // critério atendido
            if (criterio1_satisfeito(x_atual, epsilon1))
            {
                printf("Criterio de parada 1 foi satisfeito: |f(x)| = %e < %e\n", fabs(f(x_atual)), epsilon1);
            }
            if (criterio2_satisfeito(x_atual, x_anterior, epsilon2))
            {
                printf("Criterio de parada 2 foi satisfeito: Erro Relativo = %e < %e\n", erro_rel, epsilon2);
            }
            return 0;
        }

        x_anterior = x_atual;
    }
    // limite ieterações
    printf("\nLimite de %d iteracoes atingido sem satisfazer os criterios de parada.\n", n_max);

    return 0;
}