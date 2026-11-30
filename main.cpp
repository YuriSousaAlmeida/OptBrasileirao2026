#include <stdio.h>
#include <stdlib.h>
#include "headerBrasileirao.h"
#include <math.h>
#include <time.h>
#include <string.h>

int main()
{
    srand(time(NULL));

    guardarDistancias("C:\\Users\\Yuri\\Desktop\\pastaGit\\TrabalhoDoBrasileirao\\matDist.csv");

    brasileirao brasileirao2026;
    memset(brasileirao2026.confrontos, 0, sizeof(brasileirao2026.confrontos));

    gerarAleatoria(&brasileirao2026);
    imprimirMatConfrontos(&brasileirao2026);
    printf("");
    printf("");
    imprimirMatJogos(&brasileirao2026);

    for(int i=0; i<NUM_TIMES; i++){
        if(i==0) printf("Times:\n");
        printf("%d\n", brasileirao2026.locAtual[i]);
    }

    for(int i=0; i<NUM_TIMES; i++){
        for(int j=0; j<NUM_TIMES; j++){
            printf("%f  ", matrizDistancia[i][j]);
        } printf("\n");
    }

    calcularFo(&brasileirao2026);
    printf("ANTES:\n");
    printf("FO: %.2f\n", brasileirao2026.fo);
    printf("Violacoes: %d\n", brasileirao2026.violacoes);
    GRASP(&brasileirao2026);
    printf("-----------------------------------------------------------------\n");
    printf("DEPOIS:\n");
    printf("FO : %.2f\n", brasileirao2026.fo);
    printf("Violacoes: %d\n", brasileirao2026.violacoes);

    return 0;
}

void guardarDistancias(char *arq){
    FILE *arquivo = fopen(arq, "r");
    if(arquivo==NULL){
        printf("Arquivo de distancias do csv nao foi encontrado!\n");
        exit(1);
    }

    for(int i=0; i<20; i++){
        for(int j=0; j<20; j++){
            if (fscanf(arquivo, "%f,", &matrizDistancia[i][j]) != 1) {
                break;
            }
        }
    }

    fclose(arquivo);

    /*printf("Matriz do csv em mem�ria\n");
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            printf("%8.2f ", matrizDistancia[i][j]);
        }
        printf("\n");
    }*/
}

void gerarAleatoria(brasileirao *brStruct){
    reinicio:
    int vetBase[NUM_TIMES]={0};
    int vetAuxTimes[NUM_TIMES]={0};
    int vetSolucaoTemp[NUM_TIMES];
    int tentativas=0;
    int contadorGeral=0;
    int num;
    memset(vetSolucaoTemp, -1, sizeof(vetSolucaoTemp));
    memset(brStruct->confrontos, 0, sizeof(brStruct->confrontos));

    for(int i=0; i<NUM_TIMES; i++){
        vetBase[i]=i;
    }

    for(int coluna = 0; coluna < (NUM_RODADAS/2)  ; coluna++) {
        contadorGeral=0;
        inicio:
        memcpy(vetAuxTimes, vetBase, sizeof(vetBase));
        memset(vetSolucaoTemp, -1, sizeof(vetSolucaoTemp));
        tentativas=0;

        for(int linha = 0; linha < NUM_TIMES; linha++) {
            tentativas=0;

            volta:
            num = rand() % NUM_TIMES;
            tentativas++;
            contadorGeral++;
            if(contadorGeral>100000){
                goto reinicio;
            }
            if(tentativas>1000){
                goto inicio;
            }

            if(vetAuxTimes[num] == -1){ // Se ja foi sorteado
                goto volta;
            }

            if(((linha%2)!=0)){ // Linhas impares
            if((brStruct->confrontos[vetSolucaoTemp[linha-1]][num])!=0)goto volta;
            brStruct->locAtual[num]=vetSolucaoTemp[linha-1];
            }else{              // Linhas pares
                brStruct->locAtual[num]=num;
            }

            vetSolucaoTemp[linha]=num;
            vetAuxTimes[num] = -1; // Tira a possibilidade de sortear novamente

        }

        for(int linha = 0; linha < NUM_TIMES; linha++){
            brStruct->matJogos[linha][coluna]=vetSolucaoTemp[linha];     // Set solucao na matriz de jogos
            brStruct->matJogos[linha][coluna+(NUM_RODADAS/2)]=vetSolucaoTemp[linha];  // Espelhamento na matriz de jogos (desordenado)
            if((linha%2)!=0){
                brStruct->confrontos[brStruct->matJogos[linha][coluna]][brStruct->matJogos[linha-1][coluna]]++;
                brStruct->confrontos[brStruct->matJogos[linha-1][coluna]][brStruct->matJogos[linha][coluna]]++;
            }
        }

        //printf("Fim da rodada: %d\n", coluna);
    }

    for(int coluna = NUM_RODADAS/2; coluna < NUM_RODADAS  ; coluna++){  // Espelho do returno
        for(int linha = 0; linha < NUM_TIMES; linha+=2){
            int numAux=brStruct->matJogos[linha+1][coluna];
            brStruct->matJogos[linha+1][coluna]=brStruct->matJogos[linha][coluna];
            brStruct->matJogos[linha][coluna]= numAux;
        }
    }

}

void imprimirMatJogos(brasileirao *brStruct){
    printf("Pos|");
    for(int j = 0; j < NUM_RODADAS; j++) {
        printf(" R%02d", j + 1);
    }
    printf("\n------");
    for (int j = 0; j < NUM_RODADAS; j++) {
        printf("----");
    }
    printf("\n");

    for(int i = 0; i < NUM_TIMES; i++) {
        printf("%2d|", i);
        for(int j = 0; j < NUM_RODADAS; j++) {
            printf(" %3d", brStruct->matJogos[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void imprimirMatConfrontos(brasileirao *brStruct){
    printf("Times |");
    for(int j = 0; j < NUM_TIMES; j++) {
        printf("  %02d", j);
    }
    printf("\n------");
    for (int j = 0; j < NUM_TIMES; j++) {
        printf("----");
    }
    printf("\n");

    for(int i = 0; i < NUM_TIMES; i++) {
        printf(" %2d  |", i);
        for(int j = 0; j < NUM_TIMES; j++) {
            printf(" %3d", brStruct->confrontos[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void calcularFo(brasileirao *brStruct){
    int seqMando[NUM_TIMES]={0};
    brStruct->violacoes=0;
    brStruct->fo=0;

    for(int i=0; i<NUM_TIMES; i++){
        brStruct->locAtual[i]=i;
    }

    for(int i=0; i<NUM_RODADAS; i++){
        for(int j=0; j<NUM_TIMES; j+=2){
            int mandante=brStruct->matJogos[j][i];
            int visitante=brStruct->matJogos[j+1][i];
            brStruct->fo+=matrizDistancia[brStruct->locAtual[mandante]][mandante];
            brStruct->locAtual[mandante]=mandante;

            brStruct->fo+=matrizDistancia[brStruct->locAtual[visitante]][mandante];
            brStruct->locAtual[visitante]=mandante;

            // mandante

            if(seqMando[mandante]>0){
                seqMando[mandante]++;
            }else{
                seqMando[mandante]=1;
            }
            if(seqMando[mandante]>2){
                brStruct->violacoes++;
            }

            // visitante


            if(seqMando[visitante]<0){
                seqMando[visitante]--;
            }else{
                seqMando[visitante]=-1;
            }
            if(seqMando[visitante]<-2){
                brStruct->violacoes++;
            }

        }
    }
    brStruct->fo += brStruct->violacoes*50000.0f;
}

void gerarVizinho(brasileirao *brStruct, int rodada, int linha){
    int timeAux;

    timeAux=brStruct->matJogos[linha][rodada];
    brStruct->matJogos[linha][rodada]=brStruct->matJogos[linha+1][rodada];
    brStruct->matJogos[linha+1][rodada]=timeAux;


    timeAux=brStruct->matJogos[linha][rodada+19];
    brStruct->matJogos[linha][rodada+19]=brStruct->matJogos[linha+1][rodada+19];
    brStruct->matJogos[linha+1][rodada+19]=timeAux;

}

void buscaLocal(brasileirao *brStruct){
    brasileirao brAux;
    memcpy(&brAux, brStruct, sizeof(brasileirao));
    float foAtualDaBusca=brStruct->fo;
    int melhorLinha=-1;
    int melhorRodada=-1;
    do{
        melhorLinha=-1;
        melhorRodada=-1;
        for(int i=0; i<NUM_RODADAS/2; i++){
            for(int j=0; j<NUM_TIMES; j+=2){
                gerarVizinho(&brAux, i, j);
                calcularFo(&brAux);
                if(brAux.fo<foAtualDaBusca){
                    foAtualDaBusca=brAux.fo;
                    melhorRodada=i;
                    melhorLinha=j;
                }

                gerarVizinho(&brAux, i, j);

            }

        }
        if(melhorRodada!=-1){
          gerarVizinho(&brAux, melhorRodada, melhorLinha);
          //printf("Melhor fo atualmente: %f", brAux.fo);
        }
        }while(melhorRodada!=-1);

        memcpy(brStruct, &brAux, sizeof(brasileirao));

        calcularFo(brStruct);
}

void GRASP(brasileirao *brStruct){
    brasileirao solAtual;
    int maxIter = 50;

    solAtual = *brStruct;
    buscaLocal(&solAtual);
    if(solAtual.fo < brStruct->fo) {
        *brStruct = solAtual;
    }

    for(int i = 1; i < maxIter; i++) {
        gerarAleatoria(&solAtual);
        calcularFo(&solAtual);
        buscaLocal(&solAtual);
        if(solAtual.fo < brStruct->fo) {
            *brStruct = solAtual;
        }
    }
}

