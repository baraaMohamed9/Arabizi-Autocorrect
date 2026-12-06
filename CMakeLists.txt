cmake_minimum_required(VERSION 3.16)
project(ArabiziAutocorrect LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(arabizi_core
    src/HashTable.cpp
    src/SpellChecker.cpp
    src/SpellChecker_autocomplete.cpp
)
target_include_directories(arabizi_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(test_hashtable tests/test_hashtable.cpp)
target_link_libraries(test_hashtable PRIVATE arabizi_core)

add_executable(test_spellchecker tests/test_spellchecker.cpp)
target_link_libraries(test_spellchecker PRIVATE arabizi_core)

find_package(Qt6 COMPONENTS Widgets)
message(STATUS "Qt6_FOUND = ${Qt6_FOUND}")
if(Qt6_FOUND AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/UI/main.cpp")
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/UI")

    file(GLOB GUI_SOURCES "UI/main.cpp" "UI/mainwindow.cpp" "UI/mainwindow.ui" 
        "UI/addword.cpp" "UI/deletewordwindow.cpp" "UI/preferredspellingwindow.cpp"
        "UI/addword.ui" "UI/deletewordwindow.ui" "UI/preferredspellingwindow.ui")
    file(GLOB GUI_HEADERS "UI/mainwindow.h" "UI/addword.h" "UI/deletewordwindow.h"
     "UI/preferredspellingwindow.h")

    qt_add_executable(${PROJECT_NAME} ${GUI_SOURCES} ${GUI_HEADERS})
    target_link_libraries(${PROJECT_NAME} PRIVATE arabizi_core Qt6::Widgets)

    # Copy data/ next to the built executable after every build
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/data"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/data"
    )
endif()