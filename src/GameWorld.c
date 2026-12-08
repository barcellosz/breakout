/**
 * @file GameWorld.c
 * @author Prof. Dr. David Buzatto
 * @brief GameWorld implementation.
 * 
 * @copyright Copyright (c) 2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#include "raylib/raylib.h"
//#include "raylib/raymath.h"
//#define RAYGUI_IMPLEMENTATION    // to use raygui, comment these three lines.
//#include "raylib/raygui.h"       // other compilation units must only include
//#undef RAYGUI_IMPLEMENTATION     // raygui.h

#include "Bolinha.h"
#include "GameWorld.h"
#include "Jogador.h"
#include "ResourceManager.h"

typedef enum EstadoJogo {
    INICIO,
    JOGANDO,
    AGUARDANDO
} EstadoJogo;

/**
 * Resolve a colisão entre a bolinha "b" com os alvos da partida.
 * Ao colidir com um alvo a bolinha é reposicionada, o alvo em questão
 * perde um ponto de hp e o jogador deve ganhar alguma quantidade de pontos.
 */
void resolverColisaoBolinhaAlvos( Bolinha *b, Alvo *alvos, Jogador *j, int quantidade );
void resolverColisaoBolinhaJogador (Bolinha *b, Jogador *j);
void atualizarPowerUp (Bolinha *b, Alvo *alvos, Jogador *j, int quantidade);
void perdaVidasJogador (Jogador *j, Bolinha *b);
void desenharVidasPonto (Jogador *j);
void telasVitoriaDerrota (Jogador *j, Alvo *alvos, int quantidade);

EstadoJogo estado = INICIO;

bool powerUp = false;
double tempoPowerUp = 0;

/**
 * @brief Creates a dinamically allocated GameWorld struct instance.
 */
GameWorld *createGameWorld( void ) {

    GameWorld *gw = (GameWorld*) malloc( sizeof( GameWorld ) );

    int larguraJogador = 150;
    int alturaJogador = 20;

    gw->jogador = (Jogador) {
        .ret = { 
            GetScreenWidth() / 2 - larguraJogador / 2, 
            GetScreenHeight() - 3 * alturaJogador, 
            larguraJogador, 
            alturaJogador
        },
        .velocidadeBase = 200,
        .velocidadeAtual = 0,
        .cor = WHITE,
        .hp = 3,
        .pontuacao = 0
    };

    gw->bolinha = (Bolinha) {
        .centro = { 
            GetScreenWidth() / 2,
            gw->jogador.ret.y - gw->jogador.ret.width
        },
        .raio = 10,
        .vel = { 200, -200 },
        .cor = WHITE
    };

    gw->lin = 10;
    gw->col = 7;

    // cria um array de alvos de lin * col (nesse caso, 60 alvos)
    gw->alvos = (Alvo*) malloc( sizeof( Alvo ) * gw->lin * gw->col );

    Color coresAlvos[] = {
        { 100, 200, 50, 255 },     // { vermelho, verde, azul, alpha }
        GetColor( 0x0099CCFF ), // GetColor( cor em hexadecimal )
        BLUE,                   // constante para cor
        GREEN,
        ORANGE,
        RED,
        WHITE,
        PURPLE,
        YELLOW,
        DARKGREEN
    };

    int larguraAlvo = 80;
    int alturaAlvo = 20;
    int espaco = 5;
    int larguraTotal = larguraAlvo * gw->col + espaco * ( gw->col - 1 );
    int xIni = GetScreenWidth() / 2 - larguraTotal / 2;
    int yIni = 150;

    for ( int i = 0; i < gw->lin; i++ ) {
        for ( int j = 0; j < gw->col; j++ ) {

            // calculo da posição linear de um elemento da grade linhas x colunas
            // dentro do array de alvos
            int p = i * gw->col + j;

            gw->alvos[p] = (Alvo) {
                .ret = {
                    .x = xIni + j * ( larguraAlvo + espaco ), // cálculo da posição horizontal (depende da coluna atual)
                    .y = yIni + i * ( alturaAlvo + espaco ),  // cálculo da posição vertical (depende da linha atual)
                    .width = larguraAlvo,
                    .height = alturaAlvo,
                },
                .cor = coresAlvos[i], // cuidado aqui...
                .hp = 1,
                .pontos = 15
            };

            int n1 = GetRandomValue(0, 6);
            int n2 = GetRandomValue(7, 13);
            int n3 = GetRandomValue(14, 20);
            int n4 = GetRandomValue(21, 27);
            int n5 = GetRandomValue(28, 34);
            if (p == n1 || p == n2 || p == n3 || p == n4 || p == n5) {
                if (p % 2 == 0) {
                    gw->alvos[p].cor = BROWN;
                    gw->alvos[p].hp = 3;
                } else {
                    gw->alvos[p].cor = PINK;
                    gw->alvos[p].pontos = 20;
                }
            }

        }

    }

    return gw;

}

