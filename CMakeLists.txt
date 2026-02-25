cmake_minimum_required(VERSION 4.0)
project(M2OEP_bnorton1_syork1)

set(CMAKE_CXX_STANDARD 17)

add_executable(M2OEP_bnorton1_syork1
        main.cpp
        Card.cpp
        Card.h
        Deck.cpp
        Deck.h
        Player.cpp
        Player.h
        Bots/RandomBot.cpp
        Bots/RandomBot.h
        Bots/SmartBot.cpp
        Bots/SmartBot.h
        Bots/DumbBot.cpp
        Bots/DumbBot.h
        Bots/CheatBot.cpp
        Bots/CheatBot.h)

add_executable(Test
        testing.cpp
        Card.cpp
        Card.h
        Deck.cpp
        Deck.h
        Player.cpp
        Player.h
        Bots/RandomBot.cpp
        Bots/RandomBot.h
        Bots/SmartBot.cpp
        Bots/SmartBot.h
        Bots/DumbBot.cpp
        Bots/DumbBot.h
        Bots/CheatBot.cpp
        Bots/CheatBot.h)
