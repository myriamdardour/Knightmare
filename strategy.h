#ifndef STRATEGY_H
#define STRATEGY_H

#include "board.h"
#include "move.h"
#include <unordered_map>
#include <chrono>

#pragma once

struct Strategy {
    static std::chrono::time_point<std::chrono::high_resolution_clock> startTime;

    static int evaluateMove(const std::string& move, const Board& board, Move& moveGenerator);
    static std::vector<std::string> sortedMoves(Move& moveGenerator, const Board& board);
    static int evaluateBoard(const Board& board); 

    static int minimax(Board& board, int depth, bool isMaximizingPlayer, int alpha, int beta);
    static std::string chooseBestMove( Move& moveGenerator, int depth);

    static bool evaluateOpponentStrategy(const Board& board);

    static bool isGameOver(Board& board);
    static int DynamicDepth(Board& board, int baseDepth);
    static std::string gameState(const Board& board);

    static bool isPassedPawn(Piece* pawn, const Board& board);
    static int piecePositionValue(Piece* piece, int row, int col, const Board& board);
    static int kingSafetyPenalty(Piece* king, const Board& board, bool isEndgame);
    
    static bool closeToTimeout(double maxDuration); 
};

#endif