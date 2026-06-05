#include <stdio.h>
#include <math.h>
#include <string.h>
#define N 4

void imprimir_iteracao(int k, double vec[N], double max_diff)
{
    printf("%-5d |", k);
    for (int i = 0; i < N; i++)
    {
        printf(" %-15.8f |", vec[i]);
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

    double A[N][N] = {
        {2, 2, 1, 1},
        {1, -1, 2, -1},
        {3, 2, -3, -2},
        {4, 3, 2, 1}};

    double b[N] = {7, 1, 4, 12};

    double x_atual[N] = {0.0, 0.0, 0.0, 0.0};
    double x_anterior[N];

    // Parâmetros do método
    int k = 0;
    int max_iteracoes = 100;
    double epsilon = 1e-5; // Tolerância para o critério de parada
    double max_diff = 0.0; // Armazena a maior diferença

    printf("--- Resolvendo o Sistema da Questao 3a com o Metodo de Jacobi ---\n");
    printf("Chute inicial: x(0) = [0, 0, 0, 0]\n");
    printf("Tolerancia (epsilon): %e\n\n", epsilon);

    // Cabeçalho da tabela de iterações
    printf("%-5s | %-15s | %-15s | %-15s | %-15s | %-15s\n",
           "k", "x1", "x2", "x3", "x4", "max|x(k)-x(k-1)|");
    printf("--------------------------------------------------------------------------------------------------------\n");

    // Imprime o estado inicial (k=0)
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
            printf("--------------------------------------------------------------------------------------------------------\n");
            printf("\nCONVERGENCIA ATINGIDA em %d iteracoes!\n", k);
            printf("A maior mudanca entre a ultima e a penultima iteracao foi de %e, que e menor que epsilon.\n", max_diff);
            break; // Sai do laço
        }
    }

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