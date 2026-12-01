#include "blocks.h"
#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"


void drawBox(int x, int y, int color) {
  DrawRectangle(x, y, BLOCK_SIZE, BLOCK_SIZE, GetColor(color));
}

void drawBoard() {
  int n = 0;
  for (int x = 0; x < 8; x++) {
    for (int y = 0; y < 8; y++) {
      int c;
      
      if (n % 2 == 0) {
        c = BL_COLOR;
        n = 1;
      } else {
        c = WH_COLOR;
        n = 0;
      }

      drawBox(x * BLOCK_SIZE, y * BLOCK_SIZE, c);
    }
    n += 1;
  }
}

// TODO: Improve the way you try to load textures
PieceType createPieceType(Piece p, int color) {
  Texture2D texture;

  char *filenames[] = {"king", "queen", "rook", "knight", "bishop", "pawn"};
  char *filename = (char*) malloc(64 * sizeof(char));
  sprintf(filename, "assets/sprites/%s_%d.png", filenames[p], color);
  
  texture = LoadTexture(filename);

  free(filename);

  PieceType pt = {
    p, 
    color,
    texture,
  };
  return pt;
}
void createPieceSet(PieceType *p) {
  for (int y = 0; y < 2; y++) {
    for (int x = 0; x < 6; x++) {
      p[x + (y * 6)] = createPieceType(x, y);
    }
  }
  
  printf("Bye\n");
}

void drawPiece(int x, int y, PieceType *p) {
  Vector2 pos = {x, y};
  DrawTextureEx(p->texture, pos, 0, (float) BLOCK_SIZE / p->texture.height, WHITE);
  // DrawTexture(p->texture, x, y, WHITE);
};
