#include <stdio.h>
#include <math.h>
#include <stdbool.h>

// A função f(x) = x^3 - 9x + 3
double f(double x)
{
    return pow(x, 3) - 9 * x + 3;
}

int main()
{
    // --- Parâmetros Iniciais ---
    double x_k_menos_1 = 0.0; // chute inicial x0
    double x_k = 1.0;         // chute inicial x1
    double x_k_mais_1 = 0.0;  // x calculado pelo metodo

    double epsilon1 = 5e-10; // erros
    double epsilon2 = 5e-10;

    int k = 1; // Contador
    int max_iteracoes = 100;

    printf("--- Iniciando Metodo da Secante ---\n");
    printf("x0 = %.5f, x1 = %.5f, epsilon1 = %e, epsilon2 = %e\n\n", x_k_menos_1, x_k, epsilon1, epsilon2);

    printf("----------------------------------------------------------------------\n");
    printf("%-5s | %-20s | %-20s | %-20s\n", "k", "x_k", "f(x_k)", "Erro Relativo");
    printf("----------------------------------------------------------------------\n");
    // Imprime os pontos iniciais
    printf("%-5d | %-20.10f | %-20.10f | %-20s\n", 0, x_k_menos_1, f(x_k_menos_1), "---");
    printf("%-5d | %-20.10f | %-20.10f | %-20.10e\n", 1, x_k, f(x_k), fabs((x_k - x_k_menos_1) / x_k));

    for (k = 2; k <= max_iteracoes; k++)
    {
        double fx_k = f(x_k);
        double fx_k_menos_1 = f(x_k_menos_1);

        // Verificação de segurança para evitar divisão por zero (pontos com mesma imagem)
        if (fabs(fx_k - fx_k_menos_1) < 1e-12)
        {
            printf("\nAVISO: Denominador proximo de zero (f(xk) ~ f(xk-1))! O metodo pode falhar.\n");
            break;
        }

        // formula do metodo
        x_k_mais_1 = x_k - fx_k * (x_k - x_k_menos_1) / (fx_k - fx_k_menos_1);

        // Evita divisão por zero para o erro
        double erro_relativo = (fabs(x_k_mais_1) < 1e-12) ? 1.0 : fabs((x_k_mais_1 - x_k) / x_k_mais_1);

        printf("%-5d | %-20.15f | %-20.15f | %-20.15e\n", k, x_k_mais_1, f(x_k_mais_1), erro_relativo);

        bool criterio1_ok = fabs(f(x_k_mais_1)) < epsilon1;
        bool criterio2_ok = erro_relativo < epsilon2;

        if (criterio1_ok && criterio2_ok)
        {
            printf("----------------------------------------------------------------------\n");
            printf("\nCONVERGENCIA ATINGIDA!\n");
            printf("Ambos os criterios foram satisfeitos.\n\n");
            printf("--- RESULTADO FINAL ---\n");
            printf("Raiz encontrada: x = %.10f\n", x_k_mais_1);
            printf("Numero de iteracoes: %d\n", k);

            // Encerra o programa após encontrar a raiz
            return 0;
        }

        // Atualiza os pontos para a próxima iteração
        x_k_menos_1 = x_k;
        x_k = x_k_mais_1;
    }

    // Mensagem caso o loop termine sem convergir
    if (k > max_iteracoes)
    {
        printf("\nATENCAO: Numero maximo de %d iteracoes atingido sem convergencia.\n", max_iteracoes);
    }

    return 0;
}