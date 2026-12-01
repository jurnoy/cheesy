#include <stdlib.h>
#include <raylib.h>
#include "src/blocks.h"
#include "src/board.h"
#include "src/control.h"

#define WIDTH 800
#define HEIGHT 800

int BLOCK_SIZE = 800 / 8;

int main() {
  InitWindow(WIDTH, HEIGHT, "hello world!");
  PieceType *p = malloc(sizeof(PieceType) * 12);
  createPieceSet(p);
  Board bb = fentoBB("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR");
  makeMove(&bb, Pawn, 52, 36, 0);
  makeMove(&bb, Pawn, 12, 28, 1);

  while(!WindowShouldClose()) {
    BeginDrawing();

    ClearBackground(RAYWHITE);
    drawBoard();
    drawPieces(&bb, p);

    EndDrawing();
  }

  return 0;
}
