#ifndef BLOCKS_H
#define BLOCKS_H

#include <raylib.h>

#define BL_COLOR 0xb76d54ff
#define WH_COLOR 0xe0e0e0ff

#define WH_CODE 0
#define BL_CODE 1

extern int BLOCK_SIZE;

void drawBox(int x, int y, int color);
void drawBoard();

typedef enum {
  King,
  Queen,
  Rook,
  Knight,
  Bishop,
  Pawn,
} Piece;

typedef struct {
  Piece p;
  int color;
  Texture2D texture;
} PieceType;

PieceType createPieceType(Piece p, int color);
void createPieceSet(PieceType *p);

void drawPiece(int x, int y, PieceType *p);

#endif
