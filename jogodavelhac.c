#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define tam 3
#define jogador 'X'
#define computador 'O'

char tab[tam][tam];

void tabuleiro() {
    for(int i=0; i<tam; i++) {
        for(int j=0; j<tam; j++) {
            tab[i][j] = ' ';
        }
    }
}

void printtab() {
    printf("\n");
    for(int i=0; i<tam; i++) {
        for(int j=0; j<tam; j++) {
            printf(" %c ", tab[i][j]);
            if(j < tam - 1) 
                printf("|");
        }
        printf("\n");
        if(i<tam-1) 
            printf("---+---+---\n");
    }
    printf("\n");
}
void movjog(char jog) {
    int linha, col;
    while (1) {
        printf("Jogador %c, insira uma linha (1-3) e coluna (1-3):  ", jog);
        scanf("%d %d", &linha, &col);

        if(linha >= 1 && linha <= 3 && col >= 1 && col <= 3 && tab[linha-1][col-1] == ' ') {//checando se o movimento é valido e se esta vazio
            tab[linha-1][col-1] = jog;
            break;
        }
        else{
            printf("Movimento Inválido. Tente novamente.\n");
        }
    }
}
//checagem de movimentos
int movs() {
    for(int i=0; i<tam; i++) {
        for(int j=0; j<tam; j++) {
            if(tab[i][j] == ' ') {
                return 1; //movimentos sobrando
            }
        }
    }
    return 0; //não há movimentos
}

//validação do tabuleiro para checar o estado do jogo
//checa e retorna 10, -10 ou 0 dependendo da validação
int validar() {
    for(int i=0; i<tam; i++) {
        //checagem de linhas e colunas
        if(tab[i][0] == tab[i][1] && tab[i][1] == tab[i][2] && tab[i][0] != ' ' ) {
            if(tab[i][0] == computador) {
                return 10;
            }
            else {
                return -10;
            }
        }
        if(tab[0][i] == tab[1][i] && tab[1][i] == tab[2][i] && tab[0][i] != ' ' ) {
            if(tab[0][i] == computador) {
                return 10;
            }
            else {
                return -10;
    }
}
    }
        //checagem das diagonais
        if(tab[0][0] == tab[1][1] && tab[1][1] == tab[2][2] && tab[0][0] != ' ') {
            if(tab[0][0] == computador) {
                return 10;
            }
            else {
                return -10;
        }
        }
        if(tab[0][2] == tab[1][1] && tab[1][1] == tab[2][0] && tab[0][2] != ' ') {
            if(tab[0][2] == computador) {
                return 10;
            }
            else {
                return -10;

            }
        }
    return 0; //ainda não há um vencedor   
}


//algoritmo minimax para achar o melhor movimento a se jogar
//basicamente uma função recursiva que checa a si mesma tentando achar o melhor valor de acordo com a pontuação
//-10 ou 10, e determina o movimento quando acha o melhor valor
int minimax(int prof, int max) {
    int placar = validar();
    if(placar == 10 || placar == -10) 
        return placar;
    if(!movs()) 
        return 0;
    int melhor;
    if(max) {
        melhor = INT_MIN;
    }
    else {
        melhor = INT_MAX;
    }
    
    for(int i=0; i<tam; i++) {
        for(int j=0; j<tam; j++) {
            if(tab[i][j] == ' ') {
               if(max) {
                tab[i][j] = computador;
               }
              else {
                tab[i][j] = jogador;
               }
            int valor = minimax(prof + 1, !max);
            if (max) {
                if(valor>melhor) {
                    melhor = valor;
                }
            }
            else {
                if(valor<melhor) {
                    melhor = valor;
                }
            }
            tab[i][j] = ' ';
            }
        
        }
    }
    return melhor;
}
void melhormov(int* mlinha, int* mcol) {
    int mval = INT_MIN;
    *mlinha = -1;
    *mcol = -1;
    for(int i=0; i<tam; i++) {
        for(int j=0; j<tam; j++) {
            if(tab[i][j] == ' ') {
            tab[i][j] = computador;
            int valm = minimax(0, 0);  //analisando se o valor minimax faz sentido, analisando os movimentos
            tab[i][j] = ' ';
            if (valm > mval) {
                *mlinha = i;
                *mcol = j;
                mval = valm;
                }
            }
        }
    }    
}

char qmcomeca() {
    int opcao;
    while(1) {
        printf("Quem comeca a partida?\n");
        printf("1 - Jogador Humano\n");
        printf("2 - Computador\n");
        printf("Selecione: ");
        scanf("%d", &opcao);
        if(opcao == 1) {
            return jogador;
        }
        else if(opcao == 2) {
            return computador;
        }
        else {
            printf("Opção inválida, tente novamente.\n");
        }
    }
}
void placar(int hum, int comp, int emp) {
    printf("=====PLACAR=====\n");
    printf("Humano (X) --- %d\n", hum);
    printf("Computador (O) --- %d\n", comp);
    printf("Empates --- %d", emp);
}
int main() {
    int vithum=0, vitcomp=0, empate=0;
    while(1) {
        tabuleiro();
        char jgdatual = qmcomeca();
        int vencedor = 0;
    
    printf("Partida iniciada. Quem começa: %c\n", jgdatual);
    printtab();

    while (1) {
        if(jgdatual == jogador) {
            movjog(jogador);
        }
        else { //PC
            int mlinha, mcol;
            melhormov(&mlinha, &mcol); //função para procurar o melhor movimento (melhor linha e coluna) para o pc jogar
            tab[mlinha][mcol] = computador;
        }
    
    printtab();

    vencedor = validar();
    if(vencedor == 10 || vencedor == -10) {
        printtab();
        if(vencedor == 10) {
            printf("Computador %c venceu!\n", computador);
            vitcomp++;
        }
        else {
            printf("Jogador humano %c venceu!\n", jogador);
            vithum++;
        }
        break; //termina partida
        }
        if (movs() == 0) {
            printtab();
            printf("É um empate.\n");
            empate++;
            break;
        }
    if(jgdatual == jogador) {
        jgdatual = computador;
    }
    else {
        jgdatual = jogador;
    }
    
}
    placar(vithum, vitcomp, empate);
    char resp;
    printf("\nDeseja jogar outra partida? (S/N): ");
    if(scanf(" %c", &resp) != 1) {
        resp = 'N';
    }
    if(!(resp == 'S' || resp == 's')) {
        printf("Programa encerrado.\n");
        break;
    }
    }
    return 0;
}