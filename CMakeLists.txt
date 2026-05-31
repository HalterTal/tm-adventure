cmake_minimum_required(VERSION 3.16)

project(TMadventure LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "TMadventure currently targets the Windows console APIs used by windows.h and conio.h.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(TMadventure
    Bomb.cpp
    Direction.cpp
    Door.cpp
    Game.cpp
    InputManager.cpp
    Key.cpp
    MapLoader.cpp
    ObjectFactory.cpp
    ObjectManager.cpp
    Player.cpp
    Point.cpp
    PushableBlock.cpp
    Puzzle.cpp
    ResultsRecorder.cpp
    Riddle.cpp
    RiddleLoader.cpp
    Screen.cpp
    Sound.cpp
    Spring.cpp
    StatusBar.cpp
    StepsLoader.cpp
    StepsRecorder.cpp
    Switch.cpp
    Torch.cpp
    VisionSystem.cpp
    main.cpp
    menu.cpp
    utils.cpp
)

target_include_directories(TMadventure PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_custom_command(TARGET TMadventure POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/Maps
            $<TARGET_FILE_DIR:TMadventure>/Maps
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/riddles.txt
            $<TARGET_FILE_DIR:TMadventure>/riddles.txt
)
