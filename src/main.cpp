#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

/**
 * Main entry point for Dungeon Crawler RPG
 *
 * This program demonstrates:
 * - C++ class hierarchies and inheritance
 * - STL containers (vector, map, string)
 * - Polymorphism with virtual functions
 * - Dynamic memory management with new/delete
 * - Resource management with destructors (RAII)
 *
 * LEARNING OBJECTIVES:
 * - Complete object-oriented design
 * - Multi-file project organization
 * - Memory management patterns
 */

int main2()
{
    Game game;
    // Can't test much yet, but should compile
    return 0;
}

//     // Seed random number generator for combat calculations
//     // This ensures different random numbers each time the game runs

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    try
    {
        // Create game object
        Game game;

        // Run main game loop
        // This doesn't return until game is over
        game.run();
    }
    catch (const std::exception &e)
    {
        // Catch any exceptions and print error message
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    // Normal exit
    return 0;
}
