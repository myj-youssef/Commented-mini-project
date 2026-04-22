// Include the Game header file which contains the declaration of the Game class
#include "Game.hpp"

// The main entry point of the C++ application
int main() {
    // Instantiate a Game object named 'game' on the stack
    // This will call the Game class constructor, initializing all game assets, window, and states
    Game game;
    
    // Call the run method on the game object
    // This method contains the main game loop which processes events, updates logic, and renders the screen
    game.run();
    
    // Return 0 to indicate successful execution of the program to the operating system
    return 0;
}
