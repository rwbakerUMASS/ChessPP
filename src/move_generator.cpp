#include "move_generator.h"
#include "logger.h"
const MoveGenerator GlobalMoveGenerator = MoveGenerator();

static PawnMoveTable pawnMoveTable;
static KnightMoveTable knightMoveTable;

MoveGenerator::MoveGenerator()
{

}
MoveGenerator::~MoveGenerator()
{

}

BitBoard MoveGenerator::get_pawn_moves(int square, int color, const GameState& state) const
{
    BitBoard allPieces = state.piecesMask();
    BitBoard otherPieces = state.piecesMask(!color).join(state.enPassant);
    BitBoard moves = pawnMoveTable.get_attacks(square, color).intersect(otherPieces);
    moves = moves.join(pawnMoveTable.get_moves(square, color).intersect(allPieces.invert()));
    if (color == white && square >= 8 && square <= 15)
    {
        for (int i = 16; i < 24; i++)
        {
            if(allPieces.checkSquare(i)) moves.popSquare(i+8);
        }
    }
    if (color == black && square >= 48 && square <= 55)
    {
        for (int i = 40; i < 48; i++)
        {
            if(allPieces.checkSquare(i)) moves.popSquare(i-8);
        }
    }
    return moves;
}

BitBoard MoveGenerator::get_knight_moves(int square, int color, const GameState& state) const
{
    BitBoard myPieces = state.piecesMask(color);
    BitBoard moves = knightMoveTable.get_moves(square, color).intersect(myPieces.invert());
    return moves;
}

BitBoard MoveGenerator::get_bishop_moves(int square, int color, const GameState& state) const
{
    BitBoard moves;
    BitBoard allPieces = state.piecesMask();
    BitBoard myPieces = state.piecesMask(color);
    
    int directions[4] = {-9, -7, 7, 9};

    for (int d = 0; d < 4; ++d)
    {
        int step = directions[d];
        int sq = square;

        while (true)
        {
            int nextSq = sq + step;

            // Edge of board checks
            if (nextSq < 0 || nextSq >= 64) break;
            int fileDelta = abs((nextSq % 8) - (sq % 8));
            if (fileDelta != 1) break;

            sq = nextSq;

            if (myPieces.checkSquare(sq)) break;

            moves.setSquare(sq);

            if (allPieces.checkSquare(sq)) break;
        }
    }

    return moves;
}

BitBoard MoveGenerator::get_rook_moves(int square, int color, const GameState& state) const
{
    BitBoard moves;
    BitBoard allPieces = state.piecesMask();
    BitBoard myPieces = state.piecesMask(color);
    
    int directions[4] = {-8, 8, -1, 1};

    for (int d = 0; d < 4; ++d)
    {
        int step = directions[d];
        int sq = square;

        while (true)
        {
            sq += step;

            // Edge of board checks
            if (sq < 0 || sq >= 64) break;
            if ((step == -1 || step == 1) && (sq / 8 != square / 8)) break;

            if (myPieces.checkSquare(sq)) break;

            moves.setSquare(sq);

            if (allPieces.checkSquare(sq)) break;
        }
    }

    return moves;
}

BitBoard MoveGenerator::get_queen_moves(int square, int color, const GameState& state) const
{
    BitBoard rookMoves = get_rook_moves(square, color, state);
    BitBoard bishopMoves = get_bishop_moves(square, color, state);
    return rookMoves.join(bishopMoves);
}

BitBoard MoveGenerator::get_king_moves(int square, int color, const GameState& state) const
{
    BitBoard myPieces = state.piecesMask(color);
    BitBoard otherPieces = state.piecesMask(!color);
    BitBoard allPieces = myPieces.join(otherPieces);
    BitBoard moves;
    int directions[8] = {-9, -8, -7, 1, 9, 8, 7, -1};
    for (int d = 0; d < 8; ++d) {

        int nextSq = square + directions[d];

        if (nextSq < 0 || nextSq >= 64) continue;
        int fileDelta = abs((nextSq % 8) - (square % 8));
        if (fileDelta > 1) continue;
        if (myPieces.checkSquare(nextSq)) continue;

        moves.setSquare(nextSq);
    }
    if (state.castlingRights[color][king_side])
    {
        BitBoard rookSquare = state.pieces[color][rook];
        if (rookSquare.checkSquare(square + 3))
        {
            if (!allPieces.checkSquare(square + 1) && !allPieces.checkSquare(square + 2))
            {
                moves.setSquare(square + 2);
            }
        }
    }
    if (state.castlingRights[color][queen_side]) 
    {
        BitBoard rookSquare = state.pieces[color][rook];
        if (rookSquare.checkSquare(square - 4))
        {
            if (!allPieces.checkSquare(square - 1) && !allPieces.checkSquare(square - 2) && !allPieces.checkSquare(square - 3))
            {
                moves.setSquare(square - 2);
            }
        }
    }
    return moves;
}

BitBoard MoveGenerator::get_moves(int type, int square, int color, const GameState& state) const
{
    BitBoard moves;
    switch (type)
    {
    case pawn:
        return get_pawn_moves(square, color, state);
    case knight:
        return get_knight_moves(square, color, state);
    case bishop:
        return get_bishop_moves(square, color, state);
    case rook:
        return get_rook_moves(square, color, state);
    case queen:
        return get_queen_moves(square, color, state);
    case king:
        return get_king_moves(square, color, state);

    default:
        LOG_ERROR("MoveGenerator::get_moves(): INVALID PIECE TYPE!");
        exit(1);
    }
}