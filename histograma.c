
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define QTD 10000
#define CLASSES 20
#define MAX_BARRA 60

// Ponteiro para função que recebe void e retorna int
typedef int (*Gerador)(void);

// Protótipos
int *alocarMemoria(int *p, int tamanho);
void preencherVetor(int *p, int tamanho, Gerador fg);
void preencherVetorOriginal(int *p, int tamanho, Gerador fg);
void exibirVetor(const int *p, int tamanho);

int randn(void);
int soma12(void);

int getMaiorValor(const int *p, int tamanho);
int getMenorValor(const int *p, int tamanho);

void histograma(const int *p, int tamanho, int classes);


// FUNÇÃO PRINCIPAL
int main(int argc, char **argv) {

    if (argc != 2) {
        printf("Uso: %s <opcao>\n", argv[0]);
        printf("1 - rand uniforme\n");
        printf("2 - soma12\n");
        printf("3 - randn original\n");
        printf("4 - randn corrigida\n");
        return 1;
    }

    int op = atoi(argv[1]);

    if (op < 1 || op > 4) {
        printf("Opcao invalida!\n");
        return 1;
    }

    srand(time(NULL));

    int *vetor = alocarMemoria(NULL, QTD);

    Gerador geradores[] = {
        rand,
        soma12,
        randn,
        randn
    };

    if (op == 3) {
        // Simula o preenchimento original da aula
        preencherVetorOriginal(vetor, QTD, geradores[op - 1]);
    }
    else {
        // Preenchimento corrigido
        preencherVetor(vetor, QTD, geradores[op - 1]);
    }

    printf("\nQuantidade de valores: %d\n", QTD);

    if (op == 1)
        printf("Teste: rand uniforme\n");

    else if (op == 2)
        printf("Teste: soma12\n");

    else if (op == 3)
        printf("Teste: randn original\n");

    else
        printf("Teste: randn corrigida\n");

    histograma(vetor, QTD, CLASSES);

    free(vetor);

    return 0;
}


// ALOCACAO DINAMICA
int *alocarMemoria(int *p, int tamanho) {

    int *pr = realloc(p, tamanho * sizeof(int));

    if (pr == NULL) {
        printf("Erro de alocacao!\n");
        exit(1);
    }

    return pr;
}


// PREENCHIMENTO CORRIGIDO
void preencherVetor(int *p, int tamanho, Gerador fg) {

    for (int k = 0; k < tamanho; k++) {
        *(p + k) = fg();
    }
}


// PREENCHIMENTO ORIGINAL DA AULA
void preencherVetorOriginal(int *p, int tamanho, Gerador fg) {

    for (int k = 0; k < tamanho; k++) {
        *(p + k) = fg() % 10;
    }
}


// GERADOR DE DISTRIBUICAO NORMAL
int randn(void) {

    static int tem_reserva = 0;
    static double reserva;

    double z;

    if (tem_reserva) {
        tem_reserva = 0;
        z = reserva;
    }
    else {

        double u1, u2, r, ang;

        do {
            u1 = rand() / (RAND_MAX + 1.0);
        } while (u1 <= 0.0);

        u2 = rand() / (RAND_MAX + 1.0);

        r = sqrt(-2.0 * log(u1));

        ang = 2.0 * 3.14159265358979323846 * u2;

        z = r * cos(ang);

        reserva = r * sin(ang);

        tem_reserva = 1;
    }

    double v = RAND_MAX / 2.0 + z * (RAND_MAX / 6.0);

    if (v < 0)
        v = 0;

    if (v > RAND_MAX)
        v = RAND_MAX;

    return (int)v;
}


// GERADOR SOMA12
int soma12(void) {

    double s = 0.0;

    for (int k = 0; k < 12; k++) {
        s += rand() / (RAND_MAX + 1.0);
    }

    return (int)(s / 12.0 * RAND_MAX);
}


// MAIOR VALOR
int getMaiorValor(const int *p, int tamanho) {

    int maior = *p;

    for (int k = 1; k < tamanho; k++) {

        if (*(p + k) > maior) {
            maior = *(p + k);
        }
    }

    return maior;
}


// MENOR VALOR
int getMenorValor(const int *p, int tamanho) {

    int menor = *p;

    for (int k = 1; k < tamanho; k++) {

        if (*(p + k) < menor) {
            menor = *(p + k);
        }
    }

    return menor;
}


// HISTOGRAMA
void histograma(const int *p, int tamanho, int classes) {

    int maior = getMaiorValor(p, tamanho);
    int menor = getMenorValor(p, tamanho);

    int *frequencias = calloc(classes, sizeof(int));

    if (frequencias == NULL) {
        printf("Erro de alocacao!\n");
        exit(1);
    }

    // Descobre a classe de cada valor
    long double amplitude = (long double)maior - menor + 1.0L;

    for (int k = 0; k < tamanho; k++) {

        int classe = (int)(
            ((long double)*(p + k) - menor)
            / amplitude * classes
        );

        if (classe >= classes)
            classe = classes - 1;

        frequencias[classe]++;
    }

    // Descobre a maior frequencia
    int maiorFreq = getMaiorValor(frequencias, classes);

    printf("\nHISTOGRAMA\n\n");

    // Desenha as barras
    for (int k = 0; k < classes; k++) {

        int barras = (int)(
            (double)frequencias[k] / maiorFreq * MAX_BARRA
        );

        long double inicio =
            menor + amplitude * k / classes;

        long double fim =
            menor + amplitude * (k + 1) / classes;

        printf("[%10.0Lf, %10.0Lf) | ",
               inicio, fim);

        for (int j = 0; j < barras; j++) {
            printf("*");
        }

        printf(" (%d)\n", frequencias[k]);
    }

    free(frequencias);
}
