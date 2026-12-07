#ifndef __KNIGHTPIECE_H__
#define __KNIGHTPIECE_H__

#include "ChessPiece.hh"

/**
 * Student implementation of a Knight chess piece.
 * The class is defined within the Student namespace.
 */
namespace Student
{
    class KnightPiece : public ChessPiece
    {
    public:
        // constructor for this piece
        KnightPiece(ChessBoard &board, Color color, int row, int column);

        // check the knights L shaped movement
        bool canMoveToLocation(int toRow, int toColumn) override;

        // get the chess symbol
        const char *toString() override;
    };

}

#endif
