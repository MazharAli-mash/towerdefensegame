cmake_minimum_required(VERSION 3.20)
project(towerdefensegame)

set(CMAKE_CXX_STANDARD 17)

add_executable(towerdefensegame
    main.cpp
    Map.cpp
    Player.cpp
    Enemy.cpp
    Tower.cpp
    Game.cpp
    LootSystem.cpp
    Inventory.cpp
    Store.cpp
    Achievements.cpp
    ScoreSystem.cpp
    FileManager.cpp
)
