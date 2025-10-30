#include <stdio.h>

#define TAM 8

void mostrarTabuleiro(int tab[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            printf("%d ", tab[i][j]);
        }
        printf("\n");
    }
}

void limparTabuleiro(int tab[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            tab[i][j] = 0;
        }
    }
}

void torre(int x, int y) {
    int tab[TAM][TAM];
    limparTabuleiro(tab);
    tab[x][y] = 1;

    for (int i = 0; i < TAM; i++) tab[i][y] = 1;
    for (int j = 0; j < TAM; j++) tab[x][j] = 1;

    printf("\nMovimentos possíveis da Torre na posição (%d,%d):\n", x, y);
    mostrarTabuleiro(tab);
}

void bispo(int x, int y) {
    int tab[TAM][TAM];
    limparTabuleiro(tab);
    tab[x][y] = 1;

    int i = x, j = y;
    while (++i < TAM && ++j < TAM) tab[i][j] = 1;
    i = x; j = y;
    while (--i >= 0 && --j >= 0) tab[i][j] = 1;
    i = x; j = y;
    while (++i < TAM && --j >= 0) tab[i][j] = 1;
    i = x; j = y;
    while (--i >= 0 && ++j < TAM) tab[i][j] = 1;

    printf("\nMovimentos possíveis do Bispo na posição (%d,%d):\n", x, y);
    mostrarTabuleiro(tab);
}

void rainha(int x, int y) {
    int tab[TAM][TAM];
    limparTabuleiro(tab);
    tab[x][y] = 1;

    for (int i = 0; i < TAM; i++) tab[i][y] = 1;
    for (int j = 0; j < TAM; j++) tab[x][j] = 1;

    int i = x, j = y;
    do { i++; j++; if (i < TAM && j < TAM) tab[i][j] = 1; } while (i < TAM && j < TAM);
    i = x; j = y;
    do { i--; j--; if (i >= 0 && j >= 0) tab[i][j] = 1; } while (i >= 0 && j >= 0);
    i = x; j = y;
    do { i++; j--; if (i < TAM && j >= 0) tab[i][j] = 1; } while (i < TAM && j >= 0);
    i = x; j = y;
    do { i--; j++; if (i >= 0 && j < TAM) tab[i][j] = 1; } while (i >= 0 && j < TAM);

    printf("\nMovimentos possíveis da Rainha na posição (%d,%d):\n", x, y);
    mostrarTabuleiro(tab);
}

void cavalo(int x, int y) {
    int tab[TAM][TAM];
    limparTabuleiro(tab);
    tab[x][y] = 1;

    int movimentos[8][2] = {
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
        {1, -2}, {1, 2}, {2, -1}, {2, 1}
    };

    for (int i = 0; i < 8; i++) {
        int nx = x + movimentos[i][0];
        int ny = y + movimentos[i][1];
        if (nx >= 0 && nx < TAM && ny >= 0 && ny < TAM)
            tab[nx][ny] = 1;
    }

    printf("\nMovimentos possíveis do Cavalo na posição (%d,%d):\n", x, y);
    mostrarTabuleiro(tab);
}

void movimentoRainhaRecursivo(int x, int y, int tab[TAM][TAM]) {
    if (x < 0 || y < 0 || x >= TAM || y >= TAM) return;
    if (tab[x][y] == 1) return;

    tab[x][y] = 1;

    movimentoRainhaRecursivo(x + 1, y, tab);
    movimentoRainhaRecursivo(x - 1, y, tab);
    movimentoRainhaRecursivo(x, y + 1, tab);
    movimentoRainhaRecursivo(x, y - 1, tab);
    movimentoRainhaRecursivo(x + 1, y + 1, tab);
    movimentoRainhaRecursivo(x - 1, y - 1, tab);
    movimentoRainhaRecursivo(x + 1, y - 1, tab);
    movimentoRainhaRecursivo(x - 1, y + 1, tab);
}

void rainhaRecursiva(int x, int y) {
    int tab[TAM][TAM];
    limparTabuleiro(tab);
    movimentoRainhaRecursivo(x, y, tab);
    printf("\nMovimentos possíveis da Rainha (recursiva) na posição (%d,%d):\n", x, y);
    mostrarTabuleiro(tab);
}

int main() {
    int peca, x, y;

    printf("===== SIMULADOR DE MOVIMENTOS DE XADREZ =====\n");
    printf("Escolha a peça que deseja simular:\n");
    printf("1 - Torre\n");
    printf("2 - Bispo\n");
    printf("3 - Rainha\n");
    printf("4 - Cavalo\n");
    printf("5 - Rainha (recursiva)\n");
    printf("Opção: ");
    scanf("%d", &peca);

    printf("Informe a posição da peça (linha e coluna entre 0 e 7): ");
    scanf("%d %d", &x, &y);

    switch (peca) {
        case 1: torre(x, y); break;
        case 2: bispo(x, y); break;
        case 3: rainha(x, y); break;
        case 4: cavalo(x, y); break;
        case 5: rainhaRecursiva(x, y); break;
        default: printf("Opção inválida!\n");
    }

    return 0;
}
