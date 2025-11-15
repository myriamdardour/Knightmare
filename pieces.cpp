#include "pieces.h"

// Base class Piece definitions
Piece::Piece(const std::string& pos, const std::string& col)
    : position(pos), color(col) {}

Piece::~Piece() = default;

// Default implementation of possibleMoves for a generic piece. 
std::vector<std::string> Piece::possibleMoves() {
	std::vector<std::string> res = {};
	return res;
}

// Pawn 
Pawn::Pawn(const std::string& pos, const std::string& col)
    : Piece(pos, col) {}

std::string Pawn::getType() const {
    return "Pawn";
}

std::vector<std::string> Pawn::possibleMoves() {
	int row = position[1] - '0';
	char col = position[0];
	std::vector<std::string> res = {};

	if (color == "white") {
		if (row < 8) {
			res.push_back(col + std::to_string(row + 1));
			if (col > 'a') res.push_back((char)(col - 1) + std::to_string(row + 1));
			if (col < 'h') res.push_back((char)(col + 1) + std::to_string(row + 1));

			if (row == 2) { // Initial two-square move. 
				res.push_back(col + std::to_string(row + 2));
			} else if (row == 7) { // promotions (only to knight or queen)
				res.push_back(col + std::to_string(row + 1) + "k"); // promote to a knight
				res.push_back(col + std::to_string(row + 1) + "q"); // promote to a queen
			}
		}
	} else {
		if (row > 1) {
			res.push_back(col + std::to_string(row - 1));
			if (col > 'a') res.push_back((char)(col - 1) + std::to_string(row - 1));
			if (col < 'h') res.push_back((char)(col + 1) + std::to_string(row - 1));

			if (row == 7) {
				res.push_back(col + std::to_string(row - 2));
			} else if (row == 2) { // promotions (only to knight or queen)
				res.push_back(col + std::to_string(row - 1) + "k"); // promote to a knight
				res.push_back(col + std::to_string(row - 1) + "q"); // promote to a queen
			}
		}
	}

	return res;
}

// Rook
Rook::Rook(const std::string& pos, const std::string& col)
    : Piece(pos, col) {}

std::string Rook::getType() const {
    return "Rook";
}

std::vector<std::string> Rook::possibleMoves() {
	int row = position[1] - '0';
	char col = position[0];
	std::vector<std::string> res = {};

	for (int i = 1; i <= 8; i++) {
		if (i != row) res.push_back(col + std::to_string(i));
		if ('a' + i - 1 != col) res.push_back((char)('a' + i - 1) + std::to_string(row));
	}

	return res;
}

// Knight 
Knight::Knight(const std::string& pos, const std::string& col)
    : Piece(pos, col) {}

std::string Knight::getType() const {
    return "Knight";
}

std::vector<std::string> Knight::possibleMoves() {
	int row = position[1] - '0';
	char col = position[0];
	std::vector<std::string> res = {};

	std::pair<char, int> pos[8] = {{(char)(col - 2), row - 1}, {(char)(col - 1), row - 2}, {(char)(col + 1), row - 2}, {(char)(col + 2), row - 1},
																{(char)(col + 2), row + 1}, {(char)(col + 1), row + 2}, {(char)(col - 1), row + 2}, {(char)(col - 2), row + 1}};
	for (std::pair<char, int> p : pos) {
		if (p.first < 'a' || p.first > 'h' || p.second < 1 || p.second > 8) continue;
		res.push_back(p.first + std::to_string(p.second));
	}

	return res;
}

// Bishop
Bishop::Bishop(const std::string& pos, const std::string& col)
    : Piece(pos, col) {}

std::string Bishop::getType() const {
    return "Bishop";
}

// Calculate all possible diagonal moves for a bishop.
std::vector<std::string> Bishop::possibleMoves() {
	int row = position[1] - '0';
	char col = position[0];
	std::vector<std::string> res = {};

	for (int i = 1; i <= 8; i++) {
		if (col + i <= 'h' && row + i <= 8) res.push_back((char)(col + i) + std::to_string(row + i));
		if (col - i >= 'a' && row - i >= 1) res.push_back((char)(col - i) + std::to_string(row - i));
		if (col + i <= 'h' && row - i >= 1) res.push_back((char)(col + i) + std::to_string(row - i));
		if (col - i >= 'a' && row + i <= 8) res.push_back((char)(col - i) + std::to_string(row + i));
	}

	return res;
}

// Queen 
Queen::Queen(const std::string& pos, const std::string& col)
    : Piece(pos, col) {}

std::string Queen::getType() const {
    return "Queen";
}

std::vector<std::string> Queen::possibleMoves() {
	int row = position[1] - '0';
	char col = position[0];
	std::vector<std::string> res = {};

	for (int i = 1; i <= 8; i++) {
		if (i != row) res.push_back(col + std::to_string(i));
		if ('a' + i - 1 != col) res.push_back((char)('a' + i - 1) + std::to_string(row));

		if (col + i <= 'h' && row + i <= 8) res.push_back((char)(col + i) + std::to_string(row + i));
		if (col - i >= 'a' && row - i >= 1) res.push_back((char)(col - i) + std::to_string(row - i));
		if (col + i <= 'h' && row - i >= 1) res.push_back((char)(col + i) + std::to_string(row - i));
		if (col - i >= 'a' && row + i <= 8) res.push_back((char)(col - i) + std::to_string(row + i));

	}

	return res;
}

// King
King::King(const std::string& pos, const std::string& col)
    : Piece(pos, col) {}

std::string King::getType() const {
    return "King";
}

std::vector<std::string> King::possibleMoves() {
	int row = position[1] - '0';
	char col = position[0];
	std::vector<std::string> res = {};

	std::pair<char, int> pos[8] = {{(char)(col - 1), row + 1}, {col, row + 1}, {(char)(col + 1), row + 1}, {(char)(col + 1), row},
	                               {(char)(col + 1), row - 1}, {col, row - 1}, {(char)(col - 1), row - 1}, {(char)(col - 1), row}};
	for (std::pair<char, int> p : pos) {
		if (p.first < 'a' || p.first > 'h' || p.second < 1 || p.second > 8) continue;
		res.push_back(p.first + std::to_string(p.second));
	}

	// castling
	if (color == "white" && position == "e1") {
		res.push_back("g1"); // kingside
		res.push_back("c1"); // queenside
	} else if (color == "black" && position == "e8") {
		res.push_back("g8"); // kingside
		res.push_back("c8"); // queenside
	}

	return res;
}
	
