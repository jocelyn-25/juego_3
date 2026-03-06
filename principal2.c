#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#define ANCHO 10
#define ALTO 20

typedef enum{
    MENU,
    JUGANDO,
    PAUSA,
    INSTRUCCIONES,
    SALIR
}Estado;

typedef struct{
    int x;
    int y;
    int choques;
    char ultimaTecla;
}Jugador;

char mapa[ALTO][ANCHO]={
{'#','#','#','#','#','#','#','#','#','#'},
{'#',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'#',' ','#','#','#',' ','#','#',' ','#'},
{'#',' ',' ',' ','#',' ',' ',' ',' ','#'},
{'#','#','#',' ','#','#','#',' ','#','#'},
{'#',' ',' ',' ',' ',' ','#',' ',' ','#'},
{'#',' ','#','#','#',' ','#','#',' ','#'},
{'#',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'#',' ',' ','#','#','#',' ','#',' ','#'},
{'#','#','#','#','#','#','#','#','#','#'},

{'#','#','#','#','#','#','#','#','#','#'},
{'#',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'#',' ','#','#','#',' ','#','#',' ','#'},
{'#',' ',' ',' ','#',' ',' ',' ',' ','#'},
{'#','#','#',' ','#','#','#',' ','#','#'},
{'#',' ',' ',' ',' ',' ','#',' ',' ','#'},
{'#',' ','#','#','#',' ','#','#',' ','#'},
{'#',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'#',' ',' ','#','#','#',' ','#',' ','#'},
{'#','#','#','#','#','#','#','#','#','#'}
};

void limpiar(){
    system("cls");
}

void mostrar_menu(){
    limpiar();
    printf("==== MENU PRINCIPAL ====\n");
    printf("1. Iniciar juego\n");
    printf("2. Ver instrucciones\n");
    printf("3. Salir\n");
}

void mostrar_instrucciones(){
    limpiar();
    printf("==== INSTRUCCIONES ====\n");
    printf("W = Arriba\n");
    printf("S = Abajo\n");
    printf("A = Izquierda\n");
    printf("D = Derecha\n");
    printf("P = Pausa\n");
    printf("Q = Salir al menu\n\n");
    printf("Evita chocar con paredes (#)\n");
    printf("Presiona cualquier tecla...\n");
    getch();
}

void inicializar_jugador(Jugador *j){
    j->x=1;
    j->y=1;
    j->choques=0;
    j->ultimaTecla='-';
}

void dibujar(Jugador j){

    limpiar();

    for(int i=0;i<ALTO;i++){
        for(int k=0;k<ANCHO;k++){

            if(i==j.y && k==j.x)
                printf("P");
            else
                printf("%c",mapa[i][k]);
        }
        printf("\n");
    }

    printf("\n===== HUD =====\n");
    printf("Posicion X:%d Y:%d\n",j.x,j.y);
    printf("Ultima tecla: %c\n",j.ultimaTecla);
    printf("Choques: %d\n",j.choques);
}

void mover(Jugador *j,int dx,int dy){

    int nx=j->x+dx;
    int ny=j->y+dy;

    if(mapa[ny][nx]=='#'){

        j->choques++;

        printf("\nChoque contra pared!\n");
        getch();

        if(j->choques>=5){
            printf("\nPerdiste por demasiados choques\n");
            printf("Reiniciando partida...\n");
            getch();
            inicializar_jugador(j);
        }

        return;
    }

    j->x=nx;
    j->y=ny;
}

int confirmar(){

    printf("\nSeguro que deseas salir? (s/n)\n");

    char t=getch();

    if(t=='s' || t=='S')
        return 1;

    return 0;
}

int main(){

    Estado estado=MENU;
    Jugador jugador;

    while(estado!=SALIR){

        if(estado==MENU){

            mostrar_menu();

            char op=getch();

            if(op=='1'){
                inicializar_jugador(&jugador);
                estado=JUGANDO;
            }

            else if(op=='2'){
                estado=INSTRUCCIONES;
            }

            else if(op=='3'){
                estado=SALIR;
            }
        }

        else if(estado==INSTRUCCIONES){
            mostrar_instrucciones();
            estado=MENU;
        }

        else if(estado==JUGANDO){

            dibujar(jugador);

            char tecla=getch();
            jugador.ultimaTecla=tecla;

            if(tecla=='w')
                mover(&jugador,0,-1);

            else if(tecla=='s')
                mover(&jugador,0,1);

            else if(tecla=='a')
                mover(&jugador,-1,0);

            else if(tecla=='d')
                mover(&jugador,1,0);

            else if(tecla=='p')
                estado=PAUSA;

            else if(tecla=='q'){
                if(confirmar())
                    estado=MENU;
            }

            else{
                printf("\nComando no valido\n");
                getch();
            }
        }

        else if(estado==PAUSA){

            limpiar();

            printf("=== JUEGO EN PAUSA ===\n");
            printf("C = Continuar\n");
            printf("M = Menu\n");

            char t=getch();

            if(t=='c')
                estado=JUGANDO;

            else if(t=='m'){
                if(confirmar())
                    estado=MENU;
            }
        }
    }

    printf("\nGracias por jugar\n");

    return 0;
}