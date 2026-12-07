#include "KnightPiece.hh"
#include "ChessBoard.hh"
#include <cstdlib>

using namespace Student;

// pass the starting info to chesspiece
KnightPiece::KnightPiece(ChessBoard &board, Color color, int row, int column)
    : ChessPiece(board, color, row, column, Knight)
{
}

// return the symbol based on color
const char *KnightPiece::toString()
{
    if (getColor() == White) {
        return "♘";
    }
    return "♞";
}

bool KnightPiece::canMoveToLocation(int toRow, int toColumn)
{
    // check the board bounds
    if (toRow < 0 || toRow >= getBoard().getNumRows() ||
        toColumn < 0 || toColumn >= getBoard().getNumCols()) {
        return false;
    }

    // only care about distance here, not direction
    int rowDiff = abs(toRow - getRow());
    int colDiff = abs(toColumn - getColumn());

    // L shape: 2 one way and 1 the other way
    // no path check needed since the knight jumps over pieces
    if (!((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2))) {
        return false;
    }

    // check destination square, cant land on our own piece
    ChessPiece *target = getBoard().getPiece(toRow, toColumn);
    if (target != nullptr && target->getColor() == getColor()) {
        return false;
    }

    return true;
}
