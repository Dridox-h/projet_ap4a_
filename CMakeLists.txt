# Version minimale de CMake
cmake_minimum_required(VERSION 3.10)

# Nom du projet
project(ControleAcces VERSION 1.0 LANGUAGES CXX)

# Utiliser le standard C++11
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Inclure le dossier des headers
include_directories(${PROJECT_SOURCE_DIR}/header)

# Rechercher tous les fichiers .cpp automatiquement dans /src
file(GLOB SOURCES
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
)

# Créer l'exécutable à la racine du projet
add_executable(controle_acces ${SOURCES})

# Sortie de l'exécutable au même niveau que CMakeLists.txt
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR})