/**
 * @brief Destroys a GameWindow object and its dependecies.
 */
void destroyGameWorld( GameWorld *gw ) {
    free( gw );
}

/**
 * @brief Reads user input and updates the state of the game.
 */
void updateGameWorld( GameWorld *gw, float delta ) {
    if (estado == INICIO) {
        if (IsKeyPressed(KEY_SPACE)) {
            gw->jogador.hp = 3;
            estado = JOGANDO;
            gw->bolinha.vel.x = GetRandomValue(0, 1) == 0 ? 200 : -200;
            gw->bolinha.vel.y = -200;
        }
    }

    if (estado == JOGANDO) {
        entradaJogador( &gw->jogador );
        atualizarJogador( &gw->jogador, delta );
        atualizarBolinha( &gw->bolinha, delta );   
        resolverColisaoBolinhaAlvos( &gw->bolinha, gw->alvos, &gw->jogador, gw->lin * gw->col );
        resolverColisaoBolinhaJogador (&gw->bolinha, &gw->jogador);
        atualizarPowerUp (&gw->bolinha, gw->alvos, &gw->jogador, gw->lin * gw->col);
        perdaVidasJogador(&gw->jogador, &gw->bolinha);
    }

    if (estado == AGUARDANDO) {
        if (IsKeyPressed(KEY_SPACE)) {
            estado = JOGANDO;
            gw->bolinha.vel.x = GetRandomValue(0, 1) == 0 ? 200 : -200;
            gw->bolinha.vel.y = -200;
        }
    }
}

/**
 * @brief Draws the state of the game.
 */
void drawGameWorld( GameWorld *gw ) {

    BeginDrawing();
    ClearBackground( BLACK );

    if (estado == INICIO) {
        int margem = 200;
        int tamanhoFonte = 20;
        const char *textoJogar = TextFormat("Pressione espaco para jogar!");
        DrawText(textoJogar, GetScreenWidth() / 2 - margem, GetScreenHeight() / 2 + 100, tamanhoFonte, WHITE);
    }

    desenharJogador( &gw->jogador );
    desenharBolinha( &gw->bolinha );
    desenharAlvos( gw->alvos, gw->lin * gw->col );

    desenharVidasPonto(&gw->jogador);

    telasVitoriaDerrota(&gw->jogador, gw->alvos, gw->lin * gw->col);

    EndDrawing();

}

void resolverColisaoBolinhaAlvos( Bolinha *b, Alvo *alvos, Jogador *j, int quantidade ) {

    for ( int i = 0; i < quantidade; i++ ) {

        // para cada alvo
        Alvo *alvo = &alvos[i];

        // verifica se ainda tem vida (hp > 0) e se a bolinha colidiu com seu retângulo
        if ( alvo->hp > 0 && CheckCollisionCircleRec( b->centro, b->raio, alvo->ret ) ) {

            // perde um ponto de vida
            alvo->hp--;

            // jogador ganha pontos
            if (alvo->hp == 0) {
                j->pontuacao += alvo->pontos;
            }

            // power up
            if (alvo->pontos == 20 && !powerUp) {
                powerUp = true;
                tempoPowerUp = GetTime();
                j->ret.x -= 20;
                j->ret.width += 40;
            }

            // calcula o aumento da velocidade da bolinha conforme os pontos do jogador
            int a = 1 + (j->pontuacao / 1100);

            // reposicionamento e espelhamento apropriado da velocidade da bolinha
            
            // coordenada do centro do alvo
            float centroAlvoX = alvo->ret.x + alvo->ret.width  / 2.0f;
            float centroAlvoY = alvo->ret.y + alvo->ret.height / 2.0f;

            // calcula a sobreposição (penetração) da bolinha em cada eixo
            // o menor overlap indica por qual face a bolinha entrou de fato
            float overlapX = ( b->raio + alvo->ret.width  / 2.0f ) - fabs( b->centro.x - centroAlvoX );
            float overlapY = ( b->raio + alvo->ret.height / 2.0f ) - fabs( b->centro.y - centroAlvoY );

            if ( overlapX < overlapY ) {

                // colisão lateral (esquerda ou direita): empurra em X e espelha vel.x
                if ( b->centro.x < centroAlvoX ) {
                    b->centro.x = alvo->ret.x - b->raio;                    // sai pela esquerda
                } else {
                    b->centro.x = alvo->ret.x + alvo->ret.width + b->raio;  // sai pela direita
                }
                b->vel.x = -b->vel.x * a;

            } else {

                // colisão topo/base: empurra em Y e espelha vel.y
                if ( b->centro.y < centroAlvoY ) {
                    b->centro.y = alvo->ret.y - b->raio;                     // sai por cima
                } else {
                    b->centro.y = alvo->ret.y + alvo->ret.height + b->raio;  // sai por baixo
                }
                b->vel.y = -b->vel.y * a;

            }

        }
    }

}

void resolverColisaoBolinhaJogador (Bolinha *b, Jogador *j) {
    if (CheckCollisionCircleRec(b->centro, b->raio, j->ret)) {
        b->centro.y = j->ret.y - b->raio;
        b->vel.y = -b->vel.y;
    }
}

void atualizarPowerUp (Bolinha *b, Alvo *alvos, Jogador *j, int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        Alvo *alvo = &alvos[i];
        if (alvo->hp > 0 && CheckCollisionCircleRec(b->centro, b->raio, alvo->ret)) {
            if (powerUp && GetTime() - tempoPowerUp >= 3) {
                j->ret.x += 20;
                j->ret.width -= 40;
                powerUp = false;
            }
        }
    }
}

void perdaVidasJogador (Jogador *j, Bolinha *b) {
    if (b->centro.y + b->raio == GetScreenHeight()) {
        j->hp--;
        b->vel = (Vector2) { 0 };
        b->centro.x = GetScreenWidth() / 2;
        b->centro.y = j->ret.y - j->ret.width;
        estado = AGUARDANDO;
    }
}

void desenharVidasPonto (Jogador *j) {
    int margem = 20;
    int tamanhoFonte = 20;
    const char *textoVida = TextFormat("HP: %d", j->hp);
    const char *textoPonto = TextFormat("Pontos: %d", j->pontuacao);
    int larguraTexto = MeasureText(textoPonto, tamanhoFonte);
    DrawText(textoVida, margem, margem, tamanhoFonte, RED);
    DrawText(textoPonto, GetScreenWidth() - margem - larguraTexto, margem, tamanhoFonte, LIME);
}

void telasVitoriaDerrota (Jogador *j, Alvo *alvos, int quantidade) {
    int alvosQuebrados = 0;
    int margem = 200;
    int tamanhoFonte = 20;
    int meioX = GetScreenWidth() / 2;
    int meioY= GetScreenHeight() / 2;
    Color corV = {0, 255, 0, 150};
    Color corD = {255, 0, 0, 200};
    for (int i = 0; i < quantidade; i++) {
        Alvo *alvo = &alvos[i];
        if (alvo->hp == 0) {
            alvosQuebrados++;
        }
    }
    if (alvosQuebrados == quantidade) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), corV);
        const char *textoVitoria = TextFormat("Parabens, voce venceu!\n Sua pontuacao foi %d", j->pontuacao);
        const char *textoJogar = TextFormat("Pressione espaco para jogar!");
        int larguraTexto = MeasureText(textoVitoria, tamanhoFonte);
        DrawText(textoVitoria, meioX - margem + larguraTexto, meioY, tamanhoFonte, WHITE);
        DrawText(textoJogar, meioX - margem, meioY + 100, tamanhoFonte, WHITE);
        estado = INICIO;
        j->pontuacao = 0;
        for (int i = 0; i < quantidade; i++) {
            Alvo *alvo = &alvos[i];
            alvo->hp = 1;
        }
    }

    if (j->hp == 0) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), corD);
        const char *textoDerrota = TextFormat("Que pena, voce perdeu!\n Sua pontuacao foi %d", j->pontuacao);
        const char *textoJogar = TextFormat("Pressione espaco para jogar!");
        int larguraTexto = MeasureText(textoDerrota, tamanhoFonte);
        DrawText(textoDerrota, meioX - margem + larguraTexto, meioY, tamanhoFonte, WHITE);
        DrawText(textoJogar, meioX - margem, meioY + 100, tamanhoFonte, WHITE);
        estado = INICIO;
        j->pontuacao = 0;
        for (int i = 0; i < quantidade; i++) {
            Alvo *alvo = &alvos[i];
            alvo->hp = 1;
        }
    }
}