#include <stdio.h>
#include <math.h>
#include <string.h>
#define N 10

void imprimir_iteracao(int k, double vec[N], double max_diff)
{
    printf("%-5d |", k);
    for (int i = 0; i < N; i++)
    {
        if (N <= 10)
        {
            printf(" %-15.8f |", vec[i]);
        }
        else
        {
            printf(" %-15.4e |", vec[i]);
        }
    }
    if (k == 0)
    {
        printf(" %-15s\n", "---");
    }
    else
    {
        printf(" %-15.8e\n", max_diff);
    }
}

int main()
{
    // Matriz A (de Hilbert) e vetor b
    double A[N][N];
    double b[N];

    // Vetores para a iteração
    double x_atual[N];
    double x_anterior[N];

    for (int i = 0; i < N; i++)
    {
        x_atual[i] = 0.0;
    }

    printf("--- Gerando Matriz de Hilbert Hn e vetor bn para n = %d ---\n", N);
    for (int i = 0; i < N; i++)
    {
        double soma_linha = 0.0;
        for (int j = 0; j < N; j++)
        {
            A[i][j] = 1.0 / (i + j + 1.0);
            soma_linha += A[i][j];
        }
        b[i] = soma_linha;
    }

    // parâmetros
    int k = 0;
    int max_iteracoes = 100;
    double epsilon = 1e-5;
    double max_diff = 0.0;

    printf("--- Tentando resolver Hn*x = bn com o Metodo de Jacobi ---\n");
    printf("Chute inicial: x(0) = [0, 0, ..., 0]\n");
    printf("Tolerancia (epsilon): %e\n\n", epsilon);

    printf("%-5s |", "k");
    for (int i = 0; i < N; i++)
    {
        printf(" %-15s |", "xi");
    }
    printf(" %-15s\n", "max|x(k)-x(k-1)|");
    printf("----------------------------------------------------------------------------------------------------------------------------------------\n");

    imprimir_iteracao(k, x_atual, max_diff);

    for (k = 1; k <= max_iteracoes; k++)
    {
        memcpy(x_anterior, x_atual, N * sizeof(double));

        for (int i = 0; i < N; i++)
        {
            double soma = 0.0;
            for (int j = 0; j < N; j++)
            {
                if (i != j)
                {
                    soma += A[i][j] * x_anterior[j];
                }
            }
            x_atual[i] = (b[i] - soma) / A[i][i];
        }

        max_diff = 0.0;
        for (int i = 0; i < N; i++)
        {
            double diff = fabs(x_atual[i] - x_anterior[i]);
            if (diff > max_diff)
            {
                max_diff = diff;
            }
        }

        imprimir_iteracao(k, x_atual, max_diff);

        if (max_diff < epsilon)
        {
            printf("----------------------------------------------------------------------------------------------------------------------------------------\n");
            printf("\nCONVERGENCIA ATINGIDA em %d iteracoes!\n", k);
            break;
        }
    }

    // Verificação final
    if (k > max_iteracoes)
    {
        printf("\nATENCAO: Numero maximo de %d iteracoes atingido sem convergencia.\n", max_iteracoes);
    }

    printf("\n--- Solucao Final Encontrada pelo Metodo de Jacobi ---\n");
    for (int i = 0; i < N; i++)
    {
        printf("  x%d = %f\n", i + 1, x_atual[i]);
    }

    return 0;
}