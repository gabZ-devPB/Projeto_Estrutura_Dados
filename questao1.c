
#include <stdio.h>

int linhas, colunas, tamanho;


void dimensionaMatriz(int linha, int coluna) {
    linhas = linha;
    colunas = coluna;
    tamanho = linhas * colunas;
}

void adicionaElemento(int vetor[], int valor, int linha, int coluna){
    vetor[(linha-1) * colunas + (coluna - 1)] = valor;
}

int buscaElemento(int vetor[], int linha, int coluna){
    return vetor[(linha-1) * colunas + (coluna - 1)];
}

void zeraMatriz(int vetor[]) {
    int i, j;
    for (i = 1; i <= linhas; i++){
        for(j = 1; j <= colunas; j++){
            adicionaElemento(vetor, 0, i, j);
        }
    }
}

void imprimeMatriz(int vetor[]) {
    int i, j;
    for (i = 1; i <= linhas; i++) {
        for (j = 1; j <= colunas; j++) {
            printf("%d ", buscaElemento(vetor, i, j));
        }
        printf("\n");
    }
}

void cidades_isoladas(int mat[]) {
    int i, j;
    int encontrou = 0;
    for (i = 1; i <= linhas; i++) {
        int isolada = 1;
        for (j = 1; j <= colunas; j++) {
            if (i != j) {
                if (buscaElemento(mat, i, j) == 1 || buscaElemento(mat, j, i) == 1) {
                    isolada = 0;
                }
            }
        }
        if (isolada) {
            printf("%d ", i-1);
            encontrou = 1;
        }
    }
    if (!encontrou)
        printf("(nenhuma)");
    printf("\n\n");
}

void sem_saida_com_entrada(int mat[]) {
    int i, j;
    int encontrou = 0;
    for (i = 1; i <= linhas; i++) {
        int temEntrada = 0, temSaida = 0;
        for (j = 1; j <= colunas; j++) {
            if (i != j) {
                if (buscaElemento(mat, j, i) == 1)
                    temEntrada = 1;

                if (buscaElemento(mat, i, j) == 1)
                    temSaida = 1;
            }
        }
        if (temEntrada && !temSaida) {
            printf("%d ", i-1);
            encontrou = 1;
        }
    }
    if (!encontrou)
        printf("(nenhuma)");
    printf("\n\n");
}

void saida_sem_entrada(int mat[]) {
    int i, j;
    int encontrou = 0;
    for (i = 1; i <= linhas; i++) {
        int temEntrada = 0, temSaida = 0;

        for (j = 1; j <= colunas; j++) {
            if (i != j) {
                if (buscaElemento(mat, j, i) == 1)
                    temEntrada = 1;

                if (buscaElemento(mat, i, j) == 1)
                    temSaida = 1;
            }
        }
        if (!temEntrada && temSaida) {
            printf("%d ", i-1);
            encontrou = 1;
        }
    }
    if (!encontrou)
        printf("(nenhuma)");
    printf("\n\n");
}

void cidade_mais_entradas(int mat[]) {
    int i, j;
    int max = -1, cidade = -1;
    for (j = 1; j <= colunas; j++) {
        int cont = 0;
        for (i = 1; i <= linhas; i++) {
            if (i != j && buscaElemento(mat, i, j) == 1)
                cont++;
        }
        if (cont > max) {
            max = cont;
            cidade = j;
        }
    }
    printf("%d\n\n", cidade-1);
}

void cidades_para_k(int mat[], int k) {
    int i;
    int encontrou = 0;
    for (i = 1; i <= linhas; i++) {
        if (i != (k+1) && buscaElemento(mat, i, k+1) == 1) {
            printf("%d ", i-1);
            encontrou = 1;
        }
    }
    if (!encontrou)
        printf("(nenhuma)");
    printf("\n\n");
}

int verificar_roteiro(int mat[], int roteiro[], int m) {
    int i;

    for (i = 0; i < m-1; i++) {
        if (buscaElemento(mat, roteiro[i]+1, roteiro[i+1]+1) == 0)
            return 0;
    }

    return 1;
}

int main() {
    dimensionaMatriz(4,4);
    
    int mat[tamanho];
    
    zeraMatriz(mat);
    adicionaElemento(mat,1,1,1);
    adicionaElemento(mat,1,1,2);
    adicionaElemento(mat,1,1,3);
    adicionaElemento(mat,1,2,2);
    adicionaElemento(mat,1,2,3);
    adicionaElemento(mat,1,3,1);
    adicionaElemento(mat,1,3,3);
    adicionaElemento(mat,1,3,4);
    adicionaElemento(mat,1,4,3);
    adicionaElemento(mat,1,4,4);

    printf("------------ MATRIZ ------------\n");
    imprimeMatriz(mat);
    
	printf("----------- QUESTOES -----------\n");
    printf("I. Cidades isoladas:\n");
    cidades_isoladas(mat);

    printf("II. Sem saida com entrada:\n");
    sem_saida_com_entrada(mat);

    printf("III. Saida sem entrada:\n");
    saida_sem_entrada(mat);

    printf("IV. Cidade com mais entradas:\n");
    cidade_mais_entradas(mat);

    int k = 2;
    printf("V. Cidades que chegam em %d:\n", k);
    cidades_para_k(mat, k);

    int roteiro[] = {2,3,2,1,0};
    int m = 5;

    printf("VI. Roteiro:\n");
    if (verificar_roteiro(mat, roteiro, m))
        printf("Valido\n");
    else
        printf("Invalido\n");

    return 0;
}
