// Unit tests for bonus Part 3: pawn promotion in ChessBoard::movePiece.
// Kept outside student_files/ so the course Makefile does not compile a second main().
//
// Build and run from the repo root:
//   g++ -std=c++17 -Wall -I student_files $(ls student_files/*.cc | grep -v main.cc) \
//       tests/test_pawn_promotion.cc -o tests/test_pawn_promotion && ./tests/test_pawn_promotion

#include "ChessBoard.hh"
#include <cstdio>

using Student::ChessBoard;

static int failures = 0;

static void check(const char *name, bool got, bool want)
{
    if (got == want) {
        printf("ok   %s\n", name);
    } else {
        printf("FAIL %s: got %s, want %s\n", name, got ? "true" : "false", want ? "true" : "false");
        failures++;
    }
}

static bool isPiece(ChessBoard &b, int r, int c, Color col, Type ty)
{
    Student::ChessPiece *p = b.getPiece(r, c);
    return p != nullptr && p->getColor() == col && p->getType() == ty &&
           p->getRow() == r && p->getColumn() == c;
}

static void testWhitePromotes()
{
    ChessBoard b(8, 8);
    b.createChessPiece(White, Pawn, 1, 3);
    check("white pawn moves to row 0", b.movePiece(1, 3, 0, 3), true);
    check("white pawn became a white queen", isPiece(b, 0, 3, White, Queen), true);
    check("old square is empty", b.getPiece(1, 3) == nullptr, true);
}

static void testBlackPromotes()
{
    ChessBoard b(8, 8);
    b.createChessPiece(White, Rook, 7, 0);
    b.createChessPiece(Black, Pawn, 6, 4);
    check("white moves first", b.movePiece(7, 0, 6, 0), true);
    check("black pawn moves to last row", b.movePiece(6, 4, 7, 4), true);
    check("black pawn became a black queen", isPiece(b, 7, 4, Black, Queen), true);
}

static void testPromoteByCapture()
{
    ChessBoard b(8, 8);
    b.createChessPiece(White, Pawn, 1, 3);
    b.createChessPiece(Black, Rook, 0, 4);
    check("white pawn captures onto row 0", b.movePiece(1, 3, 0, 4), true);
    check("capturing pawn became a white queen", isPiece(b, 0, 4, White, Queen), true);
}

static void testSmallBoard()
{
    ChessBoard b(4, 4);
    b.createChessPiece(White, Rook, 3, 0);
    b.createChessPiece(Black, Pawn, 2, 2);
    check("white moves first on 4x4", b.movePiece(3, 0, 2, 0), true);
    check("black pawn reaches row 3 on 4x4", b.movePiece(2, 2, 3, 2), true);
    check("promotes on 4x4 board", isPiece(b, 3, 2, Black, Queen), true);
}

static void testNoPromotion()
{
    ChessBoard b(8, 8);
    b.createChessPiece(White, Pawn, 3, 3);
    b.createChessPiece(Black, Pawn, 1, 6);
    check("white pawn moves mid-board", b.movePiece(3, 3, 2, 3), true);
    check("mid-board pawn stays a pawn", isPiece(b, 2, 3, White, Pawn), true);

    ChessBoard r(8, 8);
    r.createChessPiece(White, Rook, 5, 0);
    check("rook moves to row 0", r.movePiece(5, 0, 0, 0), true);
    check("rook on row 0 stays a rook", isPiece(r, 0, 0, White, Rook), true);

    ChessBoard bad(8, 8);
    bad.createChessPiece(White, Pawn, 1, 3);
    bad.createChessPiece(Black, Rook, 0, 3);
    check("blocked pawn cannot move", bad.movePiece(1, 3, 0, 3), false);
    check("blocked pawn stays a pawn", isPiece(bad, 1, 3, White, Pawn), true);
}

static void testQueenPlaysOn()
{
    ChessBoard b(8, 8);
    b.createChessPiece(White, Pawn, 1, 0);
    b.createChessPiece(Black, Rook, 7, 7);
    check("white promotes", b.movePiece(1, 0, 0, 0), true);
    check("turn switched to black after promotion", b.movePiece(7, 7, 6, 7), true);
    check("new queen moves diagonally", b.movePiece(0, 0, 6, 6), true);
    check("queen landed", isPiece(b, 6, 6, White, Queen), true);
}

int main()
{
    testWhitePromotes();
    testBlackPromotes();
    testPromoteByCapture();
    testSmallBoard();
    testNoPromotion();
    testQueenPlaysOn();
    printf("\n%s (%d failure%s)\n", failures ? "FAILED" : "ALL PASSED", failures, failures == 1 ? "" : "s");
    return failures ? 1 : 0;
}
