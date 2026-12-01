#include <stdio.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#define width 80
#define height 44 
float A, B, C; 
const float cubeWidth = 40;
float zBuffer[width * height];
char buffer[width * height];
int backgroundASCIICode = ' ';
int distanceFromCam = 100;
float K1 = 40; // cooficient de profondeur
float x, y, z;
float ooz; // one over z
int xp, yp; // y prime; x prime
int idx; // indice de la cellule dans le tableau




// calcul de x
float calculateX(float i, float j, float k){
    return j * sin(A) * sin(B) * cos(C) - k * cos(A) * sin(B) * cos(C) + j * cos(A) * sin(C) + k * sin(A) * sin(C) + j * cos (B) * cos(C);
}

// y
float calculateY(float i, float j, float k){
    return j * cos(A) * cos(C) + k * sin(A) * cos(C) - j * sin(A) * sin(B) * sin(C) + k * cos(A) * sin(B) * sin(C) - i * cos(B) * sin(C);
} 

// z
float calculateZ(float i, float j, float k){
    return k * cos(A) * cos(B) - j * sin(A) * cos(B) + i * sin(B);
}



// on calcule tous les points
void calculateallpoints(float i, float j, float k, char ch){
    // calculs de x, y, z
    x = calculateX(i, j, k);
    y = calculateY(i, j, k);
    z = calculateZ(i, j, k) + distanceFromCam;

    // calculs pour 2D écran
    ooz = 1 / z; // distance jusqu'au cube
    xp = (int)(width / 2 + K1 * ooz * x * 2);
    yp = (int)(height / 2 + K1 * ooz * y);
    idx = xp + yp * width;
    if (xp >= 0 && xp < width && yp >= 0 && yp < height)
    {
        if (ooz > zBuffer[idx])
        {
            zBuffer[idx] = ooz;
            buffer[idx] = ch;
        }
    }
}

int main() {
    printf("\x1b[2J");

    while (1){
        // nettoyage du tableau
        memset(buffer, backgroundASCIICode, width * height);
        memset(zBuffer, 0, sizeof(zBuffer));


        for (float i = -cubeWidth / 2; i < cubeWidth / 2; i += 0.15){
            for (float j = -cubeWidth / 2; j < cubeWidth / 2; j += 0.15){
                // on calcule tous les points
                calculateallpoints(i, j, -cubeWidth / 2, '@');
                calculateallpoints(cubeWidth / 2, j, i, '$'); 
                calculateallpoints(-cubeWidth / 2, j, -i, '~');
                calculateallpoints(-i, j, cubeWidth / 2, '#');
                calculateallpoints(i, -cubeWidth / 2, -j, ';');
                calculateallpoints(i, cubeWidth / 2, j, '+');
            }
        }
        printf("\x1b[H");
        for (int k = 0; k < width * height; k++){
            putchar((k + 1) % width ? buffer[k] : '\n'); 
        }
        A += 0.05;
        B += 0.05;
        C += 0.01;
        Sleep(0.1);
    }
    return 0;
}