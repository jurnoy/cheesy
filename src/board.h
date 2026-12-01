#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

typedef struct {
  uint64_t WhBoard;
  uint64_t BlBoard;
  uint64_t NKing;
  uint64_t NRook;
  uint64_t NQueen;
  uint64_t NKnight;
  uint64_t NBishop;
  uint64_t NPawn;
} Board;

typedef struct {
  Board BitBoard;
  int turn;
  uint8_t castles;
} Game;

Board fentoBB(char *fen);
void printBB(uint64_t b);
void drawPieces(Board *bb, PieceType *peiceset);

#endif
