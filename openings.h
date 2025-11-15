#ifndef OPENINGS_H
#define OPENINGS_H

#include <map>
#include <vector>
#include <string>

// Here is a non exhaustive list of openings we decided to include in our move selection
// The 'default' opening we picked is "Queen's Gambit", {"d2d4", "d7d5", "c2c4"}
std::map<std::string, std::vector<std::string>> getOpenings() {
    return {
        {"Ruy Lopez", {"e2e4", "e7e5", "g1f3", "b8c6"}},
        {"Sicilian Defense", {"e2e4", "c7c5"}},
        {"French Defense", {"e2e4", "e7e6"}},
        {"Italian Game", {"e2e4", "e7e5", "g1f3", "b8c6", "f1c4"}},
        {"Scotch Game", {"e2e4", "e7e5", "g1f3", "b8c6", "d2d4"}},
        {"Petrov Defense", {"e2e4", "e7e5", "g1f3", "g8f6"}},
        {"King's Gambit", {"e2e4", "e7e5", "f2f4"}},
        {"Caro-Kann Defense", {"e2e4", "c7c6"}},
        {"Pirc Defense", {"e2e4", "d7d6"}},
        {"Alekhine Defense", {"e2e4", "g8f6"}},
        {"Queen's Gambit", {"d2d4", "d7d5", "c2c4"}},
        {"Slav Defense", {"d2d4", "d7d5", "c2c4", "c7c6"}},
        {"London System", {"d2d4", "d7d5", "g1f3", "g8f6", "c1f4"}},
        {"Colle System", {"d2d4", "d7d5", "g1f3", "g8f6", "e2e3"}},
        {"King's Indian Defense", {"d2d4", "g8f6", "c2c4", "g7g6"}},
        {"Nimzo-Indian Defense", {"d2d4", "g8f6", "c2c4", "e7e6", "b1c3", "f8b4"}},
        {"Grünfeld Defense", {"d2d4", "g8f6", "c2c4", "g7g6", "b1c3", "d7d5"}},
        {"Queen's Indian Defense", {"d2d4", "g8f6", "c2c4", "e7e6", "g2g3", "b7b6"}},
        {"Catalan Opening", {"d2d4", "g8f6", "c2c4", "e7e6", "g2g3"}},
        {"Vienna Game", {"e2e4", "e7e5", "b1c3"}}
    };
}

#endif // OPENINGS_H
