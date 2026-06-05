#include <stdio.h>
#include <math.h>

double f(double x)
{
    return pow(x, 3) - 9 * x + 3;
}

int main()
{
    double a = 0.0; // inicio intervalo
    double b = 1.0; // fim intervalo
    double m;       // ponto médio

    double tolerancia = 5e-15;

    int k = 0; // iterações
    int max_iteracoes = 100;

    printf("Intervalo inicial: [%.2f, %.2f], Tolerancia = %e\n\n", a, b, tolerancia);

    // verificação valor intermediário
    if (f(a) * f(b) >= 0)
    {
        printf("Condicao f(a) * f(b) < 0 nao satisfeita. O intervalo inicial e invalido.\n");
        return 1;
    }

    printf("------------------------------------------------------------------------------------------\n");
    printf("%-5s | %-15s | %-15s | %-15s | %-15s | %-15s\n", "k", "a", "b", "m = (a+b)/2", "f(m)", "Erro (b-a)");
    printf("------------------------------------------------------------------------------------------\n");

    for (k = 1; k <= max_iteracoes; k++)
    {
        m = (a + b) / 2.0;
        double fm = f(m);
        double erro_intervalo = b - a;

        printf("%-5d | %-15.15f | %-15.15f | %-15.15f | %-15.15f | %-15.15e\n", k, a, b, m, fm, erro_intervalo);

        if (erro_intervalo < tolerancia && fabs(fm) < 1e-12)
        {
            printf("------------------------------------------------------------------------------------------\n");
            printf("\nCONVERGENCIA ATINGIDA!\n");
            printf("Criterio de parada satisfeito: (b-a) < %e\n", tolerancia);
            break;
        }

        // construção novo intervalo
        if (f(a) * fm < 0)
        {
            b = m;
        }
        else
        {
            a = m;
        }
    }

    if (k > max_iteracoes)
    {
        printf("\nATENCAO: Numero maximo de iteracoes atingido sem convergencia.\n");
    }
    else
    {
        printf("\n--- RESULTADO FINAL ---\n");
        printf("Raiz aproximada: x = %.8f\n", m);
        printf("Numero de iteracoes: %d\n", k);
    }

    return 0;
}