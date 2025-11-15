cmake_minimum_required(VERSION 3.5.0)
project(KnightmareProject VERSION 0.1.0 LANGUAGES C CXX)

include_directories(.)

#add_library(Readlib read.cpp read.h)
#add_library(Pieceslib pieces.cpp pieces.h)
#add_library(Writelib write.cpp write.h)
#add_library(Boardlib board.cpp board.h)
#add_library(Movelib move.cpp move.h)
#could write it all in one line and have just one library 

#don't forget to add source files 
add_executable(Knightmare main.cpp read.cpp pieces.cpp write.cpp board.cpp move.cpp strategy.cpp)

#target_link_libraries(Knightmare PRIVATE Readlib Pieceslib Writelib Boardlib Movelib)

