#include <stdio.h>
#include <math.h>

#define N 20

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
            printf("%.5f ", mat[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// vetor solução
void imprimirVetorSolucao(double vec[N])
{
    for (int i = 0; i < N; i++)
    {
        printf("  x%-2d = %.20f\n", i + 1, vec[i]);
    }
}

int main()
{
    double Ab[N][N + 1]; // matriz aumentada
    double x[N];         // solução

    // geração da matriz
    for (int i = 0; i < N; i++)
    {
        double soma_linha = 0.0;
        for (int j = 0; j < N; j++)
        {
            Ab[i][j] = 1.0 / (i + j + 1.0);
            soma_linha += Ab[i][j];
        }
        Ab[i][N] = soma_linha;
    }

    printf("--- Resolvendo Hn*x = bn para n = %d ---\n\n", N);

    printf("Matriz Aumentada de Hilbert Gerada:\n");
    imprimirMatrizAumentada(Ab);

    // triangularização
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

        for (int i = k + 1; i < N; i++)
        {
            double fator = Ab[i][k] / Ab[k][k];
            for (int j = k; j < N + 1; j++)
            {
                Ab[i][j] = Ab[i][j] - fator * Ab[k][j];
            }
        }
    }

    // resolução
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

    // calculo do erro
    printf("--- Solucao Calculada ---\n");
    imprimirVetorSolucao(x);

    double erro_max = 0.0;
    for (int i = 0; i < N; i++)
    {
        double erro_atual = fabs(1.0 - x[i]);
        if (erro_atual > erro_max)
        {
            erro_max = erro_atual;
        }
    }

    printf("\n--- Analise do Erro ---\n");
    printf("A solucao exata e x = [1, 1, ..., 1].\n");
    printf("O erro maximo encontrado foi: max|1 - xi| = %e\n", erro_max);

    return 0;
}