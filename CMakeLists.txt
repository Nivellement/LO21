cmake_minimum_required(VERSION 3.16)
project(Codex_Naturalis)

set(CMAKE_CXX_STANDARD 17)              # Qt6 exige C++17 (tu es à 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)                   # nécessaire dès que tu auras Q_OBJECT
set(CMAKE_AUTOUIC ON)        # <- c'est lui qui génère ui_interface_qt.h

find_package(Qt6 REQUIRED COMPONENTS Widgets)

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
        interface_qt.h interface_qt.cpp interface_qt.ui
        fenetreacceuilsolo.h fenetreacceuilsolo.cpp fenetreacceuilsolo.ui
        fenetreacceuilmulti.h fenetreacceuilmulti.cpp fenetreacceuilmulti.ui
        partiesolo.h partiesolo.cpp partiesolo.ui
 )

target_link_libraries(Codex_Naturalis PRIVATE Qt6::Widgets)

