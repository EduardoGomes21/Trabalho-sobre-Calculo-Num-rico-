#include <stdio.h>
#include <math.h>

#define N 4 // define tamanho da matriz

// imprimer matriz de forma legivel
void imprimirMatrizAumentada(double mat[N][N + 1])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N + 1; j++)
        {
            if (j == N)
            {
                printf("| ");
            }
            printf("%9.3f ", mat[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// imprime vetor final
void imprimirVetorSolucao(double vec[N])
{
    for (int i = 0; i < N; i++)
    {
        printf("  x%d = %f\n", i + 1, vec[i]);
    }
}

int main()
{
    // matriz aumentada
    double Ab[N][N + 1] = {{2, 2, 1, 1, 7}, {1, -1, 2, -1, 1}, {3, 2, -3, -2, 4}, {4, 3, 2, 1, 12}};

    double x[N]; // vetor solução

    printf("Matriz Aumentada Original:\n");
    imprimirMatrizAumentada(Ab);

    for (int k = 0; k < N - 1; k++)
    {

        int p = k;

        for (int i = k + 1; i < N; i++)
        {
            if (fabs(Ab[i][k]) > fabs(Ab[p][k]))
            {
                p = i;
            }
        }

        if (p != k)
        {
            for (int j = k; j < N + 1; j++)
            {
                double temp = Ab[k][j];
                Ab[k][j] = Ab[p][j];
                Ab[p][j] = temp;
            }
        }

        // Zera os elementos abaixo do pivô na coluna k
        for (int i = k + 1; i < N; i++)
        {
            double fator = Ab[i][k] / Ab[k][k];
            for (int j = k; j < N + 1; j++)
            {
                Ab[i][j] = Ab[i][j] - fator * Ab[k][j];
            }
        }
    }

    printf("Matriz Aumentada Apos a Triangularizacao:\n");
    imprimirMatrizAumentada(Ab);

    x[N - 1] = Ab[N - 1][N] / Ab[N - 1][N - 1];

    for (int i = N - 2; i >= 0; i--)
    {
        double soma = 0;
        for (int j = i + 1; j < N; j++)
        {
            soma += Ab[i][j] * x[j];
        }
        x[i] = (Ab[i][N] - soma) / Ab[i][i];
    }

    printf("--- Solucao do Sistema Linear ---\n");
    imprimirVetorSolucao(x);

    return 0;
}