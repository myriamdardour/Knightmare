Starting the project:

    We need to learn how to read and write files in C++
    We know we have an ASCII file as input. We need to read line by line.


Dec 2, 2024:

    We need to plan future steps.
    Cmake should compile (a priori).



December 19, 2024:

    How we rank scores:

    We should take the possible moves vector and attribute scores to each move, possibly
    looking at some "pair" style implementation.

    - Can we checkmate -> 20 pts;
    - Can we take a Queen -> 18 pts;
    - *Take a pawn if it close to promotion i.e distance < 3 squares* -> 15 pts;
    - Piece promotion {Queen, Knight} -> 18 pts;
    - <Piece> at risk? -> <Piece value> pts;
    

(Commits were sometimes made by people who did not actually write the code, it's just that we had one single branch so sometimes one person was charged with comitting copy pasted code from everyone to avoid overlap)

For instance, quite a lot of heuristic function like in evaluateMove among others were written by me but committed by others.

Updated REAMDE:

    Worked on minimax algorithm.

    Developed points economy for points assignment. This was actually really challenging and took quite a bit of testing in order to figure out how much we wanted to attribute to each event (taking a piece, promotion, being at risk, king safety, positional advantages, etc...)

    Implemented the Idea for positional value tables for pieces.

    Debugged with Dana (done on her computer or sometimes mine).

    Added some heuristics in evaluate board.

    Wrote the write file.

    Suggested Monte Carlo Search Tree (idea scratched since I instead found minimax which was worked on with Myriam from her computer).

    Was present at each TD and Lecture in order to discuss strategy with team.

    Designed smarter code for Random Slightly Smarter play-style. 


Though I do not have the most commits, I believe my contribution to this project to be very substantial. I believe that my work is not properly measured by all the commits (even though I committed a good amount and with important code).

Our main issue was the fact that we only had one single branch. This meant that often times, even when someone had written code, we assigned it to one person to take copy pasted code and commit it all at once to not get overlaps or conflicts.