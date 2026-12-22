cmake_minimum_required(VERSION 3.19)
project(GUI_codex_naturalis LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(GUI_codex_naturalis
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    img/animal_dor_back.png img/animal_gre1_res.png img/card_depart_front.png img/carte_depart_back.png img/champi_res_back.png img/insecte_dor_ar1.png img/insecte_dor_back.png img/insecte_saut1_res.png img/obj1.png img/obj2.png img/obj3.png img/obj4.png img/obj5.png img/obj6.png img/obj7.png img/objectif_back.png img/vegetal_dor_fleur1.png img/vegetal_res_back.png
)

set_target_properties(GUI_codex_naturalis PROPERTIES AUTORCC ON)

target_sources(GUI_codex_naturalis
    PRIVATE
        ressources.qrc
)

qt_add_translations(
    TARGETS GUI_codex_naturalis
    TS_FILES GUI_codex_naturalis_fr_FR.ts
)

target_link_libraries(GUI_codex_naturalis
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS GUI_codex_naturalis
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET GUI_codex_naturalis
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
