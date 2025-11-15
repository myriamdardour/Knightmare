#ifndef PIECES_H
#define PIECES_H

#pragma once

#include <string>
#include <vector>
#include <map>


// Base structure for all chess pieces
struct Piece {
    std::string position; // Current position on board 
    std::string color;    // "white" or "black"

    // Constructor
    Piece(const std::string& pos, const std::string& col);

    // Virtual destructor
    virtual ~Piece();

    // return type of the piece
    virtual std::string getType() const = 0;

     // return a list of all possible moves this piece can make
    virtual std::vector<std::string> possibleMoves(); 
};

// Derived struct for Pawn
struct Pawn : public Piece {
    Pawn(const std::string& pos, const std::string& col);
    std::vector<std::string> possibleMoves(); 
    std::string getType() const override;
};

// Derived struct for Rook
struct Rook : public Piece {
    Rook(const std::string& pos, const std::string& col);
    std::vector<std::string> possibleMoves();
    std::string getType() const override;
};

// Derived struct for Knight
struct Knight : public Piece {
    Knight(const std::string& pos, const std::string& col);
    std::vector<std::string> possibleMoves();
    std::string getType() const override;
};

// Derived struct for Bishop 
struct Bishop : public Piece {
    Bishop(const std::string& pos, const std::string& col);
    std::vector<std::string> possibleMoves();
    std::string getType() const override;
};

// Derived struct for King
struct King : public Piece {
    King(const std::string& pos, const std::string& col);
    std::vector<std::string> possibleMoves();
    std::string getType() const override;
};

// Derived struct for Queen 
struct Queen : public Piece {
    Queen(const std::string& pos, const std::string& col);
    std::vector<std::string> possibleMoves();
    std::string getType() const override;
};

#endif // PIECES_H
