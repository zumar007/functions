#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <raylib.h>
#include "tinyexpr.h"


int main() {
    char func[50];
    int range, dim, px, py, pxLast, pyLast;
    int error = 0;
    double x, y, offsetMatX, offsetMatY;
    double offsetX = 0.0, offsetY = 0.0;
    bool lastValid;

    printf("Insert your function: f(x)= ");
    scanf("%s",func);
    printf("Insert number of units represented: ");
    scanf("%d",&range);

    InitWindow(1400,1400,"Functions");
    dim = GetScreenHeight();

    te_variable vars[] ={{"x",&x}};
    te_expr *expr = te_compile(func, vars, 1 , &error);

    if (error != 0) {
    printf("Error in the function at the character: %d\n", error);
    CloseWindow();
    return 1;
    }      

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawLineEx((Vector2){0, dim/2+offsetY}, (Vector2){dim, dim/2+offsetY}, 3.0f, BLACK);
        DrawLineEx((Vector2){dim/2+offsetX, 0}, (Vector2){dim/2+offsetX, dim}, 3.0f, BLACK); 

        offsetMatX = offsetX / 1400.0 * range;
        //offsetMatY = offsetY / 1400.0 * range;
        x = -range/2.0 - offsetMatX;
        for (float k=-1000*range/2;k<=1000*range/2;k++) {
            int pixel = (k + range/2.0) / range * 1400;
            DrawLine(0,pixel+offsetY,1400,pixel+offsetY,BLUE);
            DrawLine(pixel+offsetX,0,pixel+offsetX,1400,BLUE);
        }
        for (int k=0; k<=1400; k++) {
            y = te_eval(expr);
            
            px = (x + range/2.0) / range * 1400 + offsetX;
            py = 1400 - (y + range/2.0) / range * 1400 + offsetY;
            if (k>0 && !isnan(y) && !isinf(y) && lastValid && abs(py - pyLast) < 1400) {
                DrawLineEx((Vector2){px,py},(Vector2){pxLast,pyLast},3.0f,RED);
            }
            pxLast = px;
            pyLast = py;
            lastValid = !isnan(y) && !isinf(y);

            x += range*(1.0/1400);
        }
        EndDrawing();
        
        if (GetMouseWheelMove()>0) {
            range -= 1;
        } else if (GetMouseWheelMove()<0) {
            range += 1;
        } 
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            offsetX += GetMouseDelta().x;
            offsetY += GetMouseDelta().y;
        }
    
    }

    te_free(expr);
    CloseWindow();
    return 0;
}