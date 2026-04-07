#include <stdio.h>
#include <math.h>
#include "tinyexpr.h"
#include "raylib.h"

typedef struct {
    double x;
    double y;
} Punto;

void calcolo(double *x, double *y, char *func, int *error) {
    te_variable vars[] ={{"x",x}};
    te_expr *expr = te_compile(func, vars, 1 ,error);
    *y = te_eval(expr);
    te_free(expr);
}

void rendering(Punto punti[], int range) {
    //int lar = GetScreenWidth();
    int alt = GetScreenHeight();
    int px,py,pxPrec,pyPrec;
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawLineEx((Vector2){0, alt/2}, (Vector2){alt, alt/2}, 3.0f, BLACK);
        DrawLineEx((Vector2){alt/2, 0}, (Vector2){alt/2, alt}, 3.0f, BLACK); 
        for (float k=-range/2;k<=range/2;k++) {
            int pixel = (k + range/2.0) / range * 1400;
            DrawLine(0,pixel,1400,pixel,BLUE);
            DrawLine(pixel,0,pixel,1400,BLUE);
        }
        for (int k=1;k<=1400;k++) {
            px = (punti[k].x + range/2.0) / range * 1400;
            py = 1400 - (punti[k].y + range/2.0) / range * 1400;
            pxPrec = (punti[k-1].x + range/2.0) / range * 1400;
            pyPrec = 1400 - (punti[k-1].y + range/2.0) / range * 1400;
            if (!isnan(punti[k].y) && !isinf(punti[k].y) && !isnan(punti[k-1].y) && !isinf(punti[k-1].y)) {
                DrawLineEx((Vector2){px,py},(Vector2){pxPrec,pyPrec},3.0f,RED);
            }
        }
        EndDrawing();
    }
}

int main() {
    char func[50];
    int range, error;
    double x, y;

    printf("Inserisci la tua funzione: f(x)= ");
    scanf("%s",func);
    printf("Inserisci le unità da rappresentare: ");
    scanf("%d",&range);

    InitWindow(1400,1400,"prova");

    Punto punti[1401];

    x = -range/2.0;
    for (int k=0; k<=1400; k++) {
        calcolo(&x,&y,func,&error);
        punti[k].x = x;
        punti[k].y = y;
        //printf("(%lf , %lf)\n",x,y);
        x += range*(1.0/1400);
    }

    rendering(punti, range);

    CloseWindow();
    return 0;
}