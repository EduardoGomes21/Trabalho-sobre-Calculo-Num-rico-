#include <stdio.h>
#include <math.h>

double f1(double x1, double x2)
{
    return 4 * x1 - pow(x1, 3) + x2;
}

double f2(double x1, double x2)
{
    return -pow(x1, 2) / 9.0 + (4 * x2 - pow(x2, 2)) / 4.0 + 1.0;
}

int main()
{
    double x[2] = {2.0, 1.0}; // Chute inicial
    double delta_x[2];        // Vetor de correção
    double F[2];              // Vetor de funções
    double J[2][2];           // Matriz Jacobiana

    double epsilon = 1e-25;
    int k = 0;
    int max_iteracoes = 50;
    int convergiu = 0; // indica que convergiu

    printf("--- Metodo de Newton para Sistemas Nao Lineares ---\n");
    printf("Chute inicial: x0 = [%.1f, %.1f]\n", x[0], x[1]);
    printf("Tolerancia (epsilon): %e\n\n", epsilon);

    printf("%-5s | %-15s | %-15s | %-15s | %-15s\n", "k", "x1", "x2", "||F(x)||", "||delta_x||");
    printf("----------------------------------------------------------------------------------\n");

    printf("%-5d | %-15.8f | %-15.8f | %-15s | %-15s\n", k, x[0], x[1], "---", "---");

    for (k = 1; k <= max_iteracoes; k++)
    {
        // calcula o vetor F e a matriz jacobiana
        F[0] = f1(x[0], x[1]);
        F[1] = f2(x[0], x[1]);

        J[0][0] = 4.0 - 3.0 * pow(x[0], 2);
        J[0][1] = 1.0;
        J[1][0] = -2.0 * x[0] / 9.0;
        J[1][1] = 1.0 - x[1] / 2.0;

        // calcula a norma de F
        double norm_F = fmax(fabs(F[0]), fabs(F[1]));

        // resolve o sistema linear J * delta_x = -F
        double det_J = J[0][0] * J[1][1] - J[0][1] * J[1][0];

        if (fabs(det_J) < 1e-12)
        {
            printf("ERRO: Matriz Jacobiana singular. O metodo falhou.\n");
            break;
        }

        delta_x[0] = ((-F[0] * J[1][1]) - (J[0][1] * -F[1])) / det_J;
        delta_x[1] = ((J[0][0] * -F[1]) - (-F[0] * J[1][0])) / det_J;

        // calcula a norma de delta_x
        double norm_delta_x = fmax(fabs(delta_x[0]), fabs(delta_x[1]));

        // atualiza a solução
        x[0] += delta_x[0];
        x[1] += delta_x[1];

        printf("%-5d | %-15.15f | %-15.15f | %-15.15e | %-15.15e\n", k, x[0], x[1], norm_F, norm_delta_x);

        // verifica criterio parada
        if (norm_F < epsilon || norm_delta_x < epsilon)
        {
            convergiu = 1;
            break;
        }
    }

    printf("----------------------------------------------------------------------------------\n");
    if (convergiu)
    {
        printf("\nCONVERGENCIA ATINGIDA em %d iteracoes.\n", k);
    }
    else
    {
        printf("\nATENCAO: Numero maximo de %d iteracoes atingido sem convergencia.\n", max_iteracoes);
    }

    printf("\n--- Solucao Final Encontrada ---\n");
    printf("  x1 = %.8f\n", x[0]);
    printf("  x2 = %.8f\n", x[1]);

    return 0;
}