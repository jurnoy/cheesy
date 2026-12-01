#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include "blocks.h"
#include "board.h"

Board emptyBB() {
  Board bb = {
    0, 0, 0, 0, 0, 0, 0, 0
  };
  
  return bb;
}

void printBB(uint64_t b) {
  printf("1         ...         2**63\n");
  while (b) {
    if (b & 1) {
      printf("1");
    } else {
      printf("0");
    }
    b >>= 1;
  }
  printf("\n");
}

Board fentoBB(char *fen) {
  Board bb = emptyBB();
  size_t len = strlen(fen);

  uint64_t pos = 0;
  for (size_t i = 0; i < len; i++) {
    char c = fen[i];

    if (isdigit(c)) {
      pos += c - '0';
    } else if (c == '/') {
      continue;
    } else {
      uint64_t p = (uint64_t)1 << (pos);
      pos += 1;
      // printf("%d\n", pos);

      switch (toupper(c))
      {
      case 'K':
        bb.NKing |= p;
        break;
      case 'Q':
        bb.NQueen |= p;
        break;
      case 'R':
        bb.NRook |= p;
        break;
      case 'N':
        bb.NKnight |= p;
        break;
      case 'B':
        bb.NBishop |= p;
        break;
      case 'P':
        bb.NPawn |= p;
        break;
      default:
        printf("Can't handle the char %c\n", c);
        pos -= 1;
        p = 0;
        break;
      }
      
      if (islower(c)) {
        bb.BlBoard |= p;
      } else {
        bb.WhBoard |= p;
      }
    }
  }
  return bb;
}


void drawPieces(Board *bb, PieceType *pieceset) {
  uint64_t pieces[] = {bb->NKing, bb->NQueen, bb->NRook, bb->NKnight, bb->NBishop, bb->NPawn};
  
  for (int i = 0; i < 6; i++) {
    uint64_t b = (bb->BlBoard) & (pieces[i]);
    int pos = 0;
    while (b) {
      if ((b & 1) == 1) {
        drawPiece((pos % 8) * BLOCK_SIZE, pos / 8 * BLOCK_SIZE, &pieceset[i + 6]);
      }
      pos += 1;
      b >>= 1;
    }
    b = (bb->WhBoard) & (pieces[i]);
    pos = 0;
    while (b) {
      if ((1 & b) == 1) {
        drawPiece((pos % 8) * BLOCK_SIZE, pos / 8 * BLOCK_SIZE, &pieceset[i]);
      }
      pos += 1;
      b >>= 1;
    }
  }
}
