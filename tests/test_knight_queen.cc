// Unit tests for the bonus Part 1 pieces: KnightPiece and QueenPiece.
// Kept outside student_files/ so the course Makefile does not compile a second main().
//
// Build and run from the repo root:
//   g++ -std=c++17 -Wall -I student_files $(ls student_files/*.cc | grep -v main.cc) \
//       tests/test_knight_queen.cc -o tests/test_knight_queen && ./tests/test_knight_queen

#include "ChessBoard.hh"
#include <cstdio>
#include <cstring>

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

// count every square a piece can move to, using isValidMove
static int countMoves(ChessBoard &b, int r, int c)
{
    int n = 0;
    for (int tr = 0; tr < b.getNumRows(); tr++) {
        for (int tc = 0; tc < b.getNumCols(); tc++) {
            if (b.isValidMove(r, c, tr, tc)) {
                n++;
            }
        }
    }
    return n;
}

static void testCreateAndSymbols()
{
    ChessBoard b(8, 8);
    b.createChessPiece(White, Knight, 0, 0);
    b.createChessPiece(Black, Knight, 0, 1);
    b.createChessPiece(White, Queen, 0, 2);
    b.createChessPiece(Black, Queen, 0, 3);
    check("white knight has type Knight", b.getPiece(0, 0)->getType() == Knight, true);
    check("white queen has type Queen", b.getPiece(0, 2)->getType() == Queen, true);
    check("white knight symbol", strcmp(b.getPiece(0, 0)->toString(), "♘") == 0, true);
    check("black knight symbol", strcmp(b.getPiece(0, 1)->toString(), "♞") == 0, true);
    check("white queen symbol", strcmp(b.getPiece(0, 2)->toString(), "♕") == 0, true);
    check("black queen symbol", strcmp(b.getPiece(0, 3)->toString(), "♛") == 0, true);
}

static void testKnight()
{
    ChessBoard b(8, 8);
    b.createChessPiece(White, Knight, 4, 4);
    check("knight in the middle has 8 moves", countMoves(b, 4, 4) == 8, true);
    check("knight 2 up 1 right", b.isValidMove(4, 4, 2, 5), true);
    check("knight 1 down 2 left", b.isValidMove(4, 4, 5, 2), true);
    check("knight cannot move straight", b.isValidMove(4, 4, 2, 4), false);
    check("knight cannot move diagonally", b.isValidMove(4, 4, 5, 5), false);

    ChessBoard corner(8, 8);
    corner.createChessPiece(White, Knight, 7, 0);
    check("knight in corner has 2 moves", countMoves(corner, 7, 0) == 2, true);

    // surround the knight completely: it still jumps out
    ChessBoard boxed(8, 8);
    boxed.createChessPiece(White, Knight, 4, 4);
    for (int r = 3; r <= 5; r++) {
        for (int c = 3; c <= 5; c++) {
            if (r != 4 || c != 4) {
                boxed.createChessPiece(White, Pawn, r, c);
            }
        }
    }
    check("boxed-in knight jumps over pieces", boxed.isValidMove(4, 4, 2, 3), true);

    ChessBoard cap(8, 8);
    cap.createChessPiece(White, Knight, 4, 4);
    cap.createChessPiece(Black, Rook, 2, 5);
    cap.createChessPiece(White, Rook, 6, 5);
    check("knight captures opponent", cap.isValidMove(4, 4, 2, 5), true);
    check("knight cannot land on own piece", cap.isValidMove(4, 4, 6, 5), false);

    ChessBoard small(4, 4);
    small.createChessPiece(White, Knight, 0, 0);
    check("knight on 4x4 corner has 2 moves", countMoves(small, 0, 0) == 2, true);
}

static void testQueen()
{
    ChessBoard b(8, 8);
    b.createChessPiece(White, Queen, 4, 4);
    // rook part: 7 + 7, bishop part: 4 + 3 + 3 + 3
    check("queen in the middle has 27 moves", countMoves(b, 4, 4) == 27, true);
    check("queen moves along a row", b.isValidMove(4, 4, 4, 0), true);
    check("queen moves along a column", b.isValidMove(4, 4, 0, 4), true);
    check("queen moves diagonally", b.isValidMove(4, 4, 7, 7), true);
    check("queen cannot move like a knight", b.isValidMove(4, 4, 2, 5), false);
    check("queen cannot stay put", b.isValidMove(4, 4, 4, 4), false);

    ChessBoard blocked(8, 8);
    blocked.createChessPiece(White, Queen, 4, 4);
    blocked.createChessPiece(White, Pawn, 4, 6);
    blocked.createChessPiece(Black, Pawn, 2, 2);
    check("queen blocked along row", blocked.isValidMove(4, 4, 4, 7), false);
    check("queen cannot capture own piece", blocked.isValidMove(4, 4, 4, 6), false);
    check("queen captures diagonally", blocked.isValidMove(4, 4, 2, 2), true);
    check("queen blocked diagonally past capture", blocked.isValidMove(4, 4, 1, 1), false);

    ChessBoard mv(8, 8);
    mv.createChessPiece(White, Queen, 7, 3);
    mv.createChessPiece(Black, Rook, 3, 7);
    check("queen movePiece captures", mv.movePiece(7, 3, 3, 7), true);
    check("queen landed with updated position",
          mv.getPiece(3, 7)->getType() == Queen && mv.getPiece(3, 7)->getRow() == 3 &&
              mv.getPiece(3, 7)->getColumn() == 7,
          true);
    check("queen's old square is empty", mv.getPiece(7, 3) == nullptr, true);
}

static void testThreatAndCheck()
{
    ChessBoard b(8, 8);
    b.createChessPiece(Black, Knight, 2, 3);
    b.createChessPiece(White, Rook, 4, 4);
    check("knight threatens rook", b.isPieceUnderThreat(4, 4), true);

    ChessBoard q(8, 8);
    q.createChessPiece(Black, Queen, 0, 0);
    q.createChessPiece(White, Bishop, 5, 5);
    check("queen threatens along diagonal", q.isPieceUnderThreat(5, 5), true);

    // white king pinned behind a white bishop by a black queen on the diagonal
    ChessBoard pin(8, 8);
    pin.createChessPiece(White, King, 7, 7);
    pin.createChessPiece(White, Bishop, 6, 6);
    pin.createChessPiece(Black, Queen, 3, 3);
    check("pinned bishop can slide along the pin", pin.isValidMove(6, 6, 5, 5), true);
    check("pinned bishop cannot leave the pin", pin.isValidMove(6, 6, 7, 5), false);
}

int main()
{
    testCreateAndSymbols();
    testKnight();
    testQueen();
    testThreatAndCheck();
    printf("\n%s (%d failure%s)\n", failures ? "FAILED" : "ALL PASSED", failures, failures == 1 ? "" : "s");
    return failures ? 1 : 0;
}
