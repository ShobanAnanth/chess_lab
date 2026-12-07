#ifndef __QUEENPIECE_H__
#define __QUEENPIECE_H__

#include "ChessPiece.hh"

/**
 * Student implementation of a Queen chess piece.
 * The class is defined within the Student namespace.
 */
namespace Student
{
    class QueenPiece : public ChessPiece
    {
    public:
        // constructor for this piece
        QueenPiece(ChessBoard &board, Color color, int row, int column);

        // queen moves like a rook or a bishop
        bool canMoveToLocation(int toRow, int toColumn) override;

        // get the chess symbol
        const char *toString() override;
    };

}

#endif
