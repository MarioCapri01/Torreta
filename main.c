//Proyecto: Torreta que destruye pac-mans
// PUNTEROS:
/*
    Concepto: Variables que apuntan a direcciones de memoria.
    * -> accede al valor de la variable que estamos apuntando
    & -> obtiene la dirección de memoria de la variable a la que se está apuntando.
        ejemplo:
            int valor = 10;
            int *puntero = &valor;
    malloc -> memory allocator. Reserva espacio en memoria.  -> #include <stdlib.h>
        ejemplo:
            char l = malloc(1);             // -> reserva espacio en memoria para un byte
        o...
            char l = malloc(sizeof(char));  // -> reserva espacio en memoria para un byte
        Importante: controlar errores si usamos malloc
            if(l == NULL) {                 // -> si 'l' se ha salido del espacio asignado
                fprintf(stderr, "Mensaje de error");
                return 1;
            }
            nuestraFuncion(l);
            ...
            nuestraFuncion(char *letter){
                *letter = 'b';              // -> Con esto estamos trabajando con la propia variable que pasamos como argumento, no una copia de la misma
            }
    free -> libera espacio de malloc
        ejemplo:
            free(l);                        // -> no hace falta el asterisco en la variable


*/
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BALAS 500000

typedef struct Bala {
    bool habilitada;
    Vector2 position;       // Posicion de la Bala en pantalla
    Vector2 acceleration;   // Calculo de aceleracion de la bala
} Bala;

#define MAX_MORDISCOS 6

typedef struct Mordiscos1 {
    bool habilitado;
    Vector2 position;       // Posicion de mordiscos en pantalla
    Vector2 acceleration;   // Calculo de aceleracion de mordiscos
} Mordiscos1;

bool sonMultiplos(int numGrande, int numChico){
    int primerNumero = numGrande;
    int segundoNumero = numChico;
    if(primerNumero % segundoNumero == 0){
        printf("%d mod %d = %d\n", primerNumero, segundoNumero, primerNumero % segundoNumero);
    }
    return ((primerNumero) % (primerNumero) < 1);
}

int main(void)
{
    const int screenWidth = 1600;
    const int screenHeight = 900;

    // Vectores colision Bordes
    Vector2 arribaDerecha = (Vector2){(float)screenWidth, 0.0f};
    Vector2 centroDerecha = (Vector2){(float)screenWidth, (float)(screenHeight/2)};
    Vector2 abajoDerecha = (Vector2){(float)screenWidth, (float)screenHeight};
    Vector2 arribaIzquierda = (Vector2){0.0f, 0.0f};
    Vector2 centroIzquierda = (Vector2){0.0f, (float)screenHeight/2};
    Vector2 abajoIzquierda = (Vector2){0.0f, (float)screenHeight};
    Vector2 centroVentana = (Vector2){(float)screenWidth/2, (float)screenHeight/2};
    Rectangle coordenadasPantalla = {0.0f, 0.0f, screenWidth, screenHeight};
    InitWindow(screenWidth, screenHeight, "Torreta");

    // INICIO TORRETA
    Texture2D torreta = LoadTexture("assets/Torreta2.png");

    int frameWidth = torreta.width;
    int frameHeight = torreta.height;

    //Rectángulo de coordenadas para el rectángulo source
    Rectangle destRecTorreta = { screenWidth/2, screenHeight/2, frameWidth/2, frameHeight/2};

    Vector2 vectorCentroPosicionTorreta = (Vector2){ (float)destRecTorreta.width/2, (float)destRecTorreta.height/2 };

    //Definimos el rectángulo que se usará para dibujar
    Rectangle sourceRecTorreta = { 0.0f, 0.0f, (float)frameWidth, (float)frameHeight };


    int rotacion = 0;
    int vRotacion = 2;

    float radioColisionEnemigo = 40.0f;
    //FIN TORRETA

    //INICIO BALA
    Texture2D texturaBala = LoadTexture("assets/bala.png");

    Bala *balas = (Bala *)RL_CALLOC(MAX_BALAS, sizeof(Bala));

    int frameBalaWidth = texturaBala.width;
    int frameBalaHeight = texturaBala.height;
    float escalaBala = 0.2f;
    int contadorBalas = 0;
    float velocidadBala = 5.0f;
    float radioBala = 5.0f;
    //FIN BALA
    Vector2 posicionTorreta = (Vector2){(float) ((screenWidth - (frameBalaWidth * escalaBala))/2), (float) ((screenHeight - (frameBalaHeight * escalaBala))/2)};

    //INICIO MORDISCOS1
    Texture2D texturaMordiscos = LoadTexture("assets/Mordiscos1.png");

    Mordiscos1 *mordiscos = (Mordiscos1 *)RL_CALLOC(MAX_MORDISCOS, sizeof(Mordiscos1));
    int frameMordiscosWidth = texturaMordiscos.width;
    int frameMordiscosHeight = texturaMordiscos.height;
    float velocidadMordiscos = 5.0f;
    double marcaTiempo = 3;
    int indiceMordiscos = 0;
    float radioMordiscos = 5.0f;

    //Direcciones Enemigos
    Vector2 caerDerecha = (Vector2){velocidadMordiscos*cos(15*DEG2RAD), velocidadMordiscos*sin(15*DEG2RAD)};
    printf("Caer Derecha-> x = %.0f; y = %.0f\n", (float)caerDerecha.x, (float)caerDerecha.y);
    printf("Origen -> x = %.0f; y = %.0f\n", (float)coordenadasPantalla.x, (float)coordenadasPantalla.height);
    Vector2 caerIzquierda = (Vector2){velocidadMordiscos*cosf(centroVentana.x*DEG2RAD), velocidadMordiscos*sinf(centroVentana.y*DEG2RAD)};
    Vector2 subirDerecha;// = (Vector2){velocidadMordiscos*cosf(vectorCentroPosicionTorreta.x*DEG2RAD), velocidadMordiscos*sinf(vectorCentroPosicionTorreta.y*DEG2RAD)};
    Vector2 subirIzquierda;// = (Vector2){velocidadMordiscos/cosf(vectorCentroPosicionTorreta.x*DEG2RAD), velocidadMordiscos/sinf(vectorCentroPosicionTorreta.y*DEG2RAD)};

    //FIN MORDISCOS1
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        if(IsKeyDown(KEY_D)) {
                rotacion += vRotacion;
        }
        if(IsKeyDown(KEY_A)) {
                rotacion -= vRotacion;
        }

        // Añadimos una nueva bala si se pulsa la tecla
        if(IsKeyPressed(KEY_SPACE))
        {
                balas[contadorBalas].habilitada = true;
                balas[contadorBalas].position = posicionTorreta;
                // COSENO: ARRIBA Y ABAJO
                // SENO: LOS LADOS
                balas[contadorBalas].acceleration = (Vector2){
                        velocidadBala*cosf(rotacion*DEG2RAD),
                        velocidadBala*sinf(rotacion*DEG2RAD)
                    };
                contadorBalas++;
        }

        // Actualizamos posición de cada bala
        for (int i = 0; i < contadorBalas; i++){
            if(balas[i].habilitada){
                balas[i].position.x += balas[i].acceleration.x;
                balas[i].position.y += balas[i].acceleration.y;

                // Comprobamos si debemo eliminar la bala
                if(balas[i].position.x > screenWidth || balas[i].position.y > screenHeight) balas[i].habilitada = false;
            }
        }

        // Si no se ha alcanzado el numero máximo de enemigos, y hemos llegado a la marca de tiempo (tiempo transcurrido - Marca de tiempo < Casi 0)
        if ((indiceMordiscos < MAX_MORDISCOS) && (fabs(GetTime() - marcaTiempo) < 0.1)){
                printf("HAN PASADO 3 SEGUNDOS\n");
                mordiscos[indiceMordiscos].habilitado = true;
                mordiscos[indiceMordiscos].position = (Vector2){(float)0, (float)0};
                mordiscos[indiceMordiscos].acceleration = caerDerecha;
                indiceMordiscos++;
                //Actualizamos la nueva Marca de tiempo
                marcaTiempo += 3;
        }
        for (int i = 0; i < indiceMordiscos; i++){
            if(mordiscos[i].habilitado){
                mordiscos[i].position.x += mordiscos[i].acceleration.x;
                mordiscos[i].position.y += mordiscos[i].acceleration.y;
                // Comprobamos si debemos eliminar el enemigo
                if(mordiscos[i].position.x > screenWidth || mordiscos[i].position.x < 0 || mordiscos[i].position.y > screenHeight || mordiscos[i].position.y < 0){
                   mordiscos[i].habilitado = false;
                }
                //https://stackoverflow.com/questions/15821123/removing-elements-from-an-array-in-c
                for(int j = 0; j < contadorBalas; j++){
                    //Si la bala golpea a un enemigo, deshabilitamos tanto la bala como al enemigo
                    if ((balas[j].habilitada && mordiscos[i].habilitado) && CheckCollisionCircles(balas[j].position, radioBala, mordiscos[i].position, radioMordiscos)){
                        mordiscos[i].habilitado = false;
                        balas[j].habilitada = false;
                    }
                }
                if(mordiscos[i].habilitado && CheckCollisionCircleRec(mordiscos[i].position, radioColisionEnemigo, destRecTorreta)){
                   mordiscos[i].habilitado = false;
                }
                if(mordiscos[i].habilitado && CheckCollisionCircleLine(mordiscos[i].position, radioMordiscos, arribaDerecha, abajoDerecha)){
                   printf("Colision Borde Derecho\n");
                    mordiscos[i].acceleration = (Vector2){velocidadMordiscos*cos(165*DEG2RAD), velocidadMordiscos*sin(165*DEG2RAD)};;
                }
            }
        }


        //INICIO DIBUJO
        BeginDrawing();

            ClearBackground(RAYWHITE);


            // Dibuja las balas
            for (int i = 0; i < contadorBalas; i++){
                if(balas[i].habilitada) DrawTextureEx(texturaBala, balas[i].position, 0.0f, escalaBala, WHITE);
            }
            //Dibuja una textura a partir de un rectángulo de rectángulo de destino, rectángulo fuente, con rotación y escalado
            //DrawTexturePro(torreta, sourceRecTorreta, destRecTorreta, vectorCentro, rotacion, WHITE);
            DrawTexturePro(torreta, sourceRecTorreta, destRecTorreta, vectorCentroPosicionTorreta, rotacion, WHITE);

            for (int i = 0; i < indiceMordiscos; i++){
                if(mordiscos[i].habilitado) DrawTextureEx(texturaMordiscos, mordiscos[i].position, 0.0f, escalaBala, WHITE);
            }

        //FIN DIBUJO
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
