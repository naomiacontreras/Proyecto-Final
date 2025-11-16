#include <stdio.h>
#define MAX_OYENTES 100
#define N 10 

int leerVotos(int votos[][3]) 
{
    int i = 0;
    int a, b, c;
    printf("Ingresa los votos en orden descendente \n");
    printf("Para terminar escribe -1 como primer numero\n");
    while (i < MAX_OYENTES) 
    {
        printf("Oyente %d: ", i);
        scanf("%d %d %d", &a, &b, &c);
        if (a == -1) 
        {
            break; 
        }
        votos[i][0] = a;
        votos[i][1] = b;
        votos[i][2] = c;
        i++;
    }
    return i;
}
void contarVotos(int votos[][3], int oyentes, int conteo[]) 
{
    int i, j;
    for (i = 0; i < N; i++) 
    {
        conteo[i] = 0;
    }
    for (i = 0; i < oyentes; i++) 
    {
        for (j = 0; j < 3; j++) 
        {
            int c = votos[i][j];
            if (c >= 0 && c < N) 
            {
                conteo[c]++;
            }
        }
    }
}
void top2(int conteo[], int *primera, int *segunda) 
{
    int i;
    *primera = 0;
    for (i = 1; i < N; i++) 
    {
        if (conteo[i] > conteo[*primera]) 
        {
            *primera = i;
        }
    }
    *segunda = (*primera == 0) ? 1 : 0;
    for (i = 0; i < N; i++) 
    {
        if (i != *primera && conteo[i] > conteo[*segunda]) 
        {
            *segunda = i;
        }
    }
}
void puntajeOyentes(int votos[][3], int oyentes, int primera, int segunda, int puntos[]) 
{
    int i, j;
    for (i = 0; i < oyentes; i++) 
    {
        puntos[i] = 0;
        int acierta1 = 0;
        int acierta2 = 0;
        for (j = 0; j < 3; j++) 
        {
            if (votos[i][j] == primera) acierta1 = 1;
            if (votos[i][j] == segunda) acierta2 = 1;
        }
        if (acierta1) puntos[i] += 30;
        if (acierta2) puntos[i] += 20;
        if (acierta1 && acierta2) puntos[i] += 10; 
    }
}

int main() 
{
    int votos[MAX_OYENTES][3];
    int conteo[N];
    int puntos[MAX_OYENTES];
    int oyentes;
    int primera, segunda;
    int i, ganador;
    oyentes = leerVotos(votos);
    contarVotos(votos, oyentes, conteo);
    printf("\nVotos obtenidos por cada canción:\n");
    for (i = 0; i < N; i++) 
    {
        printf("Canción %d: %d votos\n", i, conteo[i]);
    }
    top2(conteo, &primera, &segunda);
    printf("\nCanción más votada: %d\n", primera);
    printf("2da canción más votada: %d\n", segunda);
    puntajeOyentes(votos, oyentes, primera, segunda, puntos);
    printf("\nPuntos obtenidos por cada oyente:\n");
    for (i = 0; i < oyentes; i++) 
    {
        printf("Oyente %d: %d puntos\n", i, puntos[i]);
    }
    ganador = 0;
    for (i = 1; i < oyentes; i++) 
    {
        if (puntos[i] > puntos[ganador]) 
        {
            ganador = i;
        }
    }
    printf("\nGanador: el oyente número %d\n", ganador);

    return 0;
}
