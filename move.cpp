#include "move.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cmath>
#include <algorithm>

// first we initialize Move object with the current board state
// and collect all pieces of our player's color 

Move::Move(const Board& b, std::vector<std::string> moveHistory) : board(b), moveHistory(moveHistory) {
    collectPieces();
}

// now collect all pieces of our color from the board
void Move::collectPieces() {
    for (int row = 0; row < Board::BOARD_SIZE; ++row) {
        for (int col = 0; col < Board::BOARD_SIZE; ++col) {
            // Get piece at the current position.
            Piece* piece = board.getPieceAt(row, col);

            // If the piece exists + its color matches ourColor, add it to myPieces, its color isn't ourColor add to theirPieces
            if (piece) {
                if (piece->color == board.ourColor) myPieces.push_back(piece);
                else theirPieces.push_back(piece);
            }
        }
    }
}

// Generate a random valid move for our player's color.
std::string Move::generateRandomMove() {
    // This should never happen BUT in case, if no pieces available, throw an error
    if (myPieces.empty()) {
        throw std::runtime_error("No pieces available for the player.");
    }

    // Seed the random number generator for selecting pieces and moves.
    std::srand(std::time(0));

    while (true) {
        // random piece from our pieces 
        Piece* piece = myPieces[std::rand() % myPieces.size()];

        // get all possible moves for the selected piece
        std::vector<std::string> movesAll = piece->possibleMoves();

        // filter out illegal moves
        std::vector<std::string> moves = filterIllegal(movesAll, piece); // avoidDraw dafault (false), otherwise can lead to an infinite loop (when only a draw-causing move is possible)

        // If the piece has any valid moves, pick one randomly and return it
        if (!moves.empty()) {
            return piece->position + moves[std::rand() % moves.size()];
        }
        // If the piece has no moves loop continues to try another piece 
    
    }
}

std::string Move::randomSlightlySmarter(bool causeDraw, bool avoidDraw) {
    if (causeDraw && avoidDraw) { // cannot happen
        throw std::runtime_error("Cannot avoid and cause a draw simultaneously");
    }

    std::vector<std::string> moves = allPossibleMoves();
    std::vector<std::string> filteredMoves; 

    // try to win
    for (const std::string& m : moves){
        // ultimate goal is checkmate
        if (checkmate(m)){
            return m;
        }

        //handling the repetition - non-immediate draw (threefold)
        std::string stateAfterMove = board.boardAfterMove(m);
        bool isRepeat = std::count(board.boardHistory.begin(), board.boardHistory.end(), stateAfterMove) > 1;

        //How we will handle draw conditions
        if (causeDraw && draw(m)) {
            return m; //we prefer moves that intentionally cause a draw

        } else if (avoidDraw && !draw(m) && !isRepeat) {
            filteredMoves.push_back(m); //these are moves that avoid draws + repetitions

        } else if (!avoidDraw && !isRepeat) {
            filteredMoves.push_back(m); //these only avoid repetitions
        }
    } 
    
    //if filtered moves exist, pick one randomly
    if (!filteredMoves.empty()) {
        std::srand(std::time(0));
        return filteredMoves[std::rand() % filteredMoves.size()];
    }

    //fallback to any move if no filtered moves are available
    std::srand(std::time(0));
    return moves[std::rand() % moves.size()];
}

std::vector<std::string> Move::allPossibleMoves() {
    std::vector<std::string> res = {};

    for (Piece* piece : myPieces) {
        std::vector<std::string> filtered = filterIllegal(piece->possibleMoves(), piece);
        for (std::string to : filtered) {
            res.push_back(piece->position + to);
        }
    }

    return res;
}

std::vector<std::string> Move::filterIllegal(std::vector<std::string> moves, Piece* piece) {
    std::vector<std::string> res = {};

    for (std::string move : moves) {
        int rowFrom = piece->position[1] - '1';
        int colFrom = piece->position[0] - 'a';
        int rowTo = move[1] - '1';
        int colTo = move[0] - 'a';


        /* CAPTURING OUR OWN PIECE */ 

        if (board.getPieceAt(rowTo, colTo) != nullptr && board.getPieceAt(rowTo, colTo)->color == board.ourColor) { // can't take our own piece
            continue;
        }


        /* CAPTURING A KING */ 

        if (board.getPieceAt(rowTo, colTo) != nullptr && board.getPieceAt(rowTo, colTo)->getType() == "King") { // can't take opponent's king
            continue;
        }


        /* SPECIFICS FOR PAWNS */

        if (piece->getType() == "Pawn") {
            if (abs(rowFrom - rowTo) == 2) { // 2-step move only possible if no piece is between
                if (board.ourColor == "white" && board.getPieceAt(rowFrom + 1, colFrom) != nullptr ||
                    board.ourColor == "black" && board.getPieceAt(rowFrom - 1, colFrom) != nullptr) continue;
            }

            if (colFrom != colTo) { // non-trivial pawn move
                // check if can take en passant - possible if the target cell is not nullptr
                // playing white, we need: go from row 5 (to 6), columns change by one, a pawn at rowFrom and colTo, that pawn was the last to move and went from row 7 to 5
                // playing black, we need: go from row 4 (to 3), columns change by one, a pawn at rowFrom and colTo, that pawn was the last to move and went from row 2 to 4
                int lastRowFrom = board.lastMove[1] - '1';
                int lastRowTo = board.lastMove[3] - '1';
                int lastColFrom = board.lastMove[0] - 'a';
                int lastColTo = board.lastMove[2] - 'a';
                
                if (board.getPieceAt(rowTo, colTo) == nullptr && // otherwise the move is valid - we can take the piece regularly
                    // not valid if en passant conditions not verified
                    !(board.ourColor == "white" &&
                    rowFrom == 4 &&
                    colFrom != colTo &&
                    board.getPieceAt(rowFrom, colTo) != nullptr && // check for nullptr first to avoid segfault with '->getType()'
                    board.getPieceAt(rowFrom, colTo)->getType() == "Pawn" && // need to check type and not only lastMove (other pieces can also go x7x5)
                    lastRowFrom == 6 && lastRowTo == 4 && lastColFrom == lastColTo && lastColTo == colTo) &&
                    !(board.ourColor == "black" &&
                    rowFrom == 3 &&
                    colFrom != colTo &&
                    board.getPieceAt(rowFrom, colTo) != nullptr && // check for nullptr first to avoid segfault with '->getType()'
                    board.getPieceAt(rowFrom, colTo)->getType() == "Pawn" && // need to check type and not only lastMove (other pieces can also go x2x4)
                    lastRowFrom == 1 && lastRowTo == 3 && lastColFrom == lastColTo && lastColTo == colTo)) {
                    // en passant move not allowed and can't take directly
                    continue;
                }
            } else if (board.getPieceAt(rowTo, colTo) != nullptr) continue; // cannot take when moving vertically
        }


        /* BLOCKING PIECES */

        // check if a piece in the way (relevant for Rooks, Bishops, Queens)
        bool allowed = true;
        if (piece->getType() == "Rook" || piece->getType() == "Bishop" || piece->getType() == "Queen") {
            // determine direction of the move (horizontal, veritcal or diagonal)
            int rowSign = 1;
            int colSign = 1;
            if (rowTo < rowFrom) rowSign = -1;
            else if (rowTo == rowFrom) rowSign = 0;
            if (colTo < colFrom) colSign = -1;
            else if (colTo == colFrom) colSign = 0;

            int r = rowFrom;
            int c = colFrom;
            while (r != rowTo || c != colTo) {
                r += rowSign;
                c += colSign;

                if (board.getPieceAt(r, c) != nullptr) { // a piece is in the way - not attacked/allowed
                    if (board.getPieceAt(r, c)->color == board.ourColor || // our piece is blocking (or trying to take our piece)
                        r != rowTo || c != colTo) { // opponent's piece is blocking unless destination reached
                        allowed = false;
                        break; // all squares after also blocked by that piece
                    }
                }
            }
        }
        if (!allowed) continue;


        /* SPECIFICS FOR CASTLING */

        if (piece->getType() == "King" && abs(colFrom - colTo) == 2) { // attempt castling
            // first check no pieces between king and rook
            if (colTo == 2) { // queenside
                if (board.getPieceAt(rowFrom, 1) != nullptr || // piece at b1/b8
                    board.getPieceAt(rowFrom, 2) != nullptr || // piece at c1/d8
                    board.getPieceAt(rowFrom, 3) != nullptr) { // piece at c1/d8
                    // castling blocked
                    continue;
                }
            } else { // kingside
                if (board.getPieceAt(rowFrom, 5) != nullptr || // piece at f1/f8
                    board.getPieceAt(rowFrom, 6) != nullptr) { // piece at g1/g8
                    // castling blocked
                    continue;
                }
            }

            // then check first move for king and rook and if rook exists (i.e. not taken by opponent prior)
            std::string rookPos;
            if (move == "g1") rookPos = "h1";
            else if (move == "c1") rookPos = "a1";
            else if (move == "g8") rookPos = "h8";
            else if (move == "c8") rookPos = "a8";

            // go through move history to check if the king or rook has moved prior (and possibly came back to original spot) or rook was taken
            bool canCastle = true;
            for (std::string priorMove : board.getMoveHistory()) {
                if (priorMove.substr(0, 2) == rookPos ||            // rook moved prior
                    priorMove.substr(2, 2) == rookPos ||            // rook taken (or moved and another piece went to its place)
                    priorMove.substr(0, 2) == piece->position) {    // king moved prior
                    canCastle = false;
                    break;
                }
            }
            if (!canCastle) continue; // castling forbidden

            // castling also not allowed if the cells the king crosses (d1, f1, d8, or f8) are threatened
            int colCross = (colFrom + colTo)/2; // the col between e and the king's column after the move
            // we check if board[rowFrom, colCross] is threatened
            bool threat = false;
            for (Piece* p : theirPieces) {
                // position of current piece
                int currRow = p->position[1] - '1';
                int currCol = p->position[0] - 'a';

                if (p->getType() == "King") { // in this case the king will also be in check after castling (?)
                    // threatens the cell if same row and 1 away col, same col and 1 away row, or diagonally (1 away row and 1 away col)
                    if (abs(rowFrom - currRow) <= 1 &&
                        abs(colCross - currCol) <= 1) {
                        threat = true;
                        break;
                    }
                } else if (p->getType() == "Pawn") { // 1 cell away from a pawn diagonally (also depends on color)
                    if (abs(colCross - currCol) == 1 &&
                        (board.ourColor == "white" && currRow == rowFrom + 1 ||
                        board.ourColor == "black" && currRow == rowFrom - 1)) {
                        threat = true;
                        break;
                    }
                } else if (p->getType() == "Knight") { // the horizontal (col) and vertical (row) distances are 1 and 2 or 2 and 1
                    int dRow = abs(rowFrom - currRow);
                    int dCol = abs(colCross - currCol);
                    if (dRow == 1 && dCol == 2 ||
                        dRow == 2 && dCol == 1) {
                        threat = true;
                        break;
                    }
                } else {                                                                 // rooks, bishops, queens
                    bool noLine = currRow != rowFrom && currCol != colCross;             // no vertical or horizontal line
                    bool noDiagonal = abs(currRow - rowFrom) != abs(currCol - colCross); // no diagonal line
                    if (p->getType() == "Rook" && noLine ||
                        p->getType() == "Bishop" && noDiagonal ||
                        p->getType() == "Queen" && noLine && noDiagonal) continue; // current piece cannot be checking the king

                    // check the line between current piece and the cell
                    int rowSign = 1;
                    int colSign = 1;
                    if (rowFrom < currRow) rowSign = -1;
                    else if (rowFrom == currRow) rowSign = 0;
                    if (colCross < currCol) colSign = -1;
                    else if (colCross == currCol) colSign = 0;
                    // rowSign and colSign are how we 'increment' the current position towards the cell (diagonally if rowSign != 0 and colSign != 0, vertically/horizontally otherwise)

                    bool inCheck = true;

                    currRow += rowSign;
                    currCol += colSign;

                    while (currRow != rowFrom || currCol != colCross) {
                        if (board.getPieceAt(currRow, currCol) != nullptr) {
                            // there is a piece blocking the check
                            inCheck = false;
                            break;
                        }

                        currRow += rowSign;
                        currCol += colSign;
                    }

                    if (inCheck) {
                        threat = true;
                        break;
                    }
                }
            }
            if (threat) continue; // the cell is threatened - no castling allowed

            // lastly, castling not allowed if king is in check (or will be in check) - filtered out in ESCAPE CHECK (and AVOID CHECK)
        }


        /* ESCAPE CHECK */

        // find our king
        Piece* king;
        for (Piece* p : myPieces) {
            if (p->getType() == "King") {
                king = p;
                break;
            }
        }
        // position of the king
        int kingRow = king->position[1] - '1';
        int kingCol = king->position[0] - 'a';

        // if we are in check, move only legal if it blocks, takes checking piece (if there is only 1), or king moves away
        std::vector<Piece*> checkedBy;
        for (Piece* p : theirPieces) {
            // position of current piece
            int currRow = p->position[1] - '1';
            int currCol = p->position[0] - 'a';

            // our king is in check if:
            if (p->getType() == "King") { // cannot be checked by a king, otherwise opponent made an illegal move prior
                continue;
            } else if (p->getType() == "Pawn") { // king is 1 cell away from a pawn diagonally (also depends on color)
                if (abs(kingCol - currCol) == 1 &&
                    (board.ourColor == "white" && currRow == kingRow + 1 ||
                     board.ourColor == "black" && currRow == kingRow - 1)) {
                    checkedBy.push_back(p);
                }
            } else if (p->getType() == "Knight") { // the horizontal (col) and vertical (row) distances are 1 and 2 or 2 and 1
                int dRow = abs(kingRow - currRow);
                int dCol = abs(kingCol - currCol);
                if (dRow == 1 && dCol == 2 ||
                    dRow == 2 && dCol == 1) {
                    checkedBy.push_back(p);
                }
            } else {                                                                // rooks, bishops, queens
                bool noLine = currRow != kingRow && currCol != kingCol;             // no vertical or horizontal line
                bool noDiagonal = abs(currRow - kingRow) != abs(currCol - kingCol); // no diagonal line
                if (p->getType() == "Rook" && noLine ||
                    p->getType() == "Bishop" && noDiagonal ||
                    p->getType() == "Queen" && noLine && noDiagonal) continue; // current piece cannot be checking the king

                // check the line between current piece and the king's future position
                int rowSign = 1;
                int colSign = 1;
                if (kingRow < currRow) rowSign = -1;
                else if (kingRow == currRow) rowSign = 0;
                if (kingCol < currCol) colSign = -1;
                else if (kingCol == currCol) colSign = 0;
                // rowSign and colSign are how we 'increment' the current position towards the king's position (diagonally if rowSign != 0 and colSign != 0, vertically/horizontally otherwise)

                bool inCheck = true;

                currRow += rowSign;
                currCol += colSign;

                while (currRow != kingRow || currCol != kingCol) {
                    if (board.getPieceAt(currRow, currCol) != nullptr) {
                        // there is a piece blocking the check
                        inCheck = false;
                        break;
                    }

                    currRow += rowSign;
                    currCol += colSign;
                }

                if (inCheck) checkedBy.push_back(p);
            }
        }
        if (checkedBy.size() != 0) { // our king is in check
            // caslting is illegal
            if (piece->getType() == "King" && abs(colFrom - colTo) == 2) continue;
            
            // now we see if the move is going to get rid of the check (we do not care if it also opens a new check, that's determined in the next section)
            bool escaped; // check escaped for each checking piece - if false for a piece, then illegal move

            for (Piece* p : checkedBy) {
                escaped = false;

                // position of current piece
                int currRow = p->position[1] - '1';
                int currCol = p->position[0] - 'a';
                if (currRow == rowTo && currCol == colTo) { // take the checking piece
                    escaped = true;
                } else if (piece->getType() == "King") { // the kings moves away
                    if (p->getType() == "Pawn") { // does not attack squares right next to each other, so moving the king escapes check
                        escaped = true;
                    } else if (p->getType() == "Knight") { // only way to still be in check is if dRow -> dCol and dCol -> dRow
                        if (abs(kingRow - currRow) != abs(colTo - currCol) ||
                            abs(kingCol - currCol) != abs(rowTo - currRow)) escaped = true;
                    } else if (p->getType() == "Rook") { // still in check if moving along the attacked line or being right next to the rook and moving diagonally (to the rook's row/col)
                        escaped = true;

                        if (rowTo == currRow || colTo == currCol) escaped = false;
                    } else if (p->getType() == "Bishop") { // still in check only if moving along the attacked diagonal
                        int rowSign = 1;
                        int colSign = 1;
                        if (kingRow < currRow) rowSign = -1;
                        if (kingCol < currCol) colSign = -1;

                        escaped = true;

                        if (kingRow + rowSign == rowTo && kingCol + colSign == colTo ||
                            kingRow - rowSign == rowTo && kingCol - colSign == colTo) escaped = false;
                    } else { // checked by a queen
                        escaped = true;

                        int rowSign = 1;
                        int colSign = 1;
                        if (kingRow < currRow) rowSign = -1;
                        else if (kingRow == currRow) rowSign = 0;
                        if (kingCol < currCol) colSign = -1;
                        else if (kingCol == currCol) colSign = 0;

                        int dRow = abs(rowTo - currRow);
                        int dCol = abs(colTo - currCol);

                        if (kingRow + rowSign == rowTo && kingCol + colSign == colTo || // moving along the attacked line/diagonal towards the piece
                            kingRow - rowSign == rowTo && kingCol - colSign == colTo || // moving along the attacked line/diagonal away from the piece
                            dRow <= 1 && dCol <= 1) { // if standing right next to the queen, can be in check after not moving away (differences > 1)
                            escaped = false;
                        }
                    }
                } else { // blocking the check
                    if (p->getType() != "Pawn" && p->getType() != "Knight") { // otherwise the check cannot be blocked
                        // the checking piece is a rook, bishop, or queen

                        int rowSign = 1;
                        int colSign = 1;
                        if (kingRow < currRow) rowSign = -1;
                        else if (kingRow == currRow) rowSign = 0;
                        if (kingCol < currCol) colSign = -1;
                        else if (kingCol == currCol) colSign = 0;

                        while (currRow != kingRow || currCol != kingCol) {
                            currRow += rowSign;
                            currCol += colSign;

                            if (currRow == rowTo && currCol == colTo) { // this piece will block the check
                                escaped = true;
                                break;
                            }
                        }
                    }
                }

                if (!escaped) break; // at least one check not escaped - invalid move
            }

            if (!escaped) continue;
        }

        /* AVOID CHECK */

        // a move that opens a check or king moving into check is not allowed
        bool makesCheck = false;
        if (piece->getType() == "King") { // see if we move into check
            for (Piece* p : theirPieces) {
                makesCheck = false;

                // position of current piece
                int currRow = p->position[1] - '1';
                int currCol = p->position[0] - 'a';

                // we are taking that piece - no check
                if (currRow == rowTo && currCol == colTo) continue;

                // the king will be in check if:
                if (p->getType() == "Pawn") { // king is 1 cell away from a pawn diagonally (also depends on color)
                    if (abs(colTo - currCol) == 1 &&
                        (board.ourColor == "white" && currRow == rowTo + 1 ||
                         board.ourColor == "black" && currRow == rowTo - 1)) {
                        makesCheck = true;
                        break;
                    }
                } else if (p->getType() == "Knight") { // the horizontal (col) and vertical (row) distances are 1 and 2 or 2 and 1
                    int dRow = abs(rowTo - currRow);
                    int dCol = abs(colTo - currCol);
                    if (dRow == 1 && dCol == 2 ||
                        dRow == 2 && dCol == 1) {
                        makesCheck = true;
                        break;
                    }
                } else if (p->getType() == "King") { // row, column, or diagonal distance is 0
                    if (abs(rowTo - currRow) <= 1 &&
                        abs(colTo - currCol) <= 1) {
                        makesCheck = true;
                        break;
                    }
                } else { // rooks, bishops, queens
                    bool noLine = currRow != rowTo && currCol != colTo; // no vertical or horizontal line
                    bool noDiagonal = abs(currRow - rowTo) != abs(currCol - colTo); // no diagonal line
                    if (p->getType() == "Rook" && noLine ||
                        p->getType() == "Bishop" && noDiagonal ||
                        p->getType() == "Queen" && noLine && noDiagonal) continue; // current piece cannot check the king's new position

                    // check the line between current piece and the king's future position
                    int rowSign = 1;
                    int colSign = 1;
                    if (rowTo < currRow) rowSign = -1;
                    else if (rowTo == currRow) rowSign = 0;
                    if (colTo < currCol) colSign = -1;
                    else if (colTo == currCol) colSign = 0;
                    // rowSign and colSign are how we 'increment' the current position towards the king's position (diagonally if rowSign != 0 and colSign != 0, vertically/horizontally otherwise)

                    makesCheck = true;

                    currRow += rowSign;
                    currCol += colSign;

                    while (currRow != rowTo || currCol != colTo) {
                        // king can't make the move, the square is attacked by p
                        if (currRow == rowFrom && currCol == colFrom) break;
                        
                        // there is a piece blocking the check
                        if (board.getPieceAt(currRow, currCol) != nullptr) {
                            makesCheck = false;
                            break;
                        }

                        currRow += rowSign;
                        currCol += colSign;
                    }

                    if (makesCheck) break; // no need to look at other pieces
                }
            }
        } else { // see if we open a check
            // we already have our king's position from the 'escaping check' section

            for (Piece* p : theirPieces) {
                // if we were escaping check by this piece, our move is ok
                if (std::find(checkedBy.begin(), checkedBy.end(), p) != checkedBy.end()) continue;

                // see if, after the move, this piece checks the king (this happens when the piece that moves was blocking a check)

                if (p->getType() == "Pawn" || p->getType() == "Knight" || p->getType() == "King") continue; // a check from these could not have been blocked

                // position of current piece
                int currRow = p->position[1] - '1';
                int currCol = p->position[0] - 'a';

                bool noLine = currRow != kingRow && currCol != kingCol; // no vertical or horizontal line
                bool noDiagonal = abs(kingCol - currCol) != abs(kingRow - currRow); // no diagonal line
                if (p->getType() == "Rook" && noLine ||
                    p->getType() == "Bishop" && noDiagonal ||
                    p->getType() == "Queen" && noLine && noDiagonal) continue; // current piece cannot check the king

                // check the line between current piece and the king
                int rowSign = 1;
                int colSign = 1;
                if (kingRow < currRow) rowSign = -1;
                else if (kingRow == currRow) rowSign = 0;
                if (kingCol < currCol) colSign = -1;
                else if (kingCol == currCol) colSign = 0;
                // rowSign and colSign are how we 'increment' the current position towards the king's position (diagonally if rowSign != 0 and colSign != 0, vertically/horizontally otherwise)

                makesCheck = true;

                // start checking the path from p to the king
                currRow += rowSign;
                currCol += colSign;

                while (currRow != kingRow || currCol != kingCol) {
                    if (currCol == colTo && currRow == rowTo ||             // moving piece will still be blocking the check
                        (board.getPieceAt(currRow, currCol) != nullptr &&
                         (currRow != rowFrom || currCol != colFrom))) {     // another piece in the way
                        makesCheck = false;
                        break;
                    }

                    currRow += rowSign;
                    currCol += colSign;
                }

                if (makesCheck) break; // no need to look further
            }
        }
        if (makesCheck) continue;
        // this move was not flagged at any stage - it is a valid move
        res.push_back(move);
    }

    return res;
}


/** TACTICAL MOVES **/

bool Move::draw(std::string move) {
    int rowFrom = move[1] - '1';
    int colFrom = move[0] - 'a';
    int rowTo = move[3] - '1';
    int colTo = move[2] - 'a';

    // dead position if we only have a king OR they had a king and something, which we took (and we have k+n or k+b)
    if (myPieces.size() == 1) { // no need to check the type, 1 piece is always the king
        // dead position if we took one of their pieces (that prevented dead position prior)
        if (theirPieces.size() == 2) { // they have a king and something
            // move leads to dead position if we took the non-King piece
            if (board.getPieceAt(rowTo, colTo)) return true;
        } else if (theirPieces.size() == 3) {
            // their 2 pieces other than the king
            std::vector<Piece*> pcs;
            for (Piece* p : theirPieces) {
                if (p->getType() != "King") pcs.push_back(p);
            }

            // they had king, bishop, another piece - dead position if we take the other piece
            if (pcs[0]->getType() == "Bishop" && pcs[1]->position == move.substr(2, 2) ||
                pcs[1]->getType() == "Bishop" && pcs[0]->position == move.substr(2, 2)) return true;

            // they had king, knight, another piece - dead position if we take the other piece
            if (pcs[0]->getType() == "Knight" && pcs[1]->position == move.substr(2, 2) ||
                pcs[1]->getType() == "Knight" && pcs[0]->position == move.substr(2, 2)) return true;
        }
    } else if (theirPieces.size() == 2 && board.getPieceAt(rowTo, colTo)) { // they now only have a king (we took the other piece)
        // no need to check k+k, done prior (as myPieces.size() == 1 in that case)
        // only way to have dead position is if we have k+n or k+b
        if (myPieces.size() == 2) {
            // check if we have a bishop or a knight, then dead position
            if (myPieces.at(0)->getType() == "Bishop" || myPieces.at(1)->getType() == "Bishop" ||
                myPieces.at(0)->getType() == "Knight" || myPieces.at(1)->getType() == "Knight") return true;
        }
    }

    // 50-move
    // can happen if our move completes a move in the game - only if we are playing black
    if (board.sinceTakeOrPawnMove == 49 && board.ourColor == "black") {
        // draw if we did not take a piece and did not move a pawn
        if (board.getPieceAt(rowTo, colTo) == nullptr && board.getPieceAt(rowFrom, colFrom)->getType() != "Pawn") return true;
    }

    // stalemate
    if (nowhereToGo(move) && !check(move)) return true; // XXX

    // threefold
    std::string stateAfter = board.boardAfterMove(move);
    if (std::count(board.boardHistory.begin(), board.boardHistory.end(), stateAfter) == 3) return true; // this will be the 3rd appearance of this board

    return false;
}

bool Move::check(std::string move) {
    int rowFrom = move[1] - '1';
    int colFrom = move[0] - 'a';
    int rowTo = move[3] - '1';
    int colTo = move[2] - 'a';

    int kingRow, kingCol;
    for (Piece* p : theirPieces) {
        if (p->getType() == "King") {
            kingRow = p->position[1] - '1';
            kingCol = p->position[0] - 'a';
            break;
        }
    }

    // adjust the type in case of promotion
    std::string movedPieceType = board.getPieceAt(rowFrom, colFrom)->getType();
    if (move.size() == 5) {
        switch (move.at(4)) {
            case 'r':
                movedPieceType = "Rook";
                break;
            case 'k':
                movedPieceType = "Knight";
                break;
            case 'b':
                movedPieceType = "Bishop";
                break;
            case 'q':
                movedPieceType = "Queen";
                break;
        }
    }

    // moved piece checks
    if (movedPieceType == "Pawn") {
        // if their king is exactly one cell away diagonally
        if (board.ourColor == "white" && rowTo + 1 == kingRow && abs(colTo - kingCol) == 1) return true;
        if (board.ourColor == "black" && rowTo - 1 == kingRow && abs(colTo - kingCol) == 1) return true;
    } else if (movedPieceType == "Knight") {
        // the horizontal and vertical distances are 1 and 2 or 2 and 1
        int dRow = abs(rowTo - kingRow);
        int dCol = abs(colTo - kingCol);
        if (dRow == 1 && dCol == 2 ||
            dRow == 2 && dCol == 1) return true;
    } else if (movedPieceType != "King") { // bishop, rook, or queen
        bool line = kingRow == rowTo || kingCol == colTo;               // vertical or horizontal line
        bool diagonal = abs(kingRow - rowTo) == abs(kingCol - colTo);   // diagonal line
        if (movedPieceType == "Rook" && line ||
            movedPieceType == "Bishop" && diagonal ||
            movedPieceType == "Queen" && line || diagonal) { // otherwise the piece cannot check their king
            
            // check the path between current piece and their king's position
            int rowSign = 1;
            int colSign = 1;
            if (rowTo > kingRow) rowSign = -1;
            else if (rowTo == kingRow) rowSign = 0;
            if (colTo > kingCol) colSign = -1;
            else if (colTo == kingCol) colSign = 0;
            // rowSign and colSign are how we 'increment' the current position towards their king's position (diagonally if rowSign != 0 and colSign != 0, vertically/horizontally otherwise)

            int currRow = rowTo + rowSign;
            int currCol = colTo + colSign;

            bool checkBlocked = false;

            while (currRow != kingRow || currCol != kingCol) {
                // there is a piece blocking the check
                if (board.getPieceAt(currRow, currCol) != nullptr) {
                    checkBlocked = true;
                    break;
                }

                currRow += rowSign;
                currCol += colSign;
            }

            if (!checkBlocked) return true;
        }
    }

    // moved piece was blocking a check
    for (Piece* piece : myPieces) {
        if (piece->position == move.substr(2, 0)) continue; // this is the piece that moved

        int pieceRow = piece->position[1] - '1';
        int pieceCol = piece->position[0] - 'a';

        // only a check by bishop, rook, queen can be 'unblocked'
        bool line = kingRow == pieceRow || kingCol == pieceCol;               // vertical or horizontal line
        bool diagonal = abs(kingRow - pieceRow) == abs(kingCol - pieceCol);   // diagonal line

        if (piece->getType() == "Rook" && line ||
            piece->getType() == "Bishop" && diagonal ||
            piece->getType() == "Queen" && line || diagonal) {
            
            // check the path between current piece and their king's position
            int rowSign = 1;
            int colSign = 1;
            if (pieceRow < kingRow) rowSign = -1;
            else if (pieceRow == kingRow) rowSign = 0;
            if (pieceCol < kingCol) colSign = -1;
            else if (pieceCol == kingCol) colSign = 0;
            // rowSign and colSign are how we 'increment' their king's position towards the piece's position (diagonally if rowSign != 0 and colSign != 0, vertically/horizontally otherwise)

            bool wasInPath = false; // the moved piece was in the path from the current piece and their king
            bool stillBlocked = false; // there is another piece blocking the path (other than the moved piece)

            int currRow = kingRow + rowSign;
            int currCol = kingCol + colSign;

            while (currRow != pieceRow || currCol != pieceCol) {
                if (board.getPieceAt(currRow, currCol) != nullptr) {
                    // check is still blocked if there are pieces between moved piece's old position and current piece
                    if (wasInPath) {
                        stillBlocked = true;
                        break;
                    }

                    // the moved piece was in the path from current piece to their king
                    if (currRow == rowFrom && currCol == colFrom) wasInPath = true;

                    // if the first blocking piece is not the moved piece, check could not have been 'unblocked'
                    if (!wasInPath) break;
                }

                currRow += rowSign;
                currCol += colSign;
            }

            if (wasInPath && !stillBlocked) return true;
        }
    }

    return false;
}

bool Move::checkmate(std::string move) {
    // chackmate if the move creates an inescapable check for opponent
    return check(move) && nowhereToGo(move);
}

bool Move::nowhereToGo(std::string move) {
    if (board.getMoveHistory().empty()) return false; // can't have no where to go with intial board
    // apply the move
    board.applyMove(move);
    board.changeColor();

    // a new move object
    moveHistory.push_back(move);
    Move newMove(board, moveHistory);
    // all possible move the opponent will have
    std::vector<std::string> moves = newMove.allPossibleMoves();

    // undo the move
    board.changeColor();
    board.undoLastMove();

    moveHistory.pop_back();

    return moves.size() == 0;
}

bool Move::isCapture(const std::string& move, const Board& board) {
    int toRow = move[3] - '1';
    int toCol = move[2] - 'a';
    Piece* targetPiece = board.getPieceAt(toRow, toCol);
    return targetPiece != nullptr;
}

/*
Opening Logic:
1. Analyze all possible moves that the program can make in the current position.
2. Compare the move history with the openings database to recognize if an opening is being played.
3. If an opening is recognized:
   - Use the next move from the opening sequence if it matches a possible move.
4. If no opening is detected or no matching move exists:
   - Fall back to the program’s existing logic
*/

std::string Move::suggestOpeningMove(const std::map<std::string, std::vector<std::string>>& openings) {
    // The first case should not happen, but we added it to handle all possible issues 
    if (openings.empty()) {
        std::cerr << "Error: Openings database is empty." << std::endl;
        //return randomSlightlySmarter(false, true); // Fallback
        return "";
    }

    // If the move history is empty, we decided to always start with the same opening: Queen's Gambit 
    if (moveHistory.empty()) {
        std::cerr << "Error: Move history is empty." << std::endl;
        std::srand(std::time(0));
        const auto& openingMoves = openings.at("Queen's Gambit"); // Default openning
        return openingMoves[0]; // Return the next move in the sequence
    }

    std::string openingName = detectOpening(moveHistory, openings);
    if (openingName != "No Opening Detected") {
        const auto& openingMoves = openings.at(openingName);

        if (moveHistory.size() < openingMoves.size()) {
            return openingMoves[moveHistory.size()]; // Return the next move in the sequence
        } else { // the opening is fully matched
            return ""; // Fallback
        }
    }

   // No opening detected 
    return ""; // Fallback 
}


// Detect the current opening based on move history

std::string Move::detectOpening(const std::vector<std::string>& moveHistory, const std::map<std::string, std::vector<std::string>>& openings) {
    // We go through our database of openings, and see whether the move in move history matches with the first move of an opening
    // If it is the case, the next move played is the following move in the detected opening
    for (const auto& [name, moves] : openings) {
        // Ensure moveHistory matches the beginning of the opening sequence
        if (moveHistory.size() <= moves.size() &&
            std::equal(moveHistory.begin(), moveHistory.end(), moves.begin())) {
            return name; // Match found
        }
    }

    return "No Opening Detected";
}
