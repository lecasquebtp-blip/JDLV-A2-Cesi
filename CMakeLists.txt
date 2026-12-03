cmake_minimum_required(VERSION 3.16)
project(JeuDeLaVie CXX)

# C++17 (nécessaire pour std::filesystem dans GridFileWriter)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Tous les fichiers .cpp du dossier sont compilés dans le même programme (comme le Makefile)
file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

# Le mode graphique (SfmlView.cpp) n'est compilé que si SFML est installé (version 3 ou 2).
# Sans SFML, le programme marche quand même (modes console et tests).
find_package(SFML 3 COMPONENTS Graphics Window System QUIET)
if(SFML_FOUND)
    set(SFML_LIBS SFML::Graphics SFML::Window SFML::System)
else()
    find_package(SFML 2.5 COMPONENTS graphics window system QUIET)
    set(SFML_LIBS sfml-graphics sfml-window sfml-system)
endif()

if(NOT SFML_FOUND)
    list(FILTER SOURCES EXCLUDE REGEX "SfmlView\\.cpp$")
    message(STATUS "SFML introuvable : mode graphique desactive")
endif()

add_executable(main ${SOURCES})

# std::thread (bonus : calcul parallèle)
find_package(Threads REQUIRED)
target_link_libraries(main Threads::Threads)

if(SFML_FOUND)
    message(STATUS "SFML trouve : mode graphique active")
    target_compile_definitions(main PRIVATE WITH_SFML)
    target_link_libraries(main ${SFML_LIBS})
endif()
