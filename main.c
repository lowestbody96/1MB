
#include "fenster.h"
#include "1mbassets.h"
#include "1mbfont.h"
#include <stdio.h>
#include <stdint.h>

#define WIDTH 512
#define HEIGHT 512
#define TILE_SIZE 16
#define MAP_WIDTH (WIDTH / TILE_SIZE)
#define MAP_HEIGHT (HEIGHT / TILE_SIZE)
#define NUM_SALAS 10

struct Entidade{
    int vidaMax;
    int x;
    int y;
    int vida;
    int sala;
    int tipo;
    int arma;
    int64_t ultimoAtaque;
    uint8_t equipe;
};

struct Arma{
    int dano;
    int alcance;
    int intervalo;
    int duracao;
};

void fulltela(uint32_t cor, uint32_t pixels[]) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i] = cor;
    }
}

void drawnpixel(int x, int y, uint32_t cor, uint32_t pixels[]) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        pixels[WIDTH * y + x] = cor;
    }
}

void drawnsprite(uint32_t pixels[], int tipo,
                 uint8_t sprite[][32][32], int x, int y,
                 uint32_t paleta[]) {
    for (int j = 0; j < 32; j++) {
        for (int i = 0; i < 32; i++) {
            if (sprite[tipo][j][i] != 0) {
                drawnpixel(x + i, y + j,
                           paleta[sprite[tipo][j][i]], pixels);
            }
        }
    }
}


void drawnretan(int x, int y, int p, int q,
                uint32_t cor, uint32_t pixels[]) {
    for (int j = y; j < q + y; j++) {
        for (int i = x; i < p + x; i++) {
            drawnpixel(i, j, cor, pixels);
        }
    }
}

void drawnpers(int alpha, uint8_t sprite[][32][32]
             ,uint32_t pixels[], struct Entidade ee[]){
for (int j = ee[alpha].y; j < ee[alpha].y + 32 ; j++) {
        for (int i = ee[alpha].x; i < ee[alpha].x + 32; i++) {
            if(sprite[ee[alpha].tipo][j - ee[alpha].y][i - ee[alpha].x] == 1){
                drawnpixel(i, j,0xffffff, pixels);
            }
        }
    }
}

void drawnentidades(struct Entidade ee[], int ent, uint32_t pixels[],
                     uint8_t sprite[][32][32]){
    for(int i = 0; i < ent; i++){
        
        if(ee[i].sala == ee[0].sala && ee[i].vida > 0){
    //renderiza a entidade
drawnpers(i,sprite,pixels,ee);
    
}}

}

void drawntile(int x, int y,
               const uint8_t tile[16][16],
               uint32_t pixels[]){
for(int i = 0; i < 16; i++){
    for(int j = 0; j < 16;j++){
        if(tile[i][j] == 1){
                    drawnpixel(x + j,y + i, 0xffffff, pixels);
        }

    }
}
               }


void drawnroom(int z,uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH],uint32_t pixels[],const uint8_t tile[16][16]){
    for(int j = 0; j < MAP_HEIGHT; j++){
for(int i = 0; i < MAP_WIDTH ; i++){
    if (sala[z][j][i] == 1) {
    drawntile(i* TILE_SIZE,j* TILE_SIZE,tile,pixels);
}
}
    }
}


void initroom(int z,uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH]){

for(int j = 0; j < MAP_HEIGHT; j++){
    for(int i = 0;i < MAP_WIDTH; i++){
        if(i == 0 || i == MAP_WIDTH - 1 || j == 0 || j == MAP_HEIGHT -1){
           
                sala[z][j][i] = 1;
            
        }else{ sala[z][j][i] = 0;
        }
    }
}
}

uint8_t canmove(int x, int y,int z, uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH]){
if (x < 0 || y < 0 ||
    x > MAP_WIDTH * TILE_SIZE - 32 ||
    y > MAP_HEIGHT * TILE_SIZE - 32) {
    return 0;
}
    for(int i = x / TILE_SIZE; i <= (x + 31) / TILE_SIZE; i++){
    for(int j = y / TILE_SIZE; j <= (y + 31) / TILE_SIZE; j++){
        if(sala[z][j][i] == 1){

            return 0;

            }
        }
    }            return 1;
}


    int inrange(int atacante,int atacado,struct Entidade ee[],struct Arma aa[]){
if (ee[atacante].equipe == ee[atacado].equipe) {
    return 0;
}
        if(atacado == atacante){
           return 0;
        }
if (ee[atacado].vida <= 0 || ee[atacado].sala != ee[atacante].sala || ee[atacante].vida <= 0) {
    return 0;
}
    if(ee[atacante].x < ee[atacado].x + 32 + aa[ee[atacante].arma].alcance 
        && ee[atacante].x + 32 + aa[ee[atacante].arma].alcance > ee[atacado].x 
        && ee[atacante].y < ee[atacado].y + 32 + aa[ee[atacante].arma].alcance
         && ee[atacante].y + 32 + aa[ee[atacante].arma].alcance > ee[atacado].y){
        return 1;
  }
    return 0;
}

void attack(struct Arma aa[], struct Entidade ee[],int atacante, int ent){
    int64_t agora = fenster_time();
 
                   if(agora - ee[atacante].ultimoAtaque >= aa[ee[atacante].arma].intervalo){
                for(int i = 0; i < ent; i++){
    if(inrange(atacante,i,ee,aa) == 1){

         ee[i].vida -= aa[ee[atacante].arma].dano;   


    
}
            ee[atacante].ultimoAtaque = agora;   }      
    }
 

}


int proxsala(int x, int y,int atual, uint8_t sala[][MAP_HEIGHT][MAP_WIDTH]){
    int tile = sala[atual][(y + 16) / TILE_SIZE][(x + 16) / TILE_SIZE];
if (tile >= 2 && tile < NUM_SALAS + 2) {
    return tile - 2;
}
else{return atual;}}

void initporta(int origem, int destino, int x, int y,
               int largura, int altura,
               uint8_t sala[][MAP_HEIGHT][MAP_WIDTH]){
    
      for (int j = y; j < altura + y; j++) {
        for (int i = x; i < largura + x; i++) {
            sala[origem][j][i] = destino + 2;
        }
    }
               }

    int canmoveentidade(int ii , struct Entidade ee[],int ww,int x, int y){
        
for(int i = 0; i < ww; i++){
    if (i == ii ||
    ee[i].vida <= 0 ||
    ee[i].sala != ee[ii].sala) {
    continue;
}
    if(x < ee[i].x + 32 && x + 32 > ee[i].x && y < ee[i].y + 32 && y + 32 > ee[i].y){
        return 0;
    }
}return 1;
    }

void moveenemy(struct Entidade ee[],int alpha,int salaAtual,uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH],struct Arma aa[]){

    for(int i = 1; i < alpha; i++){
if (ee[i].vida <= 0 || ee[i].sala != salaAtual) {
    continue;
}if(inrange(i,0,ee,aa) == 1){
    attack(aa,ee,i,alpha);
    continue;
}
    if(ee[i].y > ee[0].y && canmove(ee[i].x, ee[i].y -1,salaAtual,sala) && canmoveentidade(i, ee, alpha, ee[i].x, ee[i].y - 1) == 1){
        ee[i].y -=1;
    }else if(ee[i].y < ee[0].y && canmove(ee[i].x, ee[i].y +1,salaAtual,sala) && canmoveentidade(i, ee, alpha, ee[i].x, ee[i].y + 1) == 1){
        ee[i].y +=1;
    }
    else if(ee[i].x > ee[0].x && canmove(ee[i].x - 1, ee[i].y,salaAtual,sala) && canmoveentidade(i, ee, alpha, ee[i].x - 1, ee[i].y )== 1){
        ee[i].x -=1;
    }else if(ee[i].x < ee[0].x && canmove(ee[i].x + 1, ee[i].y,salaAtual,sala) && canmoveentidade(i, ee, alpha, ee[i].x + 1, ee[i].y ) == 1){
        ee[i].x +=1;
    }

    }

}

void drawnbar(int x, int y, int64_t atual, int max,
              int total, uint32_t pixels[]){
                if(atual > max){
                    atual = max;
                }
                if(atual < 0){
                    atual = 0;
                }
                if(max > 0){
                 drawnretan(x,y,TILE_SIZE * ((atual * total) / max),TILE_SIZE,0xffffff,pixels);   
                }

              }

 void drawnchar(int x, int y,const uint8_t fonte[36][7][5],
                 char ww, uint32_t pixels[]){
int indice;
         if(ww >= 'A' && ww <= 'Z'){
     indice = ww - 65;}else if(ww >= '0' && ww <= '9'){
     indice = ww - 22;}else{
        return;
     }

                    
for(int i = 0; i < 7; i++){
    for(int j = 0; j < 5;j++){
        if(fonte[indice][i][j] == 1){
                    drawnpixel(x + j,y + i, 0xffffff, pixels);
        }

    }
}
 }

 void drawntext(int x, int y,
               const uint8_t fonte[36][7][5],
               const char texto[],
               uint32_t pixels[]){
for(int i = 0;texto[i] != '\0'; i++){
 
    drawnchar(x + 6 * i,y,fonte,texto[i],pixels);
}
}
 
void initentidades(struct Entidade ee[]){
        ee[0].vidaMax = 500;
      ee[0].x = 100;
     ee[0].y = 50;
  ee[0].vida = 500;
  ee[0].sala = 0;
  ee[0].tipo = 0;
ee[0].arma = 0;
ee[0].equipe = 0;
ee[1].ultimoAtaque = 0;
    ee[1].vidaMax = 100;
      ee[1].x = 100;
     ee[1].y = 50;
  ee[1].vida = 100;
ee[1].arma = 0;
  ee[1].sala = 1;
  ee[1].tipo = 1;
  ee[1].equipe = 1;
  ee[0].ultimoAtaque = 0;
}

    void reposicionar(struct Entidade ee[], int tx, int ty){
        if(	tx >= MAP_WIDTH - 2){
            ee[0].x = 3 * TILE_SIZE;
        }
        else if(	tx < 2){
            ee[0].x = WIDTH - 5 * TILE_SIZE;
        }
        else if(	ty >= MAP_HEIGHT - 2){
            ee[0].y = 3 * TILE_SIZE;

        }
        else if(ty < 2){
            ee[0].y = HEIGHT - 5 * TILE_SIZE;
        }
    }

    void initmapa(uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH]){
        for (int i = 0; i < NUM_SALAS; i++) {
    initroom(i, sala);

initporta(0, 1, 30, 14, 2, 3, sala);
initporta(1, 2, 30, 14, 2, 3, sala);
initporta(2, 1, 0, 14, 2, 3, sala);
initporta(1, 0, 0, 14, 2, 3, sala);
initporta(1, 3, 14, 0, 3, 2, sala);
initporta(3, 1, 14, 30, 3, 2, sala);
initporta(2, 4, 30, 14, 2, 3, sala);
initporta(4, 2, 0, 14, 2, 3, sala);
initporta(4, 7, 30, 14, 2, 3, sala);
initporta(7, 4, 0, 14, 2, 3, sala);
initporta(3, 5, 30, 14, 2, 3, sala);
initporta(5, 3, 0, 14, 2, 3, sala);
initporta(5, 6, 30, 14, 2, 3, sala);
initporta(6, 5, 0, 14, 2, 3, sala);
initporta(4, 6, 14, 0, 3, 2, sala);
initporta(6, 4, 14, 30, 3, 2, sala);
initporta(6, 8, 14, 0, 3, 2, sala);
initporta(8, 6, 14, 30, 3, 2, sala);
initporta(8, 9, 14, 0, 3, 2, sala);
initporta(9, 8, 14, 30, 3, 2, sala);

}
    }
int salalimpa(int atual, const struct Entidade ee[], int ent){
    for(int i = 1; i < ent; i++){
        if(ee[i].sala == ee[0].sala && ee[i].vida > 0 && ee[i].equipe != ee[0].equipe){
            return 0;
        }
    }return 1;
}
              //main----------------------------------
    int main() {
    uint32_t pixels[WIDTH * HEIGHT] = {0};

int proxima,tx,ty;
uint8_t estado = 1;
uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH];
int8_t conexoes[NUM_SALAS][4];
const char text[6][40] = {
    "HEALTH",
    "COOLDOWN",
    "YOU",
 "DIED",
 "PRESS R TO RESTART"
};

    struct fenster Janela = {
        .title = "1Mb",
        .width = WIDTH,
        .height = HEIGHT,
        .buf = pixels
    };



struct Entidade ee[2];
initentidades(ee);

uint8_t sprite[5][32][32] = {
    JOGADOR,
    CAVALEIRO,
    SPRITE_SENTINELA,
    SPRITE_MONGE,
    SPRITE_REI
};

uint8_t papa[64][64] = SPRITE_PAPA;
const uint8_t muro[16][16] = TILE_MURO;

struct Arma aa[1];
aa[0].dano = 0;
aa[0].alcance = 12;
aa[0].intervalo = 350;
aa[0].duracao = 200;

initmapa(sala);

    fenster_open(&Janela);


    sala[0][8][8] = 1;
    sala[0][7][8] = 1;
    sala[0][6][8] = 1;

    sala[1][8][4] = 1;
    sala[1][7][5] = 1;
    sala[1][6][5] = 1;




    while (fenster_loop(&Janela) == 0) { //jogo rodando
        if(estado == 1){
                    fulltela(0x0000, pixels);
drawnroom(ee[0].sala,sala,pixels,muro);
drawnentidades(ee,2,pixels,sprite);
drawnbar(20, 40, ee[0].vida,ee[0].vidaMax,
              10,  pixels);
              drawntext(20,20,fonte,text[0],pixels);
 drawnbar(20, 80,
         fenster_time() - ee[0].ultimoAtaque,
         aa[ee[0].arma].intervalo,
         10, pixels);
         drawntext(20,60,fonte,text[1],pixels);

if (Janela.keys['W'] == 1){
   ee[0].y -= (
    canmove(ee[0].x, ee[0].y - 1, ee[0].sala, sala)
    &&
    canmoveentidade(0, ee, 2, ee[0].x, ee[0].y - 1)
);
}
if (Janela.keys['A'] == 1){
ee[0].x -= (
    canmove(ee[0].x - 1, ee[0].y, ee[0].sala, sala)
    &&
    canmoveentidade(0, ee, 2, ee[0].x - 1, ee[0].y)
);
}
if (Janela.keys['S'] == 1){
ee[0].y += (
    canmove(ee[0].x, ee[0].y + 1, ee[0].sala, sala)
    &&
    canmoveentidade(0, ee, 2, ee[0].x, ee[0].y + 1)
);
}
if (Janela.keys['D'] == 1){
ee[0].x += (
    canmove(ee[0].x + 1, ee[0].y, ee[0].sala, sala)
    &&
    canmoveentidade(0, ee, 2, ee[0].x + 1, ee[0].y)
);
}
if (Janela.keys[' '] == 1){
attack(aa,ee,0,2);
}

moveenemy(ee,2,ee[0].sala,sala,aa);

tx = (ee[0].x + 16) / TILE_SIZE;
ty = (ee[0].y + 16) / TILE_SIZE;

proxima = proxsala(ee[0].x, ee[0].y, ee[0].sala, sala);

if (proxima != ee[0].sala &&
    salalimpa(ee[0].sala, ee, 2)) {

    ee[0].sala = proxima;
    reposicionar(ee, tx, ty);
}
if (ee[0].vida <= 0) {
    estado = 2;
}

} else if (estado == 2) {
    fulltela(0x000000, pixels);
    drawntext(200, 200, fonte, text[2], pixels);
    drawntext(200, 220, fonte, text[3], pixels);
    drawntext(200,260,fonte,text[4],pixels);
    if (Janela.keys['R'] == 1){
initentidades(ee);
estado = 1;

}
}

fenster_sleep(0);


    }
    fenster_close(&Janela);

    return 0;
}