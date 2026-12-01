#include <stdio.h>
#include <stdlib.h>
#include "headerBrasileirao.h"
#include <math.h>
#include <time.h>
#include <string.h>

int main()
{
    srand(time(NULL));

    guardarDistancias("C:\\Users\\Yuri\\Desktop\\Metodos\\Projects\\TrabalhoOptBrasileirao\\matDist.csv");

     brasileirao brasileirao2026;
    memset(brasileirao2026.confrontos, 0, sizeof(brasileirao2026.confrontos));

    gerarAleatoriaGulosa(&brasileirao2026);
    imprimirMatConfrontos(&brasileirao2026);
    printf("");
    printf("");
    imprimirMatJogos(&brasileirao2026);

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
}

void gerarAleatoriaGulosa(brasileirao *brStruct){
    reinicio:
    int locAtual[NUM_TIMES];
    int seqMando[NUM_TIMES]={0};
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
        locAtual[i]=i;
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

            if(vetAuxTimes[num] == -1){
                goto volta;
            }

            if(((linha%2)!=0)){
                int timeA = vetSolucaoTemp[linha-1];
                if((brStruct->confrontos[timeA][num])!=0)goto volta;
                float custoA = matrizDistancia[locAtual[timeA]][timeA] + matrizDistancia[locAtual[num]][timeA];
                if(seqMando[timeA]>=2) custoA += 50000.0f;
                if(seqMando[num]<=-2) custoA += 50000.0f;
                float custoNum = matrizDistancia[locAtual[num]][num] + matrizDistancia[locAtual[timeA]][num];
                if(seqMando[num]>=2) custoNum += 50000.0f;
                if(seqMando[timeA]<=-2) custoNum += 50000.0f;
                if(custoA < custoNum || (custoA == custoNum && (rand()%2 == 0))){
                    vetSolucaoTemp[linha-1]=timeA;
                    vetSolucaoTemp[linha]=num;
                }else{
                    vetSolucaoTemp[linha-1]=num;
                    vetSolucaoTemp[linha]=timeA;
                }
            }else{
                vetSolucaoTemp[linha]=num;
            }

            vetAuxTimes[num] = -1;

        }

        for(int linha = 0; linha < NUM_TIMES; linha++){
            brStruct->matJogos[linha][coluna]=vetSolucaoTemp[linha];
            brStruct->matJogos[linha][coluna+(NUM_RODADAS/2)]=vetSolucaoTemp[linha];
            if((linha%2)!=0){
                int mandante = brStruct->matJogos[linha-1][coluna];
                int visitante = brStruct->matJogos[linha][coluna];

                brStruct->confrontos[visitante][mandante]++;
                brStruct->confrontos[mandante][visitante]++;
                locAtual[mandante]=mandante;
                locAtual[visitante]=mandante;
                if(seqMando[mandante]>0){
                    seqMando[mandante]++;
                }else{
                    seqMando[mandante]=1;
                }
                if(seqMando[visitante]<0){
                    seqMando[visitante]--;
                }else{
                    seqMando[visitante]=-1;
                }
            }
        }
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
    int locAtual[NUM_TIMES];
    brStruct->violacoes=0;
    brStruct->fo=0;

    for(int i=0; i<NUM_TIMES; i++){
        locAtual[i]=i;
    }

    for(int i=0; i<NUM_RODADAS; i++){
        for(int j=0; j<NUM_TIMES; j+=2){
            int mandante=brStruct->matJogos[j][i];
            int visitante=brStruct->matJogos[j+1][i];
            brStruct->fo+=matrizDistancia[locAtual[mandante]][mandante];
            locAtual[mandante]=mandante;

            brStruct->fo+=matrizDistancia[locAtual[visitante]][mandante];
            locAtual[visitante]=mandante;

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
    time_t inicio = time(NULL);
    brasileirao solAtual;
    int iteracoes=0;
    double tempoMax=300;

    while(difftime(time(NULL),inicio)<tempoMax) {
        gerarAleatoriaGulosa(&solAtual);
        calcularFo(&solAtual);
        buscaLocal(&solAtual);

        if(solAtual.fo < brStruct->fo) {
            memcpy(brStruct, &solAtual, sizeof(brasileirao));
        }
        iteracoes++;
    }
    printf("quantidade de interacoes nos 5m: %d\n", iteracoes);
}
