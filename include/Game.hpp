// Header guard to prevent multiple inclusions of this file during compilation
#ifndef GAME_HPP
#define GAME_HPP

// Include the main SFML Graphics module for window management and rendering
#include <SFML/Graphics.hpp>
// Include the SFML Audio module for background music and sound effects
#include <SFML/Audio.hpp>
// Include the standard vector library for managing dynamic collections of entities
#include <vector>
// Include custom entity headers required for the game
#include "Player.hpp"
#include "Obstacle.hpp"
#include "Collectible.hpp"
#include "Platform.hpp"

// Enum defining the various states the game can be in
enum class GameState { Menu, About, Playing, GameOver, Win };

/**
 * @brief Principal Game Manager (Engine).
 * Encapsulates the window, entities, UI, and the core Game Loop.
 * Handles centralized texture loading (Chapter 07 - Optimization) to
 * pass them as constant references to instantiated objects, avoiding useless copies.
 */
class Game {
private: // Private members to enforce encapsulation
    // The main SFML window where everything is drawn
    sf::RenderWindow window;
    // Current state of the game (Menu, Playing, etc.)
    GameState state;
    
    // Shared Resources
    // Font used for all text in the game
    sf::Font font;
    // Flag to check if font loaded successfully
    bool fontLoaded;
    
    // Texture for the scrolling background
    sf::Texture bgTexture;
    // First sprite for the scrolling background
    sf::Sprite bgSprite1;
    // Second sprite for the scrolling background (for seamless looping)
    sf::Sprite bgSprite2;
    // Flag to check if background texture loaded successfully
    bool hasBgTexture;
    
    // --- CENTRALIZED TEXTURES ---
    // Texture for player running frame 1
    sf::Texture playerTexRun1;
    // Texture for player running frame 2
    sf::Texture playerTexRun2;
    // Texture for player ducking
    sf::Texture playerTexDuck;
    // Flags for player textures
    bool hasPRun1, hasPRun2, hasPDuck;

    // Texture for the enemy obstacle
    sf::Texture enemyTex;
    bool hasEnemyTex;

    // Texture for the mine obstacle
    sf::Texture mineTex;
    bool hasMineTex;
    
    // Texture for the drone obstacle
    sf::Texture droneTex;
    bool hasDroneTex;

    // Texture for the kamikaze bird obstacle
    sf::Texture birdTex;
    bool hasBirdTex;
    
    // Texture for the platform
    sf::Texture platformTex;
    bool hasPlatformTex;

    // Texture for the collectible banana
    sf::Texture collectibleTex;
    bool hasCollectibleTex;

    // Texture for the treasure (win condition)
    sf::Texture treasureTex;
    bool hasTreasureTex;

    // --- AUDIO ---
    // Music object for continuous background music playback
    sf::Music bgMusic;
    
    // --- Entities ---
    // The player character instance
    Player player;
    // Vector of polymorphic obstacle pointers (Enemy, Drone, Mine, Treasure)
    std::vector<Obstacle*> obstacles; 
    // Vector of platform pointers
    std::vector<Platform*> platforms;
    // Vector of collectible pointers
    std::vector<Collectible*> collectibles;
    
    // --- Time and Progression ---
    // Clock to track delta time between frames
    sf::Clock clock;
    // Timer to control obstacle spawn rate
    float obstacleSpawnTimer;
    // Maximum time limit to complete the level (win condition trigger)
    float timeLimit;
    // Time elapsed since the game started
    float elapsedTime;
    // Player's score based on collected bananas
    int bananaScore;
    // Flag indicating if the end-game treasure has spawned
    bool treasureSpawned;
    
    // --- UI Elements ---
    sf::Text titleText;
    sf::Text instructionText;
    sf::Text statusText;
    sf::Text scoreText;
    // Background of the progress bar indicating time elapsed
    sf::RectangleShape progressBarBackground;
    // Fill of the progress bar indicating time elapsed
    sf::RectangleShape progressBarFill;
    // Fill of the health bar indicating remaining player lives
    sf::RectangleShape healthBarFill;
    sf::Text healthText;
    // Text displaying remaining seconds
    sf::Text timerText;

    // Internal initialization methods
    // Loads all textures, fonts, and audio into memory once
    void loadAssets();
    // Initializes sizes, colors, and positions of all UI text and shapes
    void initUI();
    // Resets all game variables, timers, and entities for a new game
    void resetGame();
    // Handles dynamic procedural generation of platforms, collectibles, and obstacles
    void spawnEntities();

public:
    // Constructor to initialize the window and core systems
    Game();
    // Destructor to clean up dynamically allocated entities in vectors
    ~Game(); 

    // Main game loop executor
    void run();
    // Method to handle user input and system events (close window)
    void processEvents();
    // Method to update game logic, physics, collisions based on delta time
    void update(float deltaTime);
    // Method to clear, draw, and display the new frame to the screen
    void render();
};

// End of header guard
#endif // GAME_HPP
