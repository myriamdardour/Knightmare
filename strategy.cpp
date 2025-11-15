#include "strategy.h"
#include "board.h"
#include "move.h"
#include "pieces.h"
#include <unordered_map>
#include <algorithm>
#include <chrono>
#include <unordered_set>
#include <utility>

// to track runtime
std::chrono::time_point<std::chrono::high_resolution_clock> Strategy::startTime;

// Piece values: pawn = 1, knight = 3, bishop = 3, rook = 5, queen = 9, king = 1000
static const std::unordered_map<std::string, int> PIECE_VALUES = {
   {"Pawn", 1}, {"Knight", 3}, {"Bishop", 3}, {"Rook", 5}, {"Queen", 9}, {"King", 1000}
};

// Keep a record of the move sequence we are analyzing to avoid repeating combinations infinately many times using the board status
// when the status repeats, we have to quit as otherwise the analysis is the same - infinite loop
//std::vector<std::string> boardSequence; O(n) // original version, was less efficient
static std::unordered_set<std::string> boardStates; // O(1)

// This function gives a score to each position on the board for each pieces, indeed certain positions are prederred for pieces. 
int Strategy::piecePositionValue(Piece *piece, int row, int col, const Board &board) {
    // optimal position depends on color, so adjust row if needed
    bool isBlackPlayer = board.ourColor == "black";
    int adjustedRow = isBlackPlayer ? 7 - row : row;

    // tables for each piece type

    static const int knightTable[8][8] = {
        {-5, -4, -3, -3, -3, -3, -4, -5},
        {-4, -2,  0,  1,  1,  0, -2, -4},
        {-3,  0,  2,  3,  3,  2,  0, -3},
        {-3,  1,  3,  4,  4,  3,  1, -3},
        {-3,  1,  3,  4,  4,  3,  1, -3},
        {-3,  0,  2,  3,  3,  2,  0, -3},
        {-4, -2,  0,  1,  1,  0, -2, -4},
        {-5, -4, -3, -3, -3, -3, -4, -5}
    };

    static const int pawnTable[8][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {5, 5, 5, 5, 5, 5, 5, 5},
        {1, 1, 2, 3, 3, 2, 1, 1},
        {0, 0, 3, 5, 5, 3, 0, 0},
        {0, 0, 3, 5, 5, 3, 0, 0},
        {1, 1, 2, 3, 3, 2, 1, 1},
        {5, 5, 5, 5, 5, 5, 5, 5},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    static const int bishopTable[8][8] = {
        {-4, -3, -2, -2, -2, -2, -3, -4},
        {-3,  0,  0,  1,  1,  0,  0, -3},
        {-2,  0,  2,  2,  2,  2,  0, -2},
        {-2,  1,  2,  3,  3,  2,  1, -2},
        {-2,  1,  2,  3,  3,  2,  1, -2},
        {-2,  0,  2,  2,  2,  2,  0, -2},
        {-3,  0,  0,  1,  1,  0,  0, -3},
        {-4, -3, -2, -2, -2, -2, -3, -4}
    };

    static const int rookTable[8][8] = {
        {0,   0,  0,  5,  5,  0,  0,  0},
        {0,   0,  0,  5,  5,  0,  0,  0},
        {0,   0,  0,  5,  5,  0,  0,  0},
        {0,   0,  0,  5,  5,  0,  0,  0},
        {0,   0,  0,  5,  5,  0,  0,  0},
        {0,   0,  0,  5,  5,  0,  0,  0},
        {10, 10, 10, 10, 10, 10, 10, 10},
        {5,   5,  5, 10, 10,  5,  5,  5}
    };

    static const int queenTable[8][8] = {
        {-20, -10, -10, -5, -5, -10, -10, -20},
        {-10,   0,   0,  0,  0,   0,   0, -10},
        {-10,   0,   5,  5,  5,   5,   0, -10},
        { -5,   0,   5,  5,  5,   5,   0,  -5},
        { -5,   0,   5,  5,  5,   5,   0,  -5},
        {-10,   5,   5,  5,  5,   5,   0, -10},
        {-10,   0,   5,  0,  0,   0,   0, -10},
        {-20, -10, -10, -5, -5, -10, -10, -20}
    };

    static const int kingMiddleTable[8][8] = {
        {-30, -40, -40, -50, -50, -40, -40, -30},
        {-30, -40, -40, -50, -50, -40, -40, -30},
        {-30, -40, -40, -50, -50, -40, -40, -30},
        {-30, -40, -40, -50, -50, -40, -40, -30},
        {-20, -30, -30, -40, -40, -30, -30, -20},
        {-10, -20, -20, -20, -20, -20, -20, -10},
        { 20,  20,   0,   0,   0,   0,  20,  20},
        { 20,  30,  10,   0,   0,  10,  30,  20}
    };

    static const int kingEndgameTable[8][8] = {
        {-50, -30, -20, -10, -10, -20, -30, -50},
        {-30, -10,   0,  10,  10,   0, -10, -30},
        {-20,   0,  20,  30,  30,  20,   0, -20},
        {-10,  10,  30,  40,  40,  30,  10, -10},
        {-10,  10,  30,  40,  40,  30,  10, -10},
        {-20,   0,  20,  30,  30,  20,   0, -20},
        {-30, -10,   0,  10,  10,   0, -10, -30},
        {-50, -30, -20, -10, -10, -20, -30, -50}
    };

    // return needed positionale value
    if (piece->getType() == "Pawn") {
        return pawnTable[adjustedRow][col];
    } else if (piece->getType() == "Knight") {
        return knightTable[adjustedRow][col];
    } else if (piece->getType() == "Bishop") {
        return bishopTable[adjustedRow][col];
    } else if (piece->getType() == "Rook") {
        return rookTable[adjustedRow][col];
    } else if (piece->getType() == "Queen") {
        return queenTable[adjustedRow][col];
    } else if (piece->getType() == "King") {
        // Use a middle-game or endgame table based on board state
        bool isEndgame = gameState(board) == "endgame";
        return isEndgame ? kingEndgameTable[adjustedRow][col] : kingMiddleTable[adjustedRow][col];
    }

    return 0; // should never happen
}

//This function gives a score to the current board using positional bonuses. This indicates wether this board is a situation we want to be in or if we want to avoid it. 
int Strategy::evaluateBoard(const Board& board) {
    int score = 0;
    bool isEndgame = gameState(board) == "endgame";

    Move moveGenerator(board, board.getMoveHistory()); // used to find tied up pieces

    for (int row = 0; row < Board::BOARD_SIZE; ++row) {
        for (int col = 0; col < Board::BOARD_SIZE; ++col) {
            Piece* piece = board.getPieceAt(row, col);
            if (piece) {
                int pieceValue = PIECE_VALUES.at(piece->getType());

                //here is where we have added some heuristics

                int positionalBonus = piecePositionValue(piece, row, col, board);

                if (piece->getType() == "King"){
                    int penalty = kingSafetyPenalty(piece, board, isEndgame);
                    if (piece->color == board.ourColor){
                        positionalBonus -= penalty;
                    }else{
                        positionalBonus += penalty;
                    }
                }

                // a piece is tied up (adds to score if this is opponent's piece, subtracts otherwise)
                int tiedUpBonus = 0; // negative value, so that having our piece tied up is bad and vice-versa
                if (piece->getType() != "King" && moveGenerator.filterIllegal(piece->possibleMoves(), piece).size() == 0) { // king's value not proportional to others, so do not consider it
                    // this piece is tied up
                    tiedUpBonus -= 0.5*PIECE_VALUES.at(piece->getType()); // the value of the tied up piece scaled
                }

                if (piece->color == board.ourColor) {
                    score += pieceValue + positionalBonus + tiedUpBonus;
                } else {
                    score -= pieceValue + positionalBonus + tiedUpBonus;
                }
            }
        }
    }

    //Here we penalize repeated board positions (scaled)
    int repeatCount = std::count(board.boardHistory.begin(), board.boardHistory.end(), board.boardStatus());
    if (repeatCount > 1) {
        score -= 10 * (repeatCount - 1); //scaled penalty for repeated positions
    }

    return score;
}

//This function helps us reward the passing down of pawns.
bool Strategy::isPassedPawn(Piece* pawn, const Board& board) {

    int row = pawn->position[1] - '1';
    int col = pawn->position[0] - 'a';

    std::string opponentColor = (pawn->color == "white") ? "black" : "white";

    //white pawns
    if (pawn->color == "white"){
        //if pawn at a our position but two rows ahead, don't move.
        if (row + 2 < Board::BOARD_SIZE) {
            Piece* blocker = board.getPieceAt(row + 2, col);
            if (blocker && blocker->getType() == "Pawn"){
                return false;
            }
        }
    }
    //black pawns
    else{
        if (row - 2 >= 0) {
            Piece* blocker = board.getPieceAt(row - 2, col);
            if (blocker && blocker->getType() == "Pawn"){
                return false;
            }
        }
    }

    return true; //no pawn is in the way
}

//This function will prioritize our king's safety, giving a penalty if too many of the opponent's pieces surround the king on the 2nd radius (+2 and -2 rows). 
int Strategy::kingSafetyPenalty(Piece* king, const Board& board, bool isEndgame){
    if(isEndgame) return 0; 

    int penalty = 0;
    int row = king->position[1] - '1';
    int col = king->position[0]- 'a';
    
    //checking nearby tiles for threats 
    for (int r = std::max(row - 2, 0); r <= std::min(row + 2, Board::BOARD_SIZE - 1); ++r){ 
        for (int c = std::max(col - 2, 0); c<=std::min(col + 2, 0); ++c){
            Piece* adjacent = board.getPieceAt(r, c);
            //let's penalize threats from opposing pieces
            if (adjacent && adjacent->color != king->color){
                penalty += PIECE_VALUES.at(adjacent->getType()); //penalty based on type of piece
            }
        }
    }

    return penalty;
}

// This function is used in minimax (to end the recursion), it checks if there is a game-ending move in this state of the game. 
bool Strategy::isGameOver(Board& board) {
    Move moveGenerator(board, board.getMoveHistory());
    std::vector<std::string> allMoves = moveGenerator.allPossibleMoves();

    for (const std::string& move : allMoves) {
        if (moveGenerator.checkmate(move) || moveGenerator.draw(move)) {
            return true;
        };
    }
    return false;
}

// This function tells us according to the number of pieces left on the current board wether we are close to the end or still in midgame. This helps us with the dynamicDepth function, allowing is to know when to go deeper in the depth. 
std::string Strategy::gameState(const Board& board) {
    // count the pieces each player has (excluding pawns)
    int totalPieces = 0;

    for (int row = 0; row < Board::BOARD_SIZE; ++row) {
        for (int col = 0; col < Board::BOARD_SIZE; ++col) {
            Piece* piece = board.getPieceAt(row, col);
            if (piece && piece->getType() != "Pawn") totalPieces++;
        }
    }

    if (totalPieces < 10) return "endgame";
    return "midgame";
}

// This function evalutes a move (gives a score) according to different criterias. 
int Strategy::evaluateMove(const std::string& move, const Board& board, Move& moveGenerator) {
    int fromRow = move[1] - '1';
    int fromCol = move[0] - 'a';
    int toRow = move[3] - '1';
    int toCol = move[2] - 'a';
    Piece* movedPiece = board.getPieceAt(fromRow,fromCol);

    Piece* capturedPiece = board.getPieceAt(toRow, toCol);
    int score = 0;

    // a checkmate is the best possible outcome
    if (moveGenerator.checkmate(move)){
        return 1000000;
    }

    // see what the opponent can do after our move
    Board newBoard;
    std::vector<std::string> newMoveHistory(board.getMoveHistory()); // copy current history
    newMoveHistory.push_back(move);
	newBoard.applyMoveHistory(newMoveHistory);
    Move newMoveGenerator(newBoard, newMoveHistory);
    std::vector<std::string> theirMoves = newMoveGenerator.allPossibleMoves();
    // see where all our pieces are after our move (and before their next move)
    std::unordered_set<std::string> pos; // our positions
    std::unordered_map<std::string, std::string> posToType; // map from piece's position to its type
    for (int row = 0; row < Board::BOARD_SIZE; ++row) {
        for (int col = 0; col < Board::BOARD_SIZE; ++col) {
            Piece* p = newBoard.getPieceAt(row, col); // we use the new board, as we consider the situation before their move / after our move
            if (p && p->color == board.ourColor) { // but we use the old board to get our color and not their color
                pos.insert(p->position);
                posToType.insert({p->position, p->getType()});
            }
        }
    }

    for (std::string theirMove : theirMoves) {
        // the worst possible outcome is if we do 'move' and they can checkmate us immediately
        if (newMoveGenerator.checkmate(theirMove)) return -1000000;

        // we open ourselves up to an attack, i.e. they can make a move that takes our piece
        std::string theyGoTo = theirMove.substr(2, 2);
        if (pos.find(theyGoTo) != pos.end()) {
            // 'theirMove' takes one of our pieces
            score -= (0.8*PIECE_VALUES.at(posToType.at(theyGoTo))); // remove the value of the piece they can take (scale)
        }
    }

    // Add score for capturing a piece
    if (capturedPiece) {
        score += PIECE_VALUES.at(capturedPiece->getType());
    }

    // see if after the move we attack (not take) their piece
    // attack not necessarily by our moving piece so check all of them
    // see where their pieces are after the move
    pos.clear();
    posToType.clear();
    for (int row = 0; row < Board::BOARD_SIZE; ++row) {
        for (int col = 0; col < Board::BOARD_SIZE; ++col) {
            Piece* p = newBoard.getPieceAt(row, col); // we use the new board, as we consider the situation before their move / after our move
            if (p && p->color != board.ourColor) { // we use the old board to get their color, i.e. not get our color
                pos.insert(p->position);
                posToType.insert({p->position, p->getType()});
            }
        }
    }
    // we can determine all places we attack after 'move' by generating allPossibleMoves for our color again (before their move)
    for (std::string nextMove : moveGenerator.allPossibleMoves()) {
        // check if we can make a move that takes their piece
        std::string weGoTo = nextMove.substr(2, 2);
        if (pos.find(weGoTo) != pos.end()) {
            // 'nextMove' takes one of their pieces - that means after 'move' that piece is attacked
            score += (0.7*PIECE_VALUES.at(posToType.at(weGoTo))); // add the value of the piece we can take (scaled)
        }
    }
    
    // add to score for promotion
    if (move.size()==5){
        if (move[4] == 'q'){
            score += 9;
        } 
        if (move[4] == 'k'){
            score += 5;
        }
    }

    // prefer en passant moves (detection)
    if (movedPiece->getType()=="Pawn" && fromCol != toCol && capturedPiece == nullptr){
        score += 3;
    }

    // prefer castling (detection)
    if (movedPiece->getType()== "King" && abs(fromRow-toRow)==2){
        score += 3;
    }

    // this moves is a check
    if (moveGenerator.check(move)){
        score += 20;
    }

    /* DRAW // XXX
    // if we would cause draw
    if (moveGenerator.draw(move)) { // XXX
        //std::cout<<111<<std::endl;
        int myPieces = board.countMyPieces(); //count our pieces
        //std::cout<<222<<std::endl;
        int theirPieces = board.countTheirPieces(); //counting opponent's pieces
        //std::cout<<333<<std::endl;

        if (myPieces > theirPieces) { // XXX decrease score change??
            score -= 30; //penalize for causing a draw when we have the advantage
        } else if (myPieces < theirPieces) {
            score += 20; //reward for causing a draw when we are at a disadvantage
        } else {
            score -= 10; //slight penalty for causing a draw in an equal position, trust Knightmare to win
        }
    }*/

    // we don't want to move the pawn if it will be blocked
    if (movedPiece->getType() == "Pawn"){
        if (!isPassedPawn(movedPiece, board)){
            score -= 3; 
        }
    }

    return score;   
}

// This function is to sort the moves so that in minimax we first go through the moves witht he highest score first allowing our program to be more efficient. 
std::vector<std::string> Strategy::sortedMoves(Move& moveGenerator, const Board& board){
    // we create a vector of pairs with the move and its score
    std::vector<std::string> allMoves = moveGenerator.allPossibleMoves();
    std::vector<std::pair<std::string, int>> moveScores = {};
    for (std::string move : allMoves) {
        std::pair<std::string, int> p(move, evaluateMove(move, board, moveGenerator));
        moveScores.push_back(p);
    }

    // sorting the vector by score (in place)
    std::sort(moveScores.begin(), moveScores.end(),
              [](std::pair<std::string, int> a, std::pair<std::string, int> b) -> bool {return a.second > b.second;});

    // make the vector of moves in the correct order
    std::vector<std::string> sortedMovesVector = {};
    for (std::pair<std::string, int> p : moveScores) sortedMovesVector.push_back(p.first);
    return sortedMovesVector;
}

// This is just a pointer for time out
bool value = false; 
bool* timeoutOccurred = &value; 

// This function is the minimax algorithm.
int Strategy::minimax(Board& board, int depth, bool isMaximizingPlayer, int alpha, int beta) {
    if (closeToTimeout(9.7)) { // timed out once at 9.75 so further decreased to 9.7
        *timeoutOccurred = true; 
        // Break recursion when close to timeout
    }

    if (depth == 0 || isGameOver(board)) {
        return evaluateBoard(board);
    }

    int bestScore = isMaximizingPlayer ? -10000 : 10000;

    Move moveGenerator(board, board.getMoveHistory());
    std::vector<std::string> sortedMovesVector = sortedMoves(moveGenerator, board); // sort the move to optimize in case of time out

    // introduce a cap on the number of moves we analyze
    int movesCap = 20;
    int movesAnalyzed = 0;
    for (const std::string& move : sortedMovesVector) {
        board.applyMove(move);

        std::string currentState = board.boardStatus();
        // Check if the board state already exists
        if (boardStates.count(currentState)) {
            board.undoLastMove();
            continue; // skip this move
        }

        board.changeColor(); // is not done in applyMove
        boardStates.insert(currentState);

        int score = minimax(board,  depth - 1, !isMaximizingPlayer, alpha, beta);

        board.changeColor(); // is not done in undoLastMove, must be before undoLastMove
        board.undoLastMove();

        boardStates.erase(currentState);

        if (isMaximizingPlayer) {
            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
        } else {
            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
        }

        if (beta <= alpha) {
            break; // Alpha-beta pruning
        }

        // check if we analyzed the max allowed number of moves
        movesAnalyzed++;
        if (movesAnalyzed == movesCap) {
            break;
        }

        // check for timeout, if timed out, exit the function (all recursive calls)
        if(*timeoutOccurred) {
            break; 
        }
    }

    return bestScore;
}

// This function evluates wether we should increase or decrease the depth depending on different factors. 
int Strategy::DynamicDepth(Board &board, int baseDepth) {
    Move moveGenerator(board, board.getMoveHistory());
    std::vector<std::string> allMoves = moveGenerator.allPossibleMoves();

    int numMoves = allMoves.size();
    std::string StateOfGame = gameState(board);

    int newDepth = 0;

    // Is the opponent's king in check ?
    bool isOppKingInCheck = false;
    for (const std::string &move : allMoves) {
        if (moveGenerator.check(move)) {
            isOppKingInCheck = true;
            break;
        }
    }
    if (isOppKingInCheck) {
        newDepth += 2;
    }

    // Adjust depth based on the numb of possible moves
    if (numMoves <= 10) {
        newDepth += 2;
    } else if (30 < numMoves <= 50) {
        newDepth += 1;
    } else if (numMoves > 50) {
        newDepth -= 1;
    }

    if (StateOfGame == "endgame") {
        newDepth += 1;
    }

    return std::max(2, baseDepth + newDepth); // We want the minimum depth to be 2
}

// This function evaluates all legal moves using minimax and selects the one with the highest score.
std::string Strategy::chooseBestMove(Move& moveGenerator, int depth) {
    // Initialize startTime
    startTime = std::chrono::high_resolution_clock::now();

    int bestScore = -1000000000;
    std::string bestMove;
    Board& board = moveGenerator.board;
    std::vector<std::string> sortedMovesVector = sortedMoves(moveGenerator, board); // sort the moves, then if we timeout, we are more likely to have had time to analyze (and thus play) a good move

    bestMove = sortedMovesVector.at(0); // set in case we time-out before fully analyzing any move

    for (const std::string& move : sortedMovesVector) {
        // checkmate is the ultimate goal, so no need to continue once one is found
        if (moveGenerator.checkmate(move)) {
            std::cout<<"checkmate in 1 found"<<std::endl;
            return move;
        }
        
        board.applyMove(move);
        board.changeColor();
        
        // use dynamic depth for each move
        int newdepth = DynamicDepth(board, depth);

        int score = minimax(board, newdepth, false, -10000, 10000); // we should always start with min depth 2 and then it can adjust itself

        // if we timed out
        if(*timeoutOccurred) {
            break;
        }

        board.changeColor();
        board.undoLastMove();

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

// This function evaluates the strategy of our opponent to determine wether they are playing a random move or chosing their best move. If the player is playing random, using minimax won't allow us to win because minimax works based of the fact that the oponnent chooses his/hers best move. If opponent playing randon -> we play a slightly smarter random move, if player is choosing his best move -> we play optimally (with minimax)
bool Strategy::evaluateOpponentStrategy(const Board& board) {
    std::vector<std::string> opponentMoves = board.getMoveHistory();

    int suboptimalCount = 0;
    const int threshold = opponentMoves.size() / 2.5; // After running different games against the random player with different thresholds, we decided to opt for this one as it ensured we played random against random most of the time. 

    // Determine opponent's color
    std::string opponentColor = (board.ourColor == "white") ? "black" : "white";

    // Determine whether the opponent's moves are at odd or even indices
    bool opponentMovesAtOddIndices = (board.ourColor == "white");

    std::vector<std::string> moveHistorySoFar;
    // Loop through opponent's moves based on indices
    for (size_t i = opponentMovesAtOddIndices ? 1 : 0; i < opponentMoves.size(); i += 2) {
        std::string move = opponentMoves[i]; // Move of the opponent 

        if (i != 0) moveHistorySoFar.push_back(opponentMoves[i - 1]); // movehistorysofar is the board BEFORE 'move', which is the move of the opponent 
        Board newBoard;
        newBoard.applyMoveHistory(moveHistorySoFar);
        Move newMoveGenerator(newBoard, moveHistorySoFar); // newMoveGenerator allows us to calculate what oponnent could have done, so we that to calculate 'best score'

        newBoard.applyMove(move); // apply what opponent did
        int actualScore = evaluateBoard(newBoard); // since 'move' is applied to the newBoard, this allows us to determine the actual score of the move made by opponent 
        newBoard.undoLastMove(); // revert back to see what opponent could have done

        // Calculate the best possible score from all legal moves
        int bestScore = -10000;
        
        for (const std::string& candidateMove : newMoveGenerator.allPossibleMoves()) { // This loop allows us to check what the score of the opponent could be for each possible legal move -> take the bestScore obtained
            newBoard.applyMove(candidateMove);
            int score = evaluateBoard(newBoard);
            newBoard.undoLastMove();
            bestScore = std::max(bestScore, score);
        }

        // If the move is significantly worse than the best move, count it as suboptimal
        if (actualScore < bestScore - 2) { // we chose 2 as an arbitrary tolerance for "significant deviation"
            suboptimalCount++;
        }

        moveHistorySoFar.push_back(opponentMoves[i]);
    }

    // If suboptimal moves exceed threshold, classify opponent as random
    return suboptimalCount >= threshold;
}

// This functions sees how much time has passed since we started our strategy during a game when coming up with a move. 
bool Strategy::closeToTimeout(double maxDuration) {
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration<double>(currentTime - startTime).count();
    return elapsed >= maxDuration;
}