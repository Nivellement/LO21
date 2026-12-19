cmake_minimum_required(VERSION 3.16)
project(Codex_Naturalis)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)
include_directories(carte)

add_executable(Codex_Naturalis
        carte/Carte.cpp
        carte/Carte.h
        carte/CarteObjectif.cpp
        carte/CarteObjectif.h
        carte/Coin.cpp
        carte/Coin.h
        carte/ConditionScore.h
        carte/Objet.cpp
        carte/Objet.h
        carte/Ressource.cpp
        carte/Ressource.h
        jeu.h
        main.cpp
        manager.cpp
        manager.h
        pioche.cpp
        pioche.h
        plateau.cpp
        plateau.h
        player.cpp
        player.h
        tybor.cpp
        tybor.h
        jeu.cpp
        carte/CondtionScore.cpp
        iA.cpp)
