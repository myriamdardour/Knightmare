#ifndef MOVE_H
#define MOVE_H

#include <string>
#include <vector>
#include "board.h"
#include "pieces.h"
#pragma once
struct Move {
    Board board;          // the board
    std::vector<std::string> moveHistory; // history of the current board (used to consider opponent's moves after our move)
    std::vector<Piece*> myPieces; // Pieces belonging to the player
    std::vector<Piece*> theirPieces; // Pieces belonging to the opponent - also used to check that we're not in check so defined separately

    Move(const Board& board, std::vector<std::string> moveHistory);        // Constructor
    void collectPieces();        // Collect pieces of our player's color

    std::string generateRandomMove(); // Generate a random valid move
    std::string randomSlightlySmarter(bool causeDraw = false, bool avoidDraw = false); // plays a checkmate move if possible, random one otherwise, optionally avoid or cause a draw
    std::vector<std::string> allPossibleMoves(); // create vector with all legal moves
    std::vector<std::string> filterIllegal(std::vector<std::string> moves, Piece* piece); // filter out illegal moves for a given piece

    bool draw(std::string move); // true if move will cause a draw
    bool check(std::string move); // true if move checks the opponent
    bool nowhereToGo(std::string move); // true if after the move, the oponent can't do anything - aux for chackmate and draw (stalemate)
    bool checkmate(std::string move); // true if move will win the game

    bool isCapture(const std::string& move, const Board& board);

    std::string suggestOpeningMove(const std::map<std::string, std::vector<std::string>>& openings);
    std::string detectOpening(const std::vector<std::string>& moveHistory, const std::map<std::string, std::vector<std::string>>& openings);
};

#endif // MOVE_H