## first and second class notes: 
Input: History file in ASCII format.
Output: Next move in UCI (Universal Chess Interface) format.

take into account color and position 

in main, make an object of type board 

correct board 

seperate class for move 

randomly chose a piece in our board (that is our color) and random move 

## Done: 
- move.cpp basic functionalities (collecting pieces, generating random move...)
- read.cpp 
- pieces definitions 
- update board 
- research about openings
- implement openings in our move selection 
- analyze opponent strategy to decide whether they are playing randomly or optimally
- adapt our strategy with respect to the opponent's strategy type. 
- implement timeout. tried different methods, had some difficulties with implementing timeout specially where to call for timeout (in minimax, bestpossiblemove...). Finally opted for strategy with a pointer. 
- test different timeouts (what's the max till we timeout?)
- fix bestscore issue in opponent strategy (why always 0?) (solved with Dana, we were picking wrong boards)
- test against random player (solve the fact that we don't play random enough against random player!!!)
- test against us (does it recognize that we are playing optimally or are we playing random against ourselves?)
- add comments 
- remove debug lines 

## DEBUG: 
- debug strategy, check with Myriam the issue (done)
- for timeout issues, add -t 10 at the end of the prompt 

## Openings: 
- research about common openings 
- create database of openings (I'll start with only a few): structure we'll adopt: Opening Name, move1 move2 ...
- create readOpenings() function 
- fallback; if no opening fallback to our current strategy (CAREFUL!!! change return generateRandom to the new startegy we're implementing once done)
- added more openings, opted for our go to opening "Queen's Gambit"

## to implement ? :
- have to change textfile to header file !!! (done)
- for openings that share a sequence, ask the code to give different possible openings, then from those pick a random move (not implemented, we just follow the sequence of the first opening that matches the move in history, no preference)
- see issue with using openings in main (solved)
