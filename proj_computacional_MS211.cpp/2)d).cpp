#include <stdio.h>
#include <math.h>

double f(double x)
{
    return 1000.0 * (x - 2.0);
}

double g(double x)
{
    return 0.9 * x + 0.2;
}

int main()
{
    double x_atual = 3.0; // Chute inicial
    double x_anterior;

    double epsilon2 = 1e-4;

    int k = 0;
    int max_iteracoes = 100;

    printf("--- Simulação do Caso 2: Função Íngreme ---\n");
    printf("f(x) = 1000*(x-2)\n");
    printf("Objetivo: Parar SOMENTE quando o Erro Relativo < %e\n\n", epsilon2);

    printf("--------------------------------------------------------------------------\n");
    printf("%-5s | %-20s | %-20s | %-20s\n", "k", "x_k", "f(x_k)", "Erro Relativo");
    printf("--------------------------------------------------------------------------\n");
    printf("%-5d | %-20.10f | %-20.10f | %-20s\n", k, x_atual, f(x_atual), "---");

    for (k = 1; k <= max_iteracoes; k++)
    {
        x_anterior = x_atual;

        x_atual = g(x_anterior);

        double f_atual = f(x_atual);
        double erro_rel_atual = fabs((x_atual - x_anterior) / x_atual);

        printf("%-5d | %-20.10f | %-20.10f | %-20.10e\n", k, x_atual, f_atual, erro_rel_atual);

        if (erro_rel_atual < epsilon2)
        {
            printf("--------------------------------------------------------------------------\n");
            printf("\nPARADA PREMATURA DETECTADA!\n");
            printf("O algoritmo parou na iteracao %d porque o criterio do passo foi satisfeito.\n\n", k);
            printf("--- ESTADO FINAL ---\n");
            printf("Erro Relativo = %.10e (que e < %.1e)\n", erro_rel_atual, epsilon2);
            printf("NO ENTANTO, o valor da funcao e f(x) = %.4f, que ainda esta muito longe de zero!\n", f_atual);

            return 0;
        }
    }

    printf("\nLimite de %d iteracoes atingido.\n", max_iteracoes);

    return 0;
}