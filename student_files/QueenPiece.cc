#include "QueenPiece.hh"
#include "RookPiece.hh"
#include "BishopPiece.hh"
#include "ChessBoard.hh"

using namespace Student;

// pass the starting info to chesspiece
QueenPiece::QueenPiece(ChessBoard &board, Color color, int row, int column)
    : ChessPiece(board, color, row, column, Queen)
{
}

// return the symbol based on color
const char *QueenPiece::toString()
{
    if (getColor() == White) {
        return "♕";
    }
    return "♛";
}

bool QueenPiece::canMoveToLocation(int toRow, int toColumn)
{
    // the queen is a rook + a bishop, so reuse their move logic.
    // make a temporary rook and bishop at the queens spot (same color, same board).
    // they are never put on the board, they just answer "could i move there?"
    // using the real board, so blocking and capture rules are the same.
    RookPiece asRook(getBoard(), getColor(), getRow(), getColumn());
    BishopPiece asBishop(getBoard(), getColor(), getRow(), getColumn());

    return asRook.canMoveToLocation(toRow, toColumn) ||
           asBishop.canMoveToLocation(toRow, toColumn);
}
