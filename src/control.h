#ifndef CONTROL_H
#define CONTROL_H

#include "blocks.h"
#include "board.h"
#include <stdint.h>

uint64_t *findPieceBB(Board *b, Piece p); 
int makeMove(Board *b, Piece p, int ipos, int fpos, int color);
// int unmakeMove(Board *b, Piece p, int ipos, int fpos);

#endif
