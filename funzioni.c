#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include "tinyexpr.h"
#include "raylib.h"


int main() {
    char func[50];
    int range, error, dim, px, py, pxPrec, pyPrec;
    double x, y;
    bool precValido;

    printf("Inserisci la tua funzione: f(x)= ");
    scanf("%s",func);
    printf("Inserisci le unità da rappresentare: ");
    scanf("%d",&range);

    InitWindow(1400,1400,"prova");
    dim = GetScreenHeight();

    te_variable vars[] ={{"x",&x}};
    te_expr *expr = te_compile(func, vars, 1 , &error);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawLineEx((Vector2){0, dim/2}, (Vector2){dim, dim/2}, 3.0f, BLACK);
        DrawLineEx((Vector2){dim/2, 0}, (Vector2){dim/2, dim}, 3.0f, BLACK); 

        x = -range/2.0;
        for (float k=-range/2;k<=range/2;k++) {
            int pixel = (k + range/2.0) / range * 1400;
            if (k!=0) {
                DrawLine(0,pixel,1400,pixel,BLUE);
                DrawLine(pixel,0,pixel,1400,BLUE);
            }
        }
        for (int k=0; k<=1400; k++) {
            
            y = te_eval(expr);
            
            px = (x + range/2.0) / range * 1400;
            py = 1400 - (y + range/2.0) / range * 1400;
            if (k>0 && !isnan(y) && !isinf(y) && precValido) {
                DrawLineEx((Vector2){px,py},(Vector2){pxPrec,pyPrec},3.0f,RED);
            }
            pxPrec = px;
            pyPrec = py;
            precValido = !isnan(y) && !isinf(y);
            x += range*(1.0/1400);
        }
        EndDrawing();
        
        if (GetMouseWheelMove()>0) {
            range -= 1;
        } else if (GetMouseWheelMove()<0) {
            range += 1;
        }
    
    }
    te_free(expr);
    CloseWindow();
    return 0;
}