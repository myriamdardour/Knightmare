#include <iostream>
#include "read.h"
#include "board.h"
#include "move.h"
#include "write.h"
#include "strategy.h"

int main(int argc, char* argv[]) {
	std::vector<std::string> moveHistory = readFile(argv[2]);

	Board board;
	board.applyMoveHistory(moveHistory);

	Move move(board, moveHistory);
	std::string nextmove;

	// previous tactics
	//std::string nextmove = move.generateRandomMove(); // completely random move
	//std::string nextmove = move.randomSlightlySmarter(); // checkmate if possible, random otherwise
	//std::string nextmove = move.randomSlightlySmarter(false, true); // checkmate or no draw if possible, random otherwise
	//std::string nextmove = move.randomSlightlySmarter(true, false); // checkmate or cause draw if possible, random otherwise
	
	// implement openings: we only look through openings if the number of moves in movehistory is smaller than 6, considering the max openings count 6 moves
	if (moveHistory.size()<=6){
		std::map<std::string, std::vector<std::string>> openings = readOpenings();
		nextmove = move.suggestOpeningMove(openings);
		if (nextmove != ""){
			// play the move found in opening
			write(nextmove, argv[4]);
			return 0;
		}
	}

	// detect opponent strategy (unless less than 6 moves have been made, otherwise the detection is likely inaccurate)
	//bool isRandomOpponent = moveHistory.size() <= 6 ? false : Strategy::evaluateOpponentStrategy(board);
	bool isRandomOpponent = false;

    if (isRandomOpponent) {
        nextmove = move.randomSlightlySmarter(false, true); // Play randomly
    } else {
        nextmove = Strategy::chooseBestMove(move, 3); // Play optimally (with the base depth of 3, adjusted in Strategy)
    }

	write(nextmove, argv[4]);
	return 0;
}