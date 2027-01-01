#include "test_base.h"
#include "bitboard.h"

class CheckSquareTC : public TestCase {
public:
    CheckSquareTC() {
        this->name = "CheckSquareTC";
    }
    void run() override {
        for(int i = 0; i < 64; i++)
        {
            BitBoard board = BitBoard(1ULL << i);   
            for(int j = 0; j < 64; j++)
            {
                if(i == j && !board.checkSquare(j)) this->testFailed("expected square to be set, but checkSquare returned false");
                if(i != j && board.checkSquare(j)) this->testFailed("expected square to be unset, but checkSquare returned true");
            }
        }     
    }
};

class PopSquareTC : public TestCase {
public:
    PopSquareTC() {
        this->name = "PopSquareTC";
    }
    void run() override {
        for(int i = 0; i < 64; i++)
        {
            BitBoard board = BitBoard(1ULL << i);   
            for(int j = 0; j < 64; j++)
            {
                if(i == j)
                {
                    if(!board.popSquare(j)) this->testFailed("popSquare should return true when square is unoccupied");
                    if(board.board != 0) this->testFailed("board should be empty after popping square");
                    break;
                } else {
                    if(board.popSquare(j)) this->testFailed("popSquare should return false on unoccupied squares");
                    if(board.board != (1ULL << i)) this->testFailed("popSquare on unoccupied square modified the board");
                }
            }
        }     
    }
};

class SetBitOperationsTC : public TestCase {
public:
    SetBitOperationsTC() {
        this->name = "SetBitOperationsTC";
    }
    void run() override {
        BitBoard empty;
        if (empty.pieceCount() != 0) this->testFailed("empty bitboard should contain no set squares");

        BitBoard full(~0ULL);
        if (full.pieceCount() != 64) this->testFailed("full bitboard should contain 64 set squares");

        BitBoard sparse((1ULL << 0) | (1ULL << 32) | (1ULL << 63));
        vector<int> squares = sparse.findAllSet();
        if (squares != vector<int>({0, 32, 63})) {
            this->testFailed("findAllSet should return every set square in ascending order");
        }
    }
};

int main() {
    UnitTestSuite ts = UnitTestSuite("BitBoard");
    ts.addTestCase(new CheckSquareTC());
    ts.addTestCase(new PopSquareTC());
    ts.addTestCase(new SetBitOperationsTC());
    ts.runAll();
    return 0;
}