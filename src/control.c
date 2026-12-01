#include "control.h"
#include "blocks.h"
#include "board.h"

uint64_t *findPieceBB(Board *b, Piece p) {
  switch (p)
  {
  case King:
    return &b->NKing;
    break;
  case Queen:
    return &b->NQueen;
    break;
  case Rook:
    return &b->NRook;
    break;
  case Knight:
    return &b->NKnight;
    break;
  case Bishop:
    return &b->NBishop;
    break;
  case Pawn:
    return &b->NPawn;
    break;
  default:
    return 0;
    break;
  }
}

int makeMove(Board *b, Piece p, int ipos, int fpos, int color) {
  uint64_t *bb = findPieceBB(b, p);
  uint64_t i = *bb & ((uint64_t)1 << ipos);
  if (i > 0) {
    *bb = (*bb & ~(i)) | ((uint64_t)1 << fpos);
    if (color == WH_CODE) {
      b->WhBoard = (b->WhBoard & ~(i)) | ((uint64_t)1 << fpos);
    } else {
      b->BlBoard = (b->BlBoard & ~(i)) | ((uint64_t)1 << fpos);
    }
  }
  return i;
}

