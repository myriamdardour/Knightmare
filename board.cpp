#include "board.h"
#include "pieces.h"

Board::Board() : ourColor ("white"), sinceTakeOrPawnMove (0), lastMove ("") { // color changed in applyMoveHistory
	// white pieces
	setupRow(0, "white");
    setupPawns(1, "white");

	// empty squares
    for (int i = 2; i < 6; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = nullptr;
        }
    }

	// black pieces
	setupRow(7, "black");
    setupPawns(6, "black");

	// initial board status - should not be repeated so not needed ??
	boardHistory.push_back("rnbqkbnrpppppppp                                PPPPPPPPRNBQKBNR");
}

void Board::setupPawns(int row, const std::string& color) {
	for (char col = 'a'; col < 'i'; ++col) {
		board[row][col - 'a'] = new Pawn(col + std::to_string(row + 1), color);
	}
}

const std::vector<std::string>& Board::getMoveHistory() const {
    return moveHistory;
}

void Board::setupRow(int row, const std::string& color) {
	std::string rowStr = std::to_string(row + 1);
	board[row][0] = new Rook("a" + rowStr, color);
	board[row][1] = new Knight("b" + rowStr, color);
	board[row][2] = new Bishop("c" + rowStr, color);
	board[row][3] = new Queen("d" + rowStr, color);
	board[row][4] = new King("e" + rowStr, color);
	board[row][5] = new Bishop("f" + rowStr, color);
	board[row][6] = new Knight("g" + rowStr, color);
	board[row][7] = new Rook("h" + rowStr, color);
}

void Board::applyMove(const std::string& move) {
	boardHistory.push_back(boardStatus()); // update board history (for threefold rule)

	if (move.size() < 4 || move.size() > 5) { // not needed ?
		  throw std::invalid_argument("Invalid move format");
	}

	int fromRow = move[1] - '1'; // 1 because the board's first index is 0
	int toRow = move[3] - '1';
	int fromCol = move[0] - 'a';
	int toCol = move[2] - 'a';
	std::string newPos = move[2] + std::to_string(move[3] - '0');

	// record when a piece is taken
	if (board[toRow][toCol] || board[fromRow][fromCol]->getType() == "Pawn") sinceTakeOrPawnMove = 0;
	else if (board[fromRow][fromCol]->color == "black") sinceTakeOrPawnMove++; // a complete move happens once a black piece moves

	if (move.size() == 5) {
		std::string color = board[fromRow][fromCol]->color;

		char promo = move[4];
		switch (promo) {
			case 'k':
				board[toRow][toCol] = new Knight(newPos, color);
				break;
			case 'r':
				board[toRow][toCol] = new Rook(newPos, color);
				break;
			case 'b':
				board[toRow][toCol] = new Bishop(newPos, color);
				break;
			case 'q':
				board[toRow][toCol] = new Queen(newPos, color);
				break;
		}
	} else {
		Piece* movingPiece = board[fromRow][fromCol];

		if (movingPiece->getType() == "King") { // check for castling
			if (move == "e1g1") { // white, kingside
				// move rook from h1 to f1
				Piece* rook = board[0][7];
				board[0][5] = rook;
				rook->position = "f1";
				board[0][7] = nullptr;
			} else if (move == "e1c1") { // white, queenside
				// move rook from a1 to d1
				Piece* rook = board[0][0];
				board[0][3] = rook;
				rook->position = "d1";
				board[0][0] = nullptr;
			} else if (move == "e8g8") { // black, kingside
				// move rook from h8 to f8
				Piece* rook = board[7][7];
				board[7][5] = rook;
				rook->position = "f8";
				board[7][7] = nullptr;
			} else if (move == "e8c8") { // black, queenside
				// move rook from a8 to d8
				Piece* rook = board[7][0];
				board[7][3] = rook;
				rook->position = "d8";
				board[7][0] = nullptr;
			}
		} else if (movingPiece->getType() == "Pawn") { // check for en passant
			if (toCol != fromCol && board[toRow][toCol] == nullptr) {
				// we assume that all other conditions (latest move was the pawn to be taken moving 2 rows) are satisfied (otherwise program would not be called by referee)
				board[fromRow][toCol] = nullptr;
			}
		}
		
		// move the piece
		board[toRow][toCol] = movingPiece;
		movingPiece->position = newPos;
	}
    board[fromRow][fromCol] = nullptr;
	moveHistory.push_back(move); // update move history 
	lastMove = move;
}

void Board::applyMoveHistory(const std::vector<std::string>& moveHistory) {
	if (moveHistory.size() % 2 == 1) ourColor = "black";

    for (const auto& move : moveHistory) applyMove(move);
}

void Board::undoLastMove() {
	// get the moved piece
	int fromRow = lastMove[1] - '1';
	int toRow = lastMove[3] - '1';
	int fromCol = lastMove[0] - 'a';
	int toCol = lastMove[2] - 'a';
	std::string toPos = lastMove[2] + std::to_string(lastMove[3] - '0');
	std::string fromPos = lastMove[0] + std::to_string(lastMove[1] - '0');
	Piece* movedPiece = board[toRow][toCol];

	// move the piece that just moved back to its original place
	if (lastMove.length() == 5) { // in case of promotion, demote the piece back to a pawn
		board[fromRow][fromCol] = new Pawn(fromPos, ourColor); // we only undo our moves, so ourColor
	} else {
		board[fromRow][fromCol] = movedPiece;
		movedPiece->position = fromPos;
	}

	// if a piece was taken, put it back
	std::string prevBoard = boardHistory.back();
	char prevPiece = prevBoard.at(toRow*8 + toCol);
	// determine the color of the taken piece
	std::string theirColor;
	if (ourColor == "white") theirColor = "black";
	else theirColor = "white";
	// return the piece to the board if needed
	if (prevPiece == ' ') { // no piece was taken
		board[toRow][toCol] = nullptr;
	}
	else if (prevPiece == 'p' || prevPiece == 'P') board[toRow][toCol] = new Pawn(toPos, theirColor);
	else if (prevPiece == 'r' || prevPiece == 'R') board[toRow][toCol] = new Rook(toPos, theirColor);
	else if (prevPiece == 'n' || prevPiece == 'N') board[toRow][toCol] = new Knight(toPos, theirColor);
	else if (prevPiece == 'b' || prevPiece == 'B') board[toRow][toCol] = new Bishop(toPos, theirColor);
	else if (prevPiece == 'q' || prevPiece == 'Q') board[toRow][toCol] = new Queen(toPos, theirColor);

	// check for an en passant take
	if (movedPiece->getType() == "Pawn" && toCol != fromCol && board[toRow][toCol] == nullptr) {
		// the pawn moved diagonally to a spot with no piece, so a pawn was taken en passant
		board[fromRow][toCol] = new Pawn(lastMove[2] + std::to_string(lastMove[1] - '0'), theirColor);
	}

	// if castling, move the rook back as well
	if (movedPiece->getType() == "King" && abs(toCol - fromCol) == 2) {
		if (lastMove == "e1g1") { // white, kingside
			Piece* rook = board[0][5];
			board[0][7] = rook;
			rook->position = "h1";
			board[0][5] = nullptr;
		} else if (lastMove == "e1c1") { // white, queenside
			Piece* rook = board[0][3];
			board[0][0] = rook;
			rook->position = "a1";
			board[0][3] = nullptr;
		} else if (lastMove == "e8g8") { // black, kingside
			Piece* rook = board[7][5];
			board[7][7] = rook;
			rook->position = "h8";
			board[7][5] = nullptr;
		} else if (lastMove == "e8c8") { // black, queenside
			Piece* rook = board[7][3];
			board[7][0] = rook;
			rook->position = "a8";
			board[7][3] = nullptr;
		}
	}
	
	if (!moveHistory.empty()) { 
        moveHistory.pop_back(); // Remove the last move from history
		if (moveHistory.size() == 0) lastMove = ""; // in case we are undoing the very first move
        else lastMove = moveHistory.back(); // new lastMove
	}
	
	boardHistory.pop_back(); // remove the status of the board
}

void Board::changeColor() {
	if (ourColor == "white") ourColor = "black";
	else ourColor = "white";
}

void Board::printBoard() const {
	std::cout << "  A  B  C  D  E  F  G  H  " << std::endl; // label columns
	std::cout << "  ------------------------  " << std::endl;
	for (int i = BOARD_SIZE - 1; i >= 0; i--) {
		std::cout << i + 1 << "|"; // numbering rows
		for (int j = 0; j < 8; j++) {
			if (board[i][j]) {
				if (board[i][j]->getType() == "Knight") std::cout << "N" << board[i][j]->color[0] << "|";
				else std::cout << board[i][j]->getType()[0] << board[i][j]->color[0] << "|";
			} else {
				if (i % 2 == j % 2) std::cout << "..|"; // dark squares
				else std::cout << "  |"; // light squares
			}
		}
		std::cout << i + 1 << std::endl;
	std::cout << "  ------------------------  " << std::endl; // separate rows
	}
	std::cout<<"  A  B  C  D  E  F  G  H  \n"<<std::endl;
}

Piece* Board::getPieceAt(int row, int col) const {
	return board[row][col];
}

std::string Board::boardStatus() const {
	std::string res = "";
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			if (board[i][j] == nullptr) {
				res += " ";
			} else {
				char add;
				if (board[i][j]->getType() == "Knight") add = 'N';
				else add = board[i][j]->getType()[0]; // first character of the piece type (a capital letter)

				if (board[i][j]->color == "white") add = std::tolower(add); // lowercase letters for white pieces

				res += add;
			}
		}
	}

	return res;
}

std::string Board::boardAfterMove(std::string move) { // similar to applyMove, but we do not actually change the board
	int fromRow = move[1] - '1';
	int toRow = move[3] - '1';
	int fromCol = move[0] - 'a';
	int toCol = move[2] - 'a';

	int idxFrom = fromRow*8 + fromCol;
	int idxTo = toRow*8 + toCol;

	std::string res = boardHistory.back();

	res.replace(idxFrom, 1, " "); // the from cell will be empty

	if (move.size() == 5) { // for promotions we replace the piece representation to a different letter
		if (move[4] == 'k') {
			if (ourColor == "white") res.replace(idxTo, 1, "n");
			else res.replace(idxTo, 1, "N");
		}
		else {
			if (ourColor == "white") res.replace(idxTo, 1, 1, move[4]);
			else res.replace(idxTo, 1, 1, std::toupper(move[4]));
		}
	} else {
		Piece* movingPiece = board[fromRow][fromCol];

		if (movingPiece->getType() == "King") { // check for castling
			if (move == "e1g1") { // white, kingside
				// rook from h1 to f1
				res.replace(7, 1, " ");
				res.replace(5, 1, "r");
			} else if (move == "e1c1") { // white, queenside
				// rook from a1 to d1
				res.replace(0, 1, " ");
				res.replace(3, 1, "r");
			} else if (move == "e8g8") { // black, kingside
				// rook from h8 to f8
				res.replace(63, 1, " ");
				res.replace(61, 1, "R");
			} else if (move == "e8c8") { // black, queenside
				// rook from a8 to d8
				res.replace(56, 1, " ");
				res.replace(59, 1, "R");
			}
		} else if (movingPiece->getType() == "Pawn") { // check for en passant
			// we assume that the mmove is valid (all en passant conditions are met)
			if (toCol != fromCol && board[toRow][toCol] == nullptr) {
				// a pawn will be taken en passant
				res.replace(fromRow*8 + toCol, 1, " ");
			}
		}
		
		// move the piece
		if (ourColor == "white") res.replace(idxTo, 1, 1, std::tolower(movingPiece->getType()[0]));
		else res.replace(idxTo, 1, 1, movingPiece->getType()[0]);
	}
    
	return res;
}

int Board::countMyPieces() const {
    int count = 0;
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            Piece* piece = getPieceAt(row, col);
            if (piece && piece->color == ourColor) {
                count++;
            }
        }
    }
    return count;
}

int Board::countTheirPieces() const {
    int count = 0;
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            Piece* piece = getPieceAt(row, col);
            if (piece && piece->color != ourColor) {
                count++;
            }
        }
    }
    return count;
}