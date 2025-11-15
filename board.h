#ifndef BOARD_H
#define BOARD_H

#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <stdexcept>
#include "pieces.h"

class Board {
public:
    static const int BOARD_SIZE = 8;

    Board();

		std::string ourColor;
    int sinceTakeOrPawnMove;                          // Number of (complete) moves since a piece was taken or pawn moved last - for 50-move rule
    std::string lastMove;                             // used for en passant
    std::vector<std::string> boardHistory;            // each board stored as a 64 character string with p,r,n,b,k,q representing white and P,R,N,B,K,Q black, ' 'empty cell; 1st char is piece at a1, then a2, ... b1, ...
                          
    void printBoard() const;                          
    void applyMoveHistory(const std::vector<std::string>& moveHistory);
    Piece* getPieceAt(int row, int col) const;              // Get the pointer to a piece (used in Move)
    std::string boardAfterMove(std::string move);     // the status of the board if the move is applied
    void applyMove(const std::string& move);          // Apply a single move in specific notation
    void undoLastMove();                              // reverts to the board before the last move
    void changeColor();                               // for when we apply a move and then undo it

    const std::vector<std::string>& getMoveHistory() const; // Getter for move history

    std::string boardStatus() const;                        // creates the string to represent the board after the move (for boardHistory, threefold rule)

    int countMyPieces() const; // how many pieces we have
    int countTheirPieces() const; // how many pieces they have
    
private:
		Piece* board[BOARD_SIZE][BOARD_SIZE];             // 2D board storing pointers to pieces

    void setupPawns(int row, const std::string& color); 
    void setupRow(int row, const std::string& color);
    std::vector<std::string> moveHistory; // Stores the history of moves

};

#endif // BOARD_H