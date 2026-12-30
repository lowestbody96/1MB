
#include "fenster.h"
#include "1mbassets.h"
#include "1mbfont.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 512
#define HEIGHT 512
#define TILE_SIZE 16
#define MAP_WIDTH (WIDTH / TILE_SIZE)
#define MAP_HEIGHT (HEIGHT / TILE_SIZE)
#define NUM_SALAS 10
#define NUM_ENTIDADES 18
#define NUM_ARMAS 4
#define NUM_ITENS (NUM_ARMAS + 2)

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
    int tamanho;
};

struct Arma{
    int dano;
    int alcance;
    int intervalo;
    int duracao;
    const char *nome;
};

struct Item {
    int x;
    int y;
    int sala;
    int tipo;
    int valor;
    uint8_t ativo;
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



void drawnretan(int x, int y, int p, int q,
                uint32_t cor, uint32_t pixels[]) {
    for (int j = y; j < q + y; j++) {
        for (int i = x; i < p + x; i++) {
            drawnpixel(i, j, cor, pixels);
        }
    }
}

void drawnpers(int alpha, uint8_t sprite[][32][32],const uint8_t papa[64][64],
             uint32_t pixels[], struct Entidade ee[]){
                if (ee[alpha].tipo != 5){
                    for (int j = ee[alpha].y; j < ee[alpha].y + 32 ; j++) {
        for (int i = ee[alpha].x; i < ee[alpha].x + 32; i++) {
            if(sprite[ee[alpha].tipo][j - ee[alpha].y][i - ee[alpha].x] == 1){
                drawnpixel(i, j,0xffffff, pixels);
            }
        }
    }
                }else if(ee[alpha].tipo == 5){
                       for (int j = ee[alpha].y; j < ee[alpha].y + 64 ; j++) {
        for (int i = ee[alpha].x; i < ee[alpha].x + 64; i++) {
            if(papa[j - ee[alpha].y][i - ee[alpha].x]== 1){
                drawnpixel(i, j,0xffffff, pixels);
            }
        }
    }
                }

}

void drawnentidades(struct Entidade ee[], int ent, uint32_t pixels[],
                     uint8_t sprite[][32][32],const uint8_t papa[64][64]){

    for(int i = 0; i < ent; i++){
        
        if(ee[i].sala == ee[0].sala && ee[i].vida > 0){
    //renderiza a entidade
drawnpers(i,sprite,papa,pixels,ee);
    
}}

}

void drawntile(int x, int y,
               const uint8_t tile[16][16],
               uint32_t pixels[]) {
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 16; j++) {
            if (tile[i][j] == 1) {
                drawnpixel(x + j, y + i, 0xffffff, pixels);
            }
        }
    }
}


void drawnroom(int z,uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH],uint32_t pixels[],const uint8_t tiles[5][16][16]){
    for(int j = 0; j < MAP_HEIGHT; j++){
for(int i = 0; i < MAP_WIDTH ; i++){
    if (sala[z][j][i] == 1) {
    drawntile(i* TILE_SIZE,j* TILE_SIZE,tiles[0],pixels);
}else if(sala[z][j][i] >= 12 && sala[z][j][i] <=15){
    drawntile(i* TILE_SIZE,j* TILE_SIZE,tiles[sala[z][j][i] -11],pixels);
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

uint8_t canmove(int x, int y,int z, uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH],int tamanho){
if (x < 0 || y < 0 ||
    x > MAP_WIDTH * TILE_SIZE - tamanho ||
    y > MAP_HEIGHT * TILE_SIZE - tamanho) {
    return 0;
}
    for(int i = x / TILE_SIZE; i <= (x + tamanho -1) / TILE_SIZE; i++){
    for(int j = y / TILE_SIZE; j <= (y + tamanho - 1) / TILE_SIZE; j++){
        if (sala[z][j][i] == 1 ||
    sala[z][j][i] == 12 ||
    sala[z][j][i] == 15) {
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
    if(ee[atacante].x < ee[atacado].x + ee[atacado].tamanho + aa[ee[atacante].arma].alcance
        && ee[atacante].x + ee[atacante].tamanho + aa[ee[atacante].arma].alcance  > ee[atacado].x
        && ee[atacante].y < ee[atacado].y + ee[atacado].tamanho +aa[ee[atacante].arma].alcance && ee[atacante].y + ee[atacante].tamanho +
   aa[ee[atacante].arma].alcance > ee[atacado].y){
        return 1;
  }
    return 0;
}

void attack(struct Arma aa[], struct Entidade ee[],int atacante, int ent){
    int64_t agora = fenster_time();
    int dano = aa[ee[atacante].arma].dano;
 
                   if(agora - ee[atacante].ultimoAtaque >= aa[ee[atacante].arma].intervalo){
                for(int i = 0; i < ent; i++){
    if(inrange(atacante,i,ee,aa) == 1){

if (ee[atacante].equipe == 1) {
    dano /= 2;
}
         ee[i].vida -= dano;   


    
}
            ee[atacante].ultimoAtaque = agora;   }      
    }
 

}

void drawnattack(const struct Entidade ee[],
                 const struct Arma aa[],
                 int indice,
                 uint32_t pixels[]){
int alcance = aa[ee[indice].arma].alcance;
int tamanho = ee[indice].tamanho;
int x = ee[indice].x - alcance;
int y = ee[indice].y - alcance;
int lado = tamanho + 2 * alcance;
                    if (fenster_time() - ee[indice].ultimoAtaque < aa[ee[indice].arma].duracao){
drawnretan(x, y, lado, 1, 0xffffff, pixels);
drawnretan(x, y, 1, lado, 0xffffff, pixels);

drawnretan(x, y + lado - 1, lado, 1, 0xffffff, pixels);
drawnretan(x + lado - 1, y, 1, lado, 0xffffff, pixels);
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
if (x < ee[i].x + ee[i].tamanho &&
    x + ee[ii].tamanho > ee[i].x &&
    y < ee[i].y + ee[i].tamanho &&
    y + ee[ii].tamanho > ee[i].y) {
    return 0;
}
}return 1;
    }
    void drawnbar(int x, int y, int64_t atual, int max,
              int largura, int altura, uint32_t pixels[]){
                if(atual > max){
                    atual = max;
                }
                if(atual < 0){
                    atual = 0;
                }
                if(max > 0){
                 drawnretan(x, y, (largura * atual) / max, altura, 0xffffff, pixels);
                }

              }
              void drawnvidaenemy(const struct Entidade ee[],
                    int indice, uint32_t pixels[]){
                        if(ee[indice].tipo == 5){
 drawnbar((WIDTH - 400) / 2,HEIGHT - 40, ee[indice].vida, ee[indice].vidaMax,400,12,pixels);
                        }
                        else{
    drawnbar(ee[indice].x,ee[indice].y - 8, ee[indice].vida, ee[indice].vidaMax,ee[indice].tamanho,4,pixels);
                    }}

 void drawnchar(int x, int y,const uint8_t fonte[36][7][5],
                 char ww, uint32_t pixels[],int escala){
int indice;
         if(ww >= 'A' && ww <= 'Z'){
     indice = ww - 65;}else if(ww >= '0' && ww <= '9'){
     indice = ww - 22;}else{
        return;
     }

                    
for(int i = 0; i < 7; i++){
    for(int j = 0; j < 5;j++){
        if(fonte[indice][i][j] == 1){
                    drawnretan(x + j * escala,y + i * escala,escala,escala, 0xffffff, pixels);
        }

    }
}
 }

void moveenemy(struct Entidade ee[],int alpha,int salaAtual,uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH],struct Arma aa[],uint32_t pixels[]){

    for(int i = 1; i < alpha; i++){
if (ee[i].vida <= 0 || ee[i].sala != salaAtual || ee[i].tipo == 4) {
    continue;
}
drawnattack(ee,aa,i,pixels);
drawnvidaenemy(ee,i,pixels);
if(inrange(i,0,ee,aa) == 1){
    attack(aa,ee,i,alpha);
    
    continue;
}
    if(ee[i].y > ee[0].y && canmove(ee[i].x, ee[i].y -1,salaAtual,sala,ee[i].tamanho) && canmoveentidade(i, ee, alpha, ee[i].x, ee[i].y - 1) == 1){
        ee[i].y -=1;
    }else if(ee[i].y < ee[0].y && canmove(ee[i].x, ee[i].y +1,salaAtual,sala,ee[i].tamanho) && canmoveentidade(i, ee, alpha, ee[i].x, ee[i].y + 1) == 1){
        ee[i].y +=1;
    }
    else if(ee[i].x > ee[0].x && canmove(ee[i].x - 1, ee[i].y,salaAtual,sala,ee[i].tamanho) && canmoveentidade(i, ee, alpha, ee[i].x - 1, ee[i].y )== 1){
        ee[i].x -=1;
    }else if(ee[i].x < ee[0].x && canmove(ee[i].x + 1, ee[i].y,salaAtual,sala,ee[i].tamanho) && canmoveentidade(i, ee, alpha, ee[i].x + 1, ee[i].y ) == 1){
        ee[i].x +=1;
    }

    }

}



 void drawntext(int x, int y,
               const uint8_t fonte[36][7][5],
               const char texto[],
               uint32_t pixels[],int escala){
for(int i = 0;texto[i] != '\0'; i++){
 
    drawnchar(x + 6 * i* escala,y,fonte,texto[i],pixels,escala);
}
}

void drawncentertext(int y,
                     const uint8_t fonte[36][7][5],
                     const char texto[],
                     uint32_t pixels[],
                     int escala){
int larguraTexto = (strlen(texto) * 6 - 1) * escala;
int x = WIDTH / 2 - larguraTexto / 2;
drawntext(x,y,fonte,texto,pixels,escala);
}
void drawnmenu(const uint8_t fonte[36][7][5],
               uint32_t pixels[]){
    fulltela(0x000000, pixels);
    const char *texto[] = {
    "A 1MB GAME",
    "1 MERCENARY",
    "BUSHIDO",
    "PRESS ENTER TO PLAY",
    "H FOR INSTRUCTIONS",
    "ESC TO EXIT",
    "MADE IN HEAVEN"
};

    drawncentertext(40, fonte, texto[0], pixels, 2);

    drawncentertext(100, fonte, texto[1], pixels, 5);
    drawncentertext(150, fonte, texto[2], pixels, 8);
    drawncentertext(310, fonte, texto[3], pixels, 3);
 
    drawncentertext(360, fonte, texto[4], pixels, 2);
 
    drawncentertext(390, fonte, texto[5], pixels, 2);
  
    drawncentertext(470, fonte, texto[6], pixels, 1);
               }
               void drawnintro(const uint8_t fonte[36][7][5],
               uint32_t pixels[],int64_t inicioIntro){
                fulltela(0x000000, pixels);
                int64_t decorrido = fenster_time() - inicioIntro;
    const char *texto[] = {
    "KINGDOM IS DEAD",
    "CROWN IS FUEL",
    "CASTLE IS FULL",
    " ",
    "A LONE MERCENARY ENTERS THE CASTLE",
    "HIS GOAL IS SIMPLE",
    " ",
    "CLAIM THE THRONE",
    "PRESS SPACE TO CONTINUE"
 
};

    for(int i = 0; i < 9; i++){
    if (decorrido >= i * 1000){
        
      drawncentertext(40 + 40*i, fonte, texto[i], pixels, 2);
}
}

               }
               void drawninstructions(const uint8_t fonte[36][7][5],
                       uint32_t pixels[]){
fulltela(0x000000, pixels);
    const char *texto[] = {
    "HOW TO PLAY",
    "W A S D   MOVE",
    "SPACE BAR   ATTACK",
    " E    SWAP WEAPON",
    " R    RESTART",
    " ",
    " ",
    "DEFEAT ENEMIES TO OPEN DOORS",
    "COLLECT ITEMS TO RESTORE HEALTH",
    "REACH THE THRONE ROOM",
    " ",
    "ESC TO RETURN"
 
};
    for(int i = 0; i < 12; i++){
  
        
      drawncentertext(20 + 40*i, fonte, texto[i], pixels, 2);
}
                       }

void initentidade(struct Entidade ee[], int indice,
                  int x, int y, int vida,
                  int sala, int tipo, int arma,
                  int equipe,int tamanho){

    ee[indice].x = x;
 ee[indice].y =y;
 ee[indice].vida = vida;
  ee[indice].vidaMax = vida;
 ee[indice].sala = sala;
  ee[indice].tipo = tipo;
   ee[indice].arma = arma;
    ee[indice].equipe = equipe;
    ee[indice].ultimoAtaque = 0;
    ee[indice].tamanho = tamanho;
 
} 

void initentidades(struct Entidade ee[]){

    initentidade(ee, 0, 50, 50, 500, 0, 0, 0, 0, 32);

    initentidade(ee, 1, 100, 50, 100, 1, 1, 0, 1, 32);

    initentidade(ee, 2, 100, 50, 100, 2, 1, 0, 1, 32);
    initentidade(ee, 3, 150, 100, 100, 2, 1, 0, 1, 32);
    initentidade(ee, 4, 410, 50, 100, 2, 1, 0, 1, 32);

    initentidade(ee, 5, 70, 70, 700, 8, 5, 3, 1, 64);

    initentidade(ee, 6, 250, 250, 1, 9, 4, 3, 1, 32);

    initentidade(ee, 7, 100, 50, 80, 3, 3, 3, 1, 32);
    initentidade(ee, 8, 200, 50, 80, 3, 3, 3, 1, 32);

    initentidade(ee, 9, 100, 50, 80, 5, 3, 3, 1, 32);
    initentidade(ee, 10, 200, 50, 80, 5, 3, 3, 1, 32);
    initentidade(ee, 11, 200, 150, 80, 5, 3, 3, 1, 32);

    initentidade(ee, 12, 100, 50, 100, 6, 1, 0, 1, 32);
    initentidade(ee, 13, 300, 50, 100, 6, 1, 0, 1, 32);

    initentidade(ee, 14, 100, 100, 150, 4, 2, 1, 1, 32);
    initentidade(ee, 15, 300, 100, 150, 4, 2, 1, 1, 32);

    initentidade(ee, 16, 100, 350, 150, 6, 2, 1, 1, 32);
    initentidade(ee, 17, 350, 350, 150, 6, 2, 1, 1, 32);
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
        }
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
int salalimpa(const struct Entidade ee[], int ent){
    for(int i = 1; i < ent; i++){
        if(ee[i].sala == ee[0].sala && ee[i].vida > 0 && ee[i].equipe != ee[0].equipe){
            return 0;
        }
    }return 1;
}

void initarmas(struct Arma aa[]){
aa[0] = (struct Arma){
    .dano = 50,
    .alcance = 14,
    .intervalo = 350,
    .duracao = 200,
    .nome = "DAGGER"
};
aa[1] = (struct Arma){
    .dano = 60,
    .alcance = 8,
    .intervalo = 200,
    .duracao = 200,
    .nome = "SHORT SWORD"
};
aa[2] = (struct Arma){
    .dano = 150,
    .alcance = 8,
    .intervalo = 500,
    .duracao = 200,
    .nome = "SLEDGEHAMMER"
};
aa[3] = (struct Arma){
    .dano = 40,
    .alcance = 20,
    .intervalo = 350,
    .duracao = 200,
    .nome = "STAFF"
};

}

void drawnitens(const struct Item ii[], int quant,
                int salaAtual, uint32_t pixels[]){
for(int i = 0; i < quant; i++){
    if(ii[i].tipo == 0 && ii[i].sala == salaAtual && ii[i].ativo == 1){
        drawnretan(ii[i].x,ii[i].y,16,16,0xffffff,pixels);
    }else if(ii[i].tipo == 1 && ii[i].sala == salaAtual && ii[i].ativo == 1){
        drawnretan(ii[i].x + 6, ii[i].y, 4,16,0xffffff,pixels);
        drawnretan(ii[i].x, ii[i].y + 6, 16,4,0xffffff,pixels);
    }
}
                }
void coletaritem(struct Item ii[], struct Entidade ee[], int quant,int trocar){
    int temp;
for(int i = 0; i < quant; i++){
    if (ii[i].ativo == 0 || ii[i].sala != ee[0].sala) {
    continue;
}
    if(ee[0].x < ii[i].x + 16  
        && ee[0].x + 32  > ii[i].x 
        && ee[0].y < ii[i].y + 16
         && ee[0].y + 32  > ii[i].y){
            if(ii[i].tipo == 1){
    if (ee[0].vida + ii[i].valor > ee[0].vidaMax) {
        ee[0].vida = ee[0].vidaMax;
    } else {
        ee[0].vida += ii[i].valor;
    }

    ii[i].ativo = 0;
            } else if (ii[i].tipo == 0 && trocar){
                temp = ii[i].valor;
                ii[i].valor = ee[0].arma;
                ee[0].arma = temp;
            }
         }
}



}

void inititens(struct Item ii[]){
ii[0] = (struct Item){
    .x = 250,
    .y = 250,
    .sala = 2,
    .tipo = 0,
    .valor = 1,
    .ativo = 1,
};
ii[1] = (struct Item){
    .x = 250,
    .y = 250,
    .sala = 4,
    .tipo = 0,
    .valor = 2,
    .ativo = 1,
};
ii[2] = (struct Item){
    .x = 250,
    .y = 250,
    .sala = 5,
    .tipo = 0,
    .valor = 3,
    .ativo = 1,
};
ii[3] = (struct Item){
    .x = 250,
    .y = 250,
    .sala = 3,
    .tipo = 1,
    .valor = 100,
    .ativo = 1,
};
ii[4] = (struct Item){
    .x = 200,
    .y = 250,
    .sala = 7,
    .tipo = 1,
    .valor = 200,
    .ativo = 1,
};
ii[5] = (struct Item){
    .x = 300,
    .y = 250,
    .sala = 7,
    .tipo = 1,
    .valor = 200,
    .ativo = 1,
};

}

void inittilearea(
    uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH],
    int z, int x, int y,
    int largura, int altura, uint8_t tipo
){

        for (int j = y; j < altura + y; j++) {
        for (int i = x; i < largura + x; i++) {
            if(i > 0 && i < MAP_WIDTH && j > 0 && j < MAP_HEIGHT && z >= 0 && z < NUM_SALAS  && sala[z][j][i] == 0){
             sala[z][j][i] = tipo;   
            }
            
        }
    }

}

void initdecoracao(uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH]) {

    inittilearea(sala, 0, 8, 1, 1, 8, 1);
    inittilearea(sala, 0, 10, 1, 1, 1, 15);
    inittilearea(sala, 0, 12, 1, 1, 1, 15);
    inittilearea(sala, 0, 14, 1, 1, 1, 15);
    inittilearea(sala, 0, 16, 1, 1, 1, 15);
    inittilearea(sala, 0, 18, 1, 1, 1, 15);
    inittilearea(sala, 0, 19, 1, 1, 8, 1);
    inittilearea(sala, 0, 21, 1, 1, 1, 15);
    inittilearea(sala, 0, 23, 1, 1, 1, 15);
    inittilearea(sala, 0, 25, 1, 1, 1, 15);
    inittilearea(sala, 0, 27, 1, 1, 1, 15);
    inittilearea(sala, 0, 29, 1, 1, 1, 15);
    inittilearea(sala, 0, 30, 3, 1, 1, 15);
    inittilearea(sala, 0, 30, 5, 1, 1, 15);
    inittilearea(sala, 0, 30, 7, 1, 1, 15);
    inittilearea(sala, 0, 30, 9, 1, 1, 15);
    inittilearea(sala, 0, 5, 11, 26, 1, 12);
    inittilearea(sala, 0, 5, 19, 6, 1, 12);
    inittilearea(sala, 0, 11, 19, 20, 2, 1);
    inittilearea(sala, 0, 5, 20, 6, 1, 1);
    inittilearea(sala, 0, 24, 21, 1, 4, 1);
    inittilearea(sala, 0, 18, 23, 1, 5, 1);
    inittilearea(sala, 0, 24, 27, 1, 4, 1);
    inittilearea(sala, 1, 5, 1, 1, 8, 1);
    inittilearea(sala, 1, 26, 4, 1, 5, 1);
    inittilearea(sala, 1, 4, 8, 1, 1, 1);
    inittilearea(sala, 1, 13, 8, 2, 1, 1);
    inittilearea(sala, 1, 18, 8, 8, 1, 1);
    inittilearea(sala, 1, 13, 9, 1, 9, 1);
    inittilearea(sala, 1, 20, 9, 1, 5, 1);
    inittilearea(sala, 1, 30, 11, 1, 1, 15);
    inittilearea(sala, 1, 14, 17, 3, 1, 1);
    inittilearea(sala, 1, 19, 17, 3, 1, 1);
    inittilearea(sala, 1, 21, 18, 1, 7, 1);
    inittilearea(sala, 1, 30, 19, 1, 1, 15);
    inittilearea(sala, 1, 4, 24, 17, 1, 1);
    inittilearea(sala, 2, 15, 1, 1, 7, 1);
    inittilearea(sala, 2, 16, 7, 3, 1, 1);
    inittilearea(sala, 2, 22, 7, 9, 1, 1);
    inittilearea(sala, 2, 30, 11, 1, 1, 15);
    inittilearea(sala, 2, 30, 19, 1, 1, 15);
    inittilearea(sala, 2, 17, 21, 5, 1, 1);
    inittilearea(sala, 2, 26, 21, 5, 1, 1);
    inittilearea(sala, 2, 17, 22, 1, 6, 1);
    inittilearea(sala, 2, 1, 24, 4, 1, 1);
    inittilearea(sala, 2, 8, 24, 9, 1, 1);
    inittilearea(sala, 2, 17, 30, 1, 1, 1);
  inittilearea(sala, 3, 13, 6, 1, 6, 1);
    inittilearea(sala, 3, 18, 6, 1, 6, 1);
    inittilearea(sala, 3, 11, 11, 2, 1, 1);
    inittilearea(sala, 3, 19, 11, 2, 1, 1);
    inittilearea(sala, 3, 11, 12, 1, 2, 1);
    inittilearea(sala, 3, 20, 12, 1, 2, 1);
    inittilearea(sala, 3, 7, 13, 4, 1, 1);
    inittilearea(sala, 3, 21, 13, 4, 1, 1);
    inittilearea(sala, 3, 7, 18, 5, 1, 1);
    inittilearea(sala, 3, 20, 18, 5, 1, 1);
    inittilearea(sala, 3, 11, 19, 1, 2, 1);
    inittilearea(sala, 3, 20, 19, 1, 2, 1);
    inittilearea(sala, 3, 12, 20, 2, 1, 1);
    inittilearea(sala, 3, 18, 20, 2, 1, 1);
    inittilearea(sala, 3, 13, 21, 1, 4, 1);
    inittilearea(sala, 3, 18, 21, 1, 4, 1);
    inittilearea(sala, 4, 28, 1, 1, 3, 1);
    inittilearea(sala, 4, 19, 3, 8, 1, 1);
    inittilearea(sala, 4, 28, 7, 1, 4, 1);
    inittilearea(sala, 4, 24, 10, 4, 1, 1);
    inittilearea(sala, 4, 29, 10, 2, 1, 1);
    inittilearea(sala, 4, 1, 11, 7, 1, 1);
    inittilearea(sala, 4, 24, 11, 1, 8, 1);
    inittilearea(sala, 4, 7, 12, 1, 7, 1);
    inittilearea(sala, 4, 13, 14, 8, 1, 1);
    inittilearea(sala, 4, 13, 15, 1, 10, 1);
    inittilearea(sala, 4, 26, 21, 5, 1, 12);
    inittilearea(sala, 4, 5, 24, 8, 1, 1);
    inittilearea(sala, 4, 14, 24, 17, 1, 1);
 inittilearea(sala, 4, 5, 27, 1, 4, 1);
    inittilearea(sala, 5, 11, 1, 1, 12, 1);
    inittilearea(sala, 5, 22, 1, 4, 4, 1);
    inittilearea(sala, 5, 1, 7, 8, 1, 1);
    inittilearea(sala, 5, 7, 11, 1, 9, 1);
    inittilearea(sala, 5, 24, 11, 7, 1, 12);
    inittilearea(sala, 5, 14, 14, 7, 1, 1);
    inittilearea(sala, 5, 14, 15, 1, 7, 1);
    inittilearea(sala, 5, 20, 15, 1, 12, 1);
    inittilearea(sala, 5, 1, 19, 6, 1, 1);
    inittilearea(sala, 5, 24, 19, 7, 1, 12);
    inittilearea(sala, 5, 1, 23, 10, 8, 1);
    inittilearea(sala, 5, 26, 23, 5, 8, 1);
    inittilearea(sala, 5, 14, 24, 1, 7, 1);

    inittilearea(sala, 6, 25, 1, 1, 12, 1);
    inittilearea(sala, 6, 1, 7, 7, 1, 1);
    inittilearea(sala, 6, 15, 8, 1, 17, 1);
    inittilearea(sala, 6, 10, 15, 5, 1, 1);
    inittilearea(sala, 6, 16, 15, 5, 1, 1);
    inittilearea(sala, 6, 1, 19, 8, 1, 1);
    inittilearea(sala, 6, 20, 19, 11, 1, 1);
    inittilearea(sala, 7, 1, 1, 30, 1, 12);
    inittilearea(sala, 7, 1, 9, 1, 1, 15);

    inittilearea(sala, 7, 1, 11, 1, 1, 15);
    inittilearea(sala, 7, 1, 19, 1, 1, 15);
    inittilearea(sala, 7, 1, 21, 1, 1, 15);
    inittilearea(sala, 7, 1, 30, 30, 1, 12);

    inittilearea(sala, 8, 1, 1, 11, 1, 12);
    inittilearea(sala, 8, 19, 1, 12, 1, 12);
    inittilearea(sala, 8, 3, 2, 1, 1, 15);
    inittilearea(sala, 8, 5, 2, 1, 1, 15);
    inittilearea(sala, 8, 7, 2, 1, 1, 15);
    inittilearea(sala, 8, 9, 2, 1, 1, 15);
    inittilearea(sala, 8, 11, 2, 1, 1, 15);
    inittilearea(sala, 8, 20, 2, 1, 1, 15);
    inittilearea(sala, 8, 22, 2, 1, 1, 15);
    inittilearea(sala, 8, 24, 2, 1, 1, 15);
    inittilearea(sala, 8, 26, 2, 1, 1, 15);
    inittilearea(sala, 8, 28, 2, 1, 1, 15);
    inittilearea(sala, 9, 1, 1, 1, 30, 12);
    inittilearea(sala, 9, 3, 1, 1, 30, 12);
    inittilearea(sala, 9, 5, 1, 1, 30, 12);
    inittilearea(sala, 9, 25, 1, 1, 30, 12);
    inittilearea(sala, 9, 28, 1, 1, 30, 12);
    inittilearea(sala, 9, 30, 1, 1, 30, 12);

}



              //main----------------------------------
    int main() {
    uint32_t pixels[WIDTH * HEIGHT] = {0};

int proxima,tx,ty,trocar;
uint8_t estado = 0;
uint8_t sala[NUM_SALAS][MAP_HEIGHT][MAP_WIDTH];

const char text[7][40] = {
    "HEALTH",
    "COOLDOWN",
    "YOU",
 "DIED",
 "PRESS R TO RESTART",
 "YOU WON",
 "THE THRONE IS YOURS"
};

    struct fenster Janela = {
        .title = "1Mb",
        .width = WIDTH,
        .height = HEIGHT,
        .buf = pixels
    };



struct Entidade ee[NUM_ENTIDADES];
initentidades(ee);

uint8_t sprite[5][32][32] = {
    JOGADOR,
    CAVALEIRO,
    SPRITE_SENTINELA,
    SPRITE_MONGE,
    SPRITE_REI
};

uint8_t papa[64][64] = SPRITE_PAPA;
static const uint8_t tiles[5][16][16] = {
    TILE_MURO,
    PILAR,
    ESTATUA
};


static const char *const nomesSalas[NUM_SALAS] = {
    "CASTLE ENTRANCE",
    "GREAT CORRIDOR",
    "BARRACKS",
    "MONASTERY",
    "ARMORY",
    "CHAPEL",
    "COURTYARD",
    "SANCTUARY",
    "CATHEDRAL",
    "THRONE ROOM"
};

struct Arma aa[NUM_ARMAS];
struct Item ii[NUM_ITENS];
initarmas(aa);
inititens(ii);

int eAnterior = 0;
int64_t inicioIntro = 0;
int escAnterior = 0;

initmapa(sala);
initdecoracao(sala);
    fenster_open(&Janela);


int64_t entradaSala = 0;

    while (fenster_loop(&Janela) == 0) { //jogo rodando
        int escPressionado = Janela.keys[27] && !escAnterior;
        if(estado == 0){
            drawnmenu(fonte,pixels);

if (Janela.keys['\n'] == 1){
 inicioIntro = fenster_time();
    estado = 4;

}
if (Janela.keys['H'] == 1){
 estado = 5;
}
if (escPressionado){
 break;
}

        }
     else if(estado == 4){
    drawnintro(fonte,pixels,inicioIntro);
    if (Janela.keys[' '] == 1){
 estado = 1;
}
}
else if(estado == 5){
drawninstructions(fonte,pixels);

 if (escPressionado){
 estado = 0;

}
}
        else if(estado == 1){



                    fulltela(0x0000, pixels);
drawnroom(ee[0].sala,sala,pixels,tiles);
drawnentidades(ee, NUM_ENTIDADES, pixels, sprite, papa);
drawnbar(20, 40, ee[0].vida,ee[0].vidaMax,
              160, 16, pixels);
              drawntext(20,20,fonte,text[0],pixels,1);
 drawnbar(20, 80,
         fenster_time() - ee[0].ultimoAtaque,
         aa[ee[0].arma].intervalo,
        160, 16, pixels);
         drawntext(20,60,fonte,text[1],pixels,1);
drawnitens(ii, NUM_ITENS, ee[0].sala, pixels);
drawntext(20, 100, fonte, aa[ee[0].arma].nome, pixels,1);


if (Janela.keys['W'] == 1){
   ee[0].y -= (
    canmove(ee[0].x, ee[0].y - 1, ee[0].sala, sala,ee[0].tamanho)
    &&
    canmoveentidade(0, ee, NUM_ENTIDADES, ee[0].x, ee[0].y - 1)
);
}
if (Janela.keys['A'] == 1){
ee[0].x -= (
    canmove(ee[0].x - 1, ee[0].y, ee[0].sala, sala,ee[0].tamanho)
    &&
    canmoveentidade(0, ee, NUM_ENTIDADES, ee[0].x - 1, ee[0].y)
);
}
if (Janela.keys['S'] == 1){
ee[0].y += (
    canmove(ee[0].x, ee[0].y + 1, ee[0].sala, sala,ee[0].tamanho)
    &&
    canmoveentidade(0, ee, NUM_ENTIDADES, ee[0].x, ee[0].y + 1)
);
}
if (Janela.keys['D'] == 1){
ee[0].x += (
    canmove(ee[0].x + 1, ee[0].y, ee[0].sala, sala,ee[0].tamanho)
    &&
    canmoveentidade(0, ee, NUM_ENTIDADES, ee[0].x + 1, ee[0].y)
);
}
if (Janela.keys[' '] == 1){
attack(aa,ee,0,NUM_ENTIDADES);
drawnattack(ee,aa,0,pixels);
} 

trocar = Janela.keys['E'] && !eAnterior;

coletaritem(ii, ee, NUM_ITENS, trocar);

eAnterior = Janela.keys['E'];

moveenemy(ee,NUM_ENTIDADES ,ee[0].sala,sala,aa,pixels);

tx = (ee[0].x + 16) / TILE_SIZE;
ty = (ee[0].y + 16) / TILE_SIZE;

proxima = proxsala(ee[0].x, ee[0].y, ee[0].sala, sala);


if (proxima != ee[0].sala &&
    salalimpa(ee, NUM_ENTIDADES)) {

    ee[0].sala = proxima;
    reposicionar(ee, tx, ty);
    entradaSala = fenster_time();

   
}
    if(fenster_time() - entradaSala < 3000){
         drawncentertext(HEIGHT / 2, fonte, nomesSalas[ee[0].sala], pixels, 4);
    }
if (ee[0].vida <= 0) {
    estado = 2;
}

} else if (estado == 2) {
    fulltela(0x000000, pixels);
    drawntext(200, 200, fonte, text[2], pixels,1);
    drawntext(200, 220, fonte, text[3], pixels,1);
    drawntext(200,260,fonte,text[4],pixels,2);
    if (Janela.keys['R'] == 1){
initentidades(ee);
inititens(ii);
estado = 1;

}
}

if (ee[6].vida <= 0) {
    estado = 3;
        fulltela(0x000000, pixels);
    drawntext(200, 200, fonte, text[5], pixels,1);
    drawntext(200, 220, fonte, text[6], pixels,1);
    drawntext(200,260,fonte,text[4],pixels,2);
    if (Janela.keys['R'] == 1){
initentidades(ee);
inititens(ii);
estado = 1;

}
}
fenster_sleep(16);

escAnterior = Janela.keys[27];
    }
    
    fenster_close(&Janela);

    return 0;
}