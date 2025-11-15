TO DO LIST:
- make the cmake file DONE
- make sure everything compiles properly (cmake) DONE 

create the basis of the board class : 
- board, pieces on the board, empty spots, (check for casteling) DONE

MINIMAX ALGORITHM  DONE 
-> Minimax Logic: We recursively explores all possible moves up to a specified depth. Basically : alternates between maximizing our advantage and minimizing the opponent's advantage. 
-> Alpha-Beta Pruning: Optimizes the Minimax algorithm by skipping unnecessary branches in the game tree, significantly improving our performance!!!!! 

My game plan : 
1. Evaluation Functions:
Basic Prioritization: IMPORTANT 
Piece Value System: Assign values to pieces (pawn = 1, knight/bishop = 3, rook = 5, queen = 9, king = 1000) and prioritize moves that capture higher-value pieces while minimizing losses. ***Dont forget pawn promotion : update score of pawn if close to promotion***

evaluateBoard: Scores the overall board state by considering material values (e.g., piece worth) and positional advantages.
evaluateMove: Scores individual moves based on immediate effects like captures or pawn promotion potential.
Move Simulation:

2. Simulate moves : Apply moves and undo them during the recursive search, so that we can ensure the board state remains consistent across iterations.

3. Explore the tree : generate all possible legal moves at each step and evaluates future game states to determine the optimal move. 

4. Check that everything works 

- Implement Gameover function in strategy that uses check, checkmate, stalemate functions in the move class DONE 
- Try to optimise the depth as much as possible - implement dyndepth function DONE 
- 

evaluate each mlove 
if after i moved i put an improtatn piece under attack then score negative 
after i move i wanna look at all the pieces i can attack and that is gonna increase my score if i can attack lany 