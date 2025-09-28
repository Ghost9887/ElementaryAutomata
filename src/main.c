#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SCREEN_WIDTH 1210 
#define SCREEN_HEIGHT 800

#define SIZE 5
#define AMOUNT (SCREEN_WIDTH / SIZE)

const float updateTime = 0.1f;
float updateTimer = 0.0f;

int ruleSet[8] = {0,0,0,1,1,1,1,0}; //30

void initCells(int *cells);
void drawCells(int *cells, int y);
void newState(int *cells);
int newValue(int left, int middle, int right);

int main(){
  
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Elementary Automata");
  SetTargetFPS(60);

  int *cells = malloc(sizeof(int) * AMOUNT);
  initCells(cells);
  int y = 1;

  while(!WindowShouldClose()){
    BeginDrawing();
  
      updateTimer += GetFrameTime();
      if(updateTimer >= updateTime && y < SCREEN_HEIGHT){
        drawCells(cells, y);
        newState(cells);
        updateTimer = 0.0f;
        y++;
      }

    EndDrawing();
  }

  CloseWindow();

  return 0;
}

void initCells(int *cells){
  for(int i = 0; i < AMOUNT; i++) cells[i] = 0;
  cells[AMOUNT / 2] = 1;
}


void drawCells(int *cells, int y){
  for(int i = 0; i < AMOUNT; i++){
    DrawRectangle(i * SIZE, y * SIZE, SIZE, SIZE, (cells[i] > 0) ? BLACK : WHITE);
  }
}

void newState(int *cells){
  int *new = malloc(sizeof(int) * AMOUNT);
  new[0] = 0;
  new[AMOUNT - 1] = 0;
  for(int i = 1; i < AMOUNT - 1; i++){
    int right = cells[i + 1];
    int left = cells[i - 1];
    int middle = cells[i];
    new[i] = newValue(left, middle, right);
  }
  memcpy(cells, new, sizeof(int) * AMOUNT);
  free(new);
}

int newValue(int left, int middle, int right){
  int index = (left << 2) | (middle << 1) | right; //bitshift this bad boy
  return ruleSet[7 - index];
}

