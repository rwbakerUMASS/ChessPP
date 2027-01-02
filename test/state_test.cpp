#include "test_base.h"
#include "state.h"
#include "enums.h"
#include "bitboard.h"
#include <vector>

class QueenCheckTC : public TestCase {
public:
    QueenCheckTC() {
        this->name = "QueenCheckTC";
    }
    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(14);
        gs.pieces[black][queen].setSquare(42);
        if(!gs.isCheck(white)) this->testFailed("this position is check for white");
    }
};

class KingMoveFromCheckTC : public TestCase {
public:
    KingMoveFromCheckTC() {
        this->name = "KingMoveFromCheckTC";
    }
    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(14);
        gs.pieces[black][queen].setSquare(42);
        vector<GameState> moves = gs.get_all_moves(white);
        if (moves.empty()) this->testFailed("this position is not checkmate, there are legal moves");
        for(GameState& move: moves)
        {
            if(move.piecesMask(white).checkSquare(7) || move.piecesMask(white).checkSquare(21)) {
                this->testFailed("king move stayed in check");
            }
        }
    }
};

class KingCaptureFromCheckTC : public TestCase {
public:
    KingCaptureFromCheckTC() {
        this->name = "KingCaptureFromCheckTC";
    }
    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(14);
        gs.pieces[black][queen].setSquare(21);
        vector<GameState> moves = gs.get_all_moves(white);
        if (moves.empty()) this->testFailed("this position is not checkmate, there are legal moves");
        bool capture = false;
        for(GameState& move: moves)
        {
            if(move.piecesMask(white).checkSquare(21)) {
                if(move.piecesMask(black).checkSquare(21)) this->testFailed("the capture failed to remove the black piece");
                capture = true;
                break;
            }
        }
        if (!capture) this->testFailed("failed to find move where king captured its attacker");
    }
};

class KingCannotCaptureFromCheckTC : public TestCase {
    public:
        KingCannotCaptureFromCheckTC() {
            this->name = "KingCannotCaptureFromCheckTC";
        }
        void run() override {
            GameState gs = GameState();
            gs.pieces[white][king].setSquare(14);
            gs.pieces[black][queen].setSquare(21);
            gs.pieces[black][rook].setSquare(37);
            vector<GameState> moves = gs.get_all_moves(white);
            if (moves.empty()) this->testFailed("this position is not checkmate, there are legal moves");
            for(GameState& move: moves)
            {
                if(move.piecesMask(white).checkSquare(21)) this->testFailed("king can't take its attacker, it is defended");
            }
        }
    };

class OwnPieceBlockingCheckTC : public TestCase {
public:
    OwnPieceBlockingCheckTC() {
        this->name = "OwnPieceBlockingCheckTC";
    }
    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(14);
        gs.pieces[black][queen].setSquare(42);
        gs.pieces[white][pawn].setSquare(21);
        if(gs.isCheck(white)) this->testFailed("The queen should be blocked, no check");
    }
};

class OpponentBlockingCheckTC : public TestCase {
public:
    OpponentBlockingCheckTC() {
        this->name = "OpponentBlockingCheckTC";
    }
    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(14);
        gs.pieces[black][queen].setSquare(42);
        gs.pieces[black][rook].setSquare(21);
        if(gs.isCheck(white)) this->testFailed("The queen should be blocked, no check");
    }
};

class StalemateTC : public TestCase {
public:
    StalemateTC() {
        this->name = "StalemateTC";
    }
    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(23);
        gs.pieces[black][queen].setSquare(28);
        gs.pieces[black][bishop].setSquare(36);
        if(!gs.get_all_moves(white).empty()) this->testFailed("The king should have no legal moves");
    }
};

class BishopStopCheckTC : public TestCase {
public:
    BishopStopCheckTC() {
        this->name = "BishopStopCheckTC";
    }
    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(14);
        gs.pieces[black][queen].setSquare(35);
        gs.pieces[white][bishop].setSquare(17);
        vector<GameState> moves = gs.get_all_moves(white);
        if (moves.empty()) this->testFailed("this position is not checkmate, there are legal moves");
        bool capture = false;
        for(GameState& move: moves)
        {
            if(move.piecesMask(white).checkSquare(35)) {
                if(move.piecesMask(black).checkSquare(35)) this->testFailed("the capture failed to remove the black piece");
                capture = true;
                break;
            }
        }
        if (!capture) this->testFailed("failed to find move where bishop captured king's attacker");
    }
};

class DoubleCheckTC : public TestCase {
public:
    DoubleCheckTC() {
        this->name = "DoubleCheckTC";
    }
    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(14);
        gs.pieces[black][queen].setSquare(35);
        gs.pieces[black][rook].setSquare(30);
        gs.pieces[white][bishop].setSquare(17);
        vector<GameState> moves = gs.get_all_moves(white);
        if (moves.empty()) this->testFailed("this position is not checkmate, there are legal moves");
        for(GameState& move: moves)
        {
            if(move.piecesMask(white).checkSquare(35)) this->testFailed("bishop cannot capture, double check");
        }
    }
};

class FenPiecePlacementTC : public TestCase {
public:
    FenPiecePlacementTC() {
        this->name = "FenPiecePlacementTestTC";
    }

    void run() override {
        GameState gs;
        gs.loadFen("8/2p3k1/5p1p/2b1p3/1Pn1P3/2P2P2/1P4PP/6K1 w - - 2 38");
        if (!gs.pieces[white][pawn].checkSquare(18)) this->testFailed("Missing white pawn at square 18 (c3)");
        if (!gs.pieces[white][pawn].checkSquare(21)) this->testFailed("Missing white pawn at square 21 (f3)");
        if (!gs.pieces[black][king].checkSquare(54)) this->testFailed("Missing black king at square 54 (g7)");
        if (!gs.pieces[black][bishop].checkSquare(34)) this->testFailed("Missing black bishop at square 34 (c5)");
        if (!gs.pieces[white][king].checkSquare(6)) this->testFailed("Missing white king at square 6 (g1)");
    }
};

class LostCastlingRightsTC : public TestCase {
public:
    LostCastlingRightsTC() {
        this->name = "LostCastlingRightsTC";
    }
    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(4);
        gs.pieces[white][rook].setSquare(0);
        gs.pieces[white][rook].setSquare(7);
        gs.castlingRights[white][king_side] = true;
        gs.castlingRights[white][queen_side] = true;
        vector<GameState> moves = gs.get_all_moves(white);
        if (moves.empty()) this->testFailed("this position is not checkmate, there are legal moves");
        for(GameState& move: moves)
        {
            if(move.castlingRights[white][king_side] && move.castlingRights[white][queen_side]) this->testFailed("there should be no move where all castling rights are kept");
        }
    }
};

class KingIntoCheckTC : public TestCase {
public:
    KingIntoCheckTC() {
        this->name = "KingIntoCheckTC";
    }

    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(4);   // e1
        gs.pieces[black][rook].setSquare(6);   // g1

        vector<GameState> moves = gs.get_all_moves(white);
        for (const GameState& move : moves) {
            if (move.pieces[white][king].checkSquare(5)) {
                this->testFailed("King should not move into check");
            }
        }
    }
};

class KnightJumpTC : public TestCase {
public:
    KnightJumpTC() {
        this->name = "KnightJumpTC";
    }

    void run() override {
        GameState gs = GameState();
        gs.pieces[white][knight].setSquare(1);   // b1
        gs.pieces[white][pawn].setSquare(9);     // b2 (blocking path if not knight)
        vector<GameState> moves = gs.get_all_moves(white);
        bool moved = false;

        for (const GameState& move : moves) {
            if (!move.pieces[white][knight].checkSquare(18)) continue; // c3
            moved = true;
        }

        if (!moved) this->testFailed("Knight should be able to jump to c3");
    }
};

class PawnBlockedTC : public TestCase {
public:
    PawnBlockedTC() {
        this->name = "PawnBlockedTC";
    }

    void run() override {
        GameState gs = GameState();
        gs.pieces[white][pawn].setSquare(8);     // a2
        gs.pieces[black][pawn].setSquare(16);    // a3
        vector<GameState> moves = gs.get_all_moves(white);
        if (moves.size() != 0) {
            this->testFailed("Blocked pawn should not be able to move forward");
        }
    }
};

class PawnDoubleMoveTC : public TestCase {
public:
    PawnDoubleMoveTC() {
        this->name = "PawnDoubleMoveTC";
    }

    void run() override {
        GameState gs = GameState();
        gs.pieces[white][pawn].setSquare(8);   // a2
        vector<GameState> moves = gs.get_all_moves(white);
        bool doubleMove = false;

        for (const GameState& move : moves) {
            if (move.pieces[white][pawn].checkSquare(24)) { // a4
                doubleMove = true;
                break;
            }
        }

        if (!doubleMove) this->testFailed("Pawn should be able to move two squares from starting rank");
    }
};

class PawnPromotionTC : public TestCase {
public:
    PawnPromotionTC() {
        this->name = "PawnPromotionTC";
    }

    void run() override {
        GameState gs;
        gs.loadFen("7k/P7/8/8/8/8/8/7K w - - 0 1");
        vector<GameState> moves = gs.get_all_moves(white);
        int promotionCount = 0;
        int promotionPieces[6] = {0, 0, 0, 0, 0, 0};

        for (const GameState& move : moves) {
            if (!move.pieces[white][knight].checkSquare(BitBoardUtils::translateSquare("a8")) &&
                !move.pieces[white][bishop].checkSquare(BitBoardUtils::translateSquare("a8")) &&
                !move.pieces[white][rook].checkSquare(BitBoardUtils::translateSquare("a8")) &&
                !move.pieces[white][queen].checkSquare(BitBoardUtils::translateSquare("a8"))) {
                continue;
            }
            promotionCount++;
            for (int piece = knight; piece <= queen; piece++) {
                if (move.pieces[white][piece].checkSquare(BitBoardUtils::translateSquare("a8"))) promotionPieces[piece]++;
            }
            if (move.pieces[white][pawn].checkSquare(BitBoardUtils::translateSquare("a8"))) {
                this->testFailed("Promoted pawn should be replaced by a promotion piece");
            }
        }

        if (promotionCount != 4) {
            this->testFailed("Pawn should have four promotion moves, got " + std::to_string(promotionCount));
        }
        for (int piece = knight; piece <= queen; piece++) {
            if (promotionPieces[piece] != 1) {
                this->testFailed("Pawn promotion did not produce exactly one move for piece " + std::to_string(piece));
            }
        }
    }
};

class SimpleCaptureTC : public TestCase {
public:
    SimpleCaptureTC() {
        this->name = "SimpleCaptureTC";
    }

    void run() override {
        GameState gs = GameState();
        gs.pieces[white][rook].setSquare(0);     // a1
        gs.pieces[black][pawn].setSquare(8);     // a2
        vector<GameState> moves = gs.get_all_moves(white);
        bool captured = false;

        for (const GameState& move : moves) {
            if (move.pieces[white][rook].checkSquare(8) &&
                !move.pieces[black][pawn].checkSquare(8)) {
                captured = true;
            }
        }

        if (!captured) this->testFailed("Rook should be able to capture pawn");
    }
};

class BasicCheckmateTC : public TestCase {
public:
    BasicCheckmateTC() {
        this->name = "BasicCheckmateTC";
    }

    void run() override {
        GameState gs = GameState();
        gs.pieces[white][king].setSquare(0);
        gs.pieces[black][rook].setSquare(7);
        gs.pieces[black][rook].setSquare(15);

        vector<GameState> moves = gs.get_all_moves(white);
        if (!moves.empty()) this->testFailed("This is checkmate, no legal moves for white");
    }
};

class StartingBoardMoveCountTC : public TestCase {
public:
    StartingBoardMoveCountTC() {
        this->name = "StartingBoardMoveCountTC";
    }

    void run() override {
        GameState gs;
        gs.loadFen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
        vector<GameState> moves = gs.get_all_moves(white);

        // Expected legal moves: 20 (16 pawn moves + 4 knight moves)
        if (moves.size() != 20) {
            this->testFailed("Expected 20 legal moves from the initial position, got " + std::to_string(moves.size()));
        }
    }
};
    
class EnPassantCaptureTC : public TestCase {
public:
    EnPassantCaptureTC() {
        this->name = "EnPassantCaptureTC";
    }
    void run() override {
        GameState gs;
        gs.loadFen("nqrbknbr/ppp1pppp/8/3pP3/8/8/PPPP1PPP/NQRBKNBR w - d6 0 1");
        if (!gs.pieces[white][pawn].checkSquare(BitBoardUtils::translateSquare("e5"))) {
            this->testFailed("White pawn should be on e5");
        }
        if (!gs.pieces[black][pawn].checkSquare(BitBoardUtils::translateSquare("d5"))) {
            this->testFailed("Black pawn should be on d5");
        }
        if (!gs.enPassant.checkSquare(BitBoardUtils::translateSquare("d6"))) {
            this->testFailed("En passant square should be set to d6");
        }
        vector<GameState> moves = gs.get_all_moves(white);
        bool enPassantFound = false;

        for (GameState& move : moves) {
            if (move.pieces[white][pawn].checkSquare(BitBoardUtils::translateSquare("d6"))
                && !move.pieces[black][pawn].checkSquare(BitBoardUtils::translateSquare("d5"))) {
                enPassantFound = true;
                break;
            }
        }

        if (!enPassantFound) this->testFailed("black pawn should be able to be captured en passant at d6");

        GameState gs2;
        gs2.loadFen("rnbqkbnr/ppp1pppp/8/5P2/3pP3/8/PPPP2PP/RNBQKBNR b - e3 0 1");
        if (!gs2.pieces[white][pawn].checkSquare(BitBoardUtils::translateSquare("e4"))) {
            this->testFailed("White pawn should be on e4");
        }
        if (!gs2.pieces[black][pawn].checkSquare(BitBoardUtils::translateSquare("d4"))) {
            this->testFailed("Black pawn should be on d4");
        }
        if (!gs2.enPassant.checkSquare(BitBoardUtils::translateSquare("e3"))) {
            this->testFailed("En passant square should be set to e3");
        }
        moves = gs2.get_all_moves(black);
        enPassantFound = false;

        for (GameState& move : moves) {
            if (move.pieces[black][pawn].checkSquare(BitBoardUtils::translateSquare("e3"))
                && !move.pieces[white][pawn].checkSquare(BitBoardUtils::translateSquare("e4"))) {
                enPassantFound = true;
                break;
            }
        }

        if (!enPassantFound) this->testFailed("white pawn should be able to be captured en passant at e3");
    }
};

class EnPassantClearedTC : public TestCase {
public:
    EnPassantClearedTC() {
        this->name = "EnPassantClearedTC";
    }
    void run() override {
        GameState gs;
        gs.loadFen("rnbqkbnr/ppp1pppp/8/3pP3/8/8/PPPP1PPP/NQRBKNBR w - d6 0 1");
        vector<GameState> moves = gs.get_all_moves(white);
        bool enPassantFound = false;

        for (GameState& move : moves) {
            if (move.enPassant.checkSquare(BitBoardUtils::translateSquare("d6"))) {
                enPassantFound = true;
                break;
            }
        }

        if (enPassantFound) this->testFailed("en passant square should be cleared from d6 after white's move");
    }
};

class CastlingTC : public TestCase {
public:
    CastlingTC() {
        this->name = "CastlingTC";
    }
    void run() override {
        GameState gs;
        gs.loadFen("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
        vector<GameState> whiteMoves = gs.get_all_moves(white);
        bool kingSideCastleFound = false;
        bool queenSideCastleFound = false;
        for (GameState& move : whiteMoves) {
            if (move.pieces[white][king].checkSquare(BitBoardUtils::translateSquare("g1")) &&
                move.pieces[white][rook].checkSquare(BitBoardUtils::translateSquare("f1"))) {
                kingSideCastleFound = true;
            }
            if (move.pieces[white][king].checkSquare(BitBoardUtils::translateSquare("c1")) &&
                move.pieces[white][rook].checkSquare(BitBoardUtils::translateSquare("d1"))) {
                queenSideCastleFound = true;
            }
        }
        if (!kingSideCastleFound) this->testFailed("King-side castling should be available for white");
        if (!queenSideCastleFound) this->testFailed("Queen-side castling should be available for white");
        vector<GameState> blackMoves = gs.get_all_moves(black);
        kingSideCastleFound = false;
        queenSideCastleFound = false;
        for (GameState& move : blackMoves) {
            if (move.pieces[black][king].checkSquare(BitBoardUtils::translateSquare("g8")) &&
                move.pieces[black][rook].checkSquare(BitBoardUtils::translateSquare("f8"))) {
                kingSideCastleFound = true;
            }
            if (move.pieces[black][king].checkSquare(BitBoardUtils::translateSquare("c8")) &&
                move.pieces[black][rook].checkSquare(BitBoardUtils::translateSquare("d8"))) {
                queenSideCastleFound = true;
            }
        }
        if (!kingSideCastleFound) this->testFailed("King-side castling should be available for black");
        if (!queenSideCastleFound) this->testFailed("Queen-side castling should be available for black");
    }
};

class CastlingWhenInCheckTC : public TestCase {
public:
    CastlingWhenInCheckTC() {
        this->name = "CastlingWhenInCheckTC";
    }
    void run() override {
        GameState gs;
        gs.loadFen("3kr3/8/8/8/8/8/8/R3K2R w KQ - 0 1");
        vector<GameState> whiteMoves = gs.get_all_moves(white);
        for (GameState& move : whiteMoves) {
            if (move.pieces[white][king].checkSquare(BitBoardUtils::translateSquare("g1")) ||
                move.pieces[white][king].checkSquare(BitBoardUtils::translateSquare("c1"))) {
                this->testFailed("Castling should not be allowed when in check");
            }
        }
    }
};

class CastlingThroughCheckTC : public TestCase {
public:
    CastlingThroughCheckTC() {
        this->name = "CastlingThroughCheckTC";
    }
    void run() override {
        GameState gs;
        gs.loadFen("4k1r1/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
        vector<GameState> whiteMoves = gs.get_all_moves(white);
        for (GameState& move : whiteMoves) {
            if (move.pieces[white][king].checkSquare(BitBoardUtils::translateSquare("g1"))) {
                this->testFailed("King-side castling should not be allowed through check for white");
            }
        }
        gs.loadFen("r3k2r/8/8/8/8/8/8/4K1R1 w KQkq - 0 1");
        vector<GameState> blackMoves = gs.get_all_moves(black);
        for (GameState& move : blackMoves) {
            if (move.pieces[black][king].checkSquare(BitBoardUtils::translateSquare("g8"))) {
                this->testFailed("King-side castling should not be allowed through check for black");
            }
        }
    }
};

class CastlingBlockedByPieceTC : public TestCase {
public:
    CastlingBlockedByPieceTC() {
        this->name = "CastlingBlockedByPieceTC";
    }
    void run() override {
        GameState gs;
        gs.loadFen("r3k2r/8/8/8/8/8/8/RN2K2R b KQkq - 0 1");
        vector<GameState> whiteMoves = gs.get_all_moves(white);
        for (GameState& move : whiteMoves) {
            if (move.pieces[white][king].checkSquare(BitBoardUtils::translateSquare("c1"))) {
                this->testFailed("Castling should not be allowed when blocked by own piece");
            }
        }
        gs.loadFen("r3k2r/8/8/8/8/8/8/Rn2K2R w KQkq - 0 1");
        whiteMoves = gs.get_all_moves(white);
        for (GameState& move : whiteMoves) {
            if (move.pieces[white][king].checkSquare(BitBoardUtils::translateSquare("c1"))) {
                this->testFailed("Castling should not be allowed when blocked by opponent piece");
            }
        }
    }
};

class CastlingRightsClearedTC : public TestCase {
public:
    CastlingRightsClearedTC() {
        this->name = "CastlingRightsClearedTC";
    }
    void run() override {
        GameState gs;
        gs.loadFen("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
        vector<GameState> whiteMoves = gs.get_all_moves(white);
        for (GameState& move : whiteMoves) {
            if (move.pieces[white][king].checkSquare(BitBoardUtils::translateSquare("g1")) ||
                move.pieces[white][king].checkSquare(BitBoardUtils::translateSquare("c1"))) {
                if (move.castlingRights[white][king_side] || move.castlingRights[white][queen_side]) {
                    this->testFailed("Castling rights should be cleared after castling");
                }
            }
        }
    }
};

int main() {
    UnitTestSuite ts = UnitTestSuite("Game State");
    ts.addTestCase(new QueenCheckTC());
    ts.addTestCase(new KingMoveFromCheckTC());
    ts.addTestCase(new KingCaptureFromCheckTC());
    ts.addTestCase(new KingCannotCaptureFromCheckTC());
    ts.addTestCase(new OwnPieceBlockingCheckTC());
    ts.addTestCase(new OpponentBlockingCheckTC());
    ts.addTestCase(new StalemateTC());
    ts.addTestCase(new BishopStopCheckTC());
    ts.addTestCase(new DoubleCheckTC());
    ts.addTestCase(new FenPiecePlacementTC());
    ts.addTestCase(new LostCastlingRightsTC());
    ts.addTestCase(new KingIntoCheckTC());
    ts.addTestCase(new KnightJumpTC());
    ts.addTestCase(new PawnBlockedTC());
    ts.addTestCase(new PawnDoubleMoveTC());
    ts.addTestCase(new PawnPromotionTC());
    ts.addTestCase(new SimpleCaptureTC());
    ts.addTestCase(new BasicCheckmateTC());
    ts.addTestCase(new StartingBoardMoveCountTC());
    ts.addTestCase(new EnPassantCaptureTC());
    ts.addTestCase(new EnPassantClearedTC());
    ts.addTestCase(new CastlingTC());
    ts.addTestCase(new CastlingWhenInCheckTC());
    ts.addTestCase(new CastlingThroughCheckTC());
    ts.addTestCase(new CastlingBlockedByPieceTC());
    ts.addTestCase(new CastlingRightsClearedTC());
    ts.runAll();
    return 0;
}