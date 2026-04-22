// Include the Game header file
#include "Game.hpp"
// Include standard input/output for debug logging
#include <iostream>
// Include standard library for rand()
#include <cstdlib>
// Include time library for seeding rand()
#include <ctime>
// Include math functions if needed (e.g. ceil)
#include <cmath>

// Anonymous namespace for internal helper functions
namespace {
    // Helper function to load an image, create a transparency mask from white color, and load it into a texture
    bool loadTextureWithMask(sf::Texture& tex, const std::string& filepath) {
        sf::Image img;
        // Attempt to load image from file; return false if it fails
        if (!img.loadFromFile(filepath)) return false;
        // Create an alpha mask from white pixels (making them transparent)
        img.createMaskFromColor(sf::Color::White);
        // Load the modified image data into the SFML Texture object
        return tex.loadFromImage(img);
    }
}

// Game constructor: initializes window, sets initial state, and seeds the random number generator
Game::Game() : window(sf::VideoMode(800, 600), "Application de Jeu de Cachette"), state(GameState::Menu) {
    // Limit framerate to 60 FPS to ensure consistent physics across different PCs
    window.setFramerateLimit(60);
    // Seed the random number generator with current time
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // Load all external assets (textures, fonts, audio) into memory
    loadAssets();

    // Set the game time limit to 50 seconds
    timeLimit = 50.f;
    
    // Initialize the User Interface elements (texts, bars)
    initUI();
    // Reset all game variables to prepare for the first run
    resetGame();
}

/**
 * @brief Centralized Asset Loading
 * Prevents redundant hard-drive reads by loading each PNG/audio file exactly once
 * and sharing references to them throughout the game (Optimization Chapter 07).
 */
void Game::loadAssets() {
    // Try loading font from assets folder
    fontLoaded = font.loadFromFile("assets/arial.ttf");
    // Fallback path if first fails
    if (!fontLoaded) fontLoaded = font.loadFromFile("arial.ttf");

    // Load background texture
    hasBgTexture = bgTexture.loadFromFile("assets/background.png");
    if (hasBgTexture) {
        // Apply texture to both background sprites for parallax scrolling
        bgSprite1.setTexture(bgTexture);
        bgSprite2.setTexture(bgTexture);
        // Calculate scaling to fill the 800x600 window
        float scaleX = 800.f / bgTexture.getSize().x;
        float scaleY = 600.f / bgTexture.getSize().y;
        bgSprite1.setScale(scaleX, scaleY);
        bgSprite2.setScale(scaleX, scaleY);
        // Position first sprite at 0
        bgSprite1.setPosition(0.f, 0.f);
        // Position second sprite directly to the right for seamless looping
        bgSprite2.setPosition(800.f, 0.f);
    } else {
        // Log warning if missing
        std::cerr << "AVERTISSEMENT: 'assets/background.png' absent." << std::endl;
    }

    // Load entity textures using the helper function to apply transparency masks
    hasPRun1 = loadTextureWithMask(playerTexRun1, "assets/player.png");
    hasPRun2 = loadTextureWithMask(playerTexRun2, "assets/player2.png");
    hasPDuck = loadTextureWithMask(playerTexDuck, "assets/player_duck.png");
    hasEnemyTex = loadTextureWithMask(enemyTex, "assets/enemy.png");
    hasMineTex = loadTextureWithMask(mineTex, "assets/mine.png");
    hasDroneTex = loadTextureWithMask(droneTex, "assets/drone.png");
    hasBirdTex = loadTextureWithMask(birdTex, "assets/bird.png");
    hasTreasureTex = loadTextureWithMask(treasureTex, "assets/treasure.png");
    hasPlatformTex = loadTextureWithMask(platformTex, "assets/platform.png");
    hasCollectibleTex = loadTextureWithMask(collectibleTex, "assets/banana.png");

    // Load background music
    if (!bgMusic.openFromFile("assets/jungle_theme.wav")) {
      std::cerr << "AVERTISSEMENT: 'assets/jungle_theme.wav' absent." << std::endl;
    } else {
      // Loop music indefinitely
      bgMusic.setLoop(true);    
      // Lower volume to 30% for a better mix
      bgMusic.setVolume(30.f);  
      // Start playing the music immediately
      bgMusic.play();           
    }
}

// Game destructor: Iterates through vectors and deletes all dynamically allocated pointers to prevent memory leaks
Game::~Game() {
    for (size_t i = 0; i < obstacles.size(); ++i) delete obstacles[i];
    obstacles.clear();
    for (size_t i = 0; i < platforms.size(); ++i) delete platforms[i];
    platforms.clear();
    for (size_t i = 0; i < collectibles.size(); ++i) delete collectibles[i];
    collectibles.clear();
}

// Initialize User Interface elements
void Game::initUI() {
    // Set font for texts if loaded
    if (fontLoaded) {
        titleText.setFont(font);
        instructionText.setFont(font);
        statusText.setFont(font);
        scoreText.setFont(font);
    }
    
    // Configure Score text
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::Yellow);
    scoreText.setPosition(20.f, 20.f);

    // Configure main Title text
    titleText.setCharacterSize(50);
    titleText.setFillColor(sf::Color::White);
    titleText.setString("Jeu de Cachette (Bunker)");
    
    // Center origin and position title text
    sf::FloatRect textRect = titleText.getLocalBounds();
    titleText.setOrigin(textRect.left + textRect.width/2.0f, textRect.top  + textRect.height/2.0f);
    titleText.setPosition(sf::Vector2f(400.0f, 150.0f));

    // Configure Instruction text
    instructionText.setCharacterSize(24);
    instructionText.setFillColor(sf::Color::White);
    instructionText.setString("Appuyez sur [Entree] pour Jouer\n[A] pour A Propos\n[Echap] pour Quitter");
    
    // Center origin and position instruction text
    textRect = instructionText.getLocalBounds();
    instructionText.setOrigin(textRect.left + textRect.width/2.0f, textRect.top  + textRect.height/2.0f);
    instructionText.setPosition(sf::Vector2f(400.0f, 300.0f));

    // Configure end-game status text
    statusText.setCharacterSize(40);
    
    // Configure dark background bar for progress UI
    progressBarBackground.setSize(sf::Vector2f(400.f, 20.f));
    progressBarBackground.setFillColor(sf::Color(50, 50, 50, 200));
    progressBarBackground.setPosition(200.f, 20.f);
    
    // Configure cyan fill bar for progress UI
    progressBarFill.setSize(sf::Vector2f(0.f, 20.f));
    progressBarFill.setFillColor(sf::Color::Cyan);
    progressBarFill.setPosition(200.f, 20.f);

    // Configure health bar fill (red) indicating lives
    healthBarFill.setSize(sf::Vector2f(200.f, 20.f));
    healthBarFill.setFillColor(sf::Color::Red);
    healthBarFill.setPosition(650.f, 20.f); // Top right
    
    // Configure Health label text
    healthText.setString("Sang");
    if (fontLoaded) healthText.setFont(font);
    healthText.setCharacterSize(18);
    healthText.setFillColor(sf::Color::White);
    healthText.setPosition(650.f, 0.f);
    
    // Configure Timer text
    if (fontLoaded) timerText.setFont(font);
    timerText.setCharacterSize(20);
    timerText.setFillColor(sf::Color::White);
    // Placed directly underneath the progress bar
    timerText.setPosition(360.f, 45.f);
}

// Resets game variables and cleans up vectors before starting a new run
void Game::resetGame() {
    // Reset elapsed time
    elapsedTime = 0.f;
    // Reset spawn timer
    obstacleSpawnTimer = 0.f;
    // Reset score
    bananaScore = 0;
    // Reset treasure flag
    treasureSpawned = false;
    
    // Delete all dynamically allocated entities and clear vectors
    for (size_t i = 0; i < obstacles.size(); ++i) delete obstacles[i];
    obstacles.clear();
    for (size_t i = 0; i < platforms.size(); ++i) delete platforms[i];
    platforms.clear();
    for (size_t i = 0; i < collectibles.size(); ++i) delete collectibles[i];
    collectibles.clear();
    
    // Reinstantiate the player object, passing centralized texture references
    player = Player(playerTexRun1, hasPRun1, playerTexRun2, hasPRun2, playerTexDuck, hasPDuck);
}

// Spawns game entities procedurally
void Game::spawnEntities() {
    // If the time limit is almost up (5 seconds left), spawn the win-condition treasure
    if (elapsedTime >= timeLimit - 5.f) {
        if (!treasureSpawned) {
            // Push new Treasure (derived from Obstacle) via polymorphism
            obstacles.push_back(new Treasure(360.f, 850.f, treasureTex, hasTreasureTex));
            treasureSpawned = true;
        }
        return; // Don't spawn normal obstacles if time is almost up
    }
    
    // Randomize entity type: 0 = Obstacles, 1 = Platform (+ Collectible), 2 = Solo Collectible
    int type = std::rand() % 3;
    // Spawn X position just outside the right edge of the screen
    float startX = 850.f;
    
    if (type == 0) {
        // Randomize obstacle type
        int obsType = std::rand() % 4;
        if (obsType == 0) obstacles.push_back(new Enemy(460.f, startX, enemyTex, hasEnemyTex));
        else if (obsType == 1) obstacles.push_back(new Mine(460.f, startX, mineTex, hasMineTex));
        else if (obsType == 2) obstacles.push_back(new Drone(390.f + (std::rand() % 25), startX, droneTex, hasDroneTex));
        else if (obsType == 3) obstacles.push_back(new Bird(50.f, startX, birdTex, hasBirdTex));
    } else if (type == 1) {
        // Spawn a Platform with randomized height
        float pHeight = 310.f + (std::rand() % 80);
        platforms.push_back(new Platform(pHeight, startX, 150.f, platformTex, hasPlatformTex));
        
        // 50% chance to spawn a Collectible on top of the platform
        if (std::rand() % 2 == 0) {
            collectibles.push_back(new Collectible(pHeight - 40.f, startX + 50.f, collectibleTex, hasCollectibleTex));
        }
    } else {
        // Spawn a Collectible floating in the air without a platform
        collectibles.push_back(new Collectible(310.f + (std::rand() % 100), startX, collectibleTex, hasCollectibleTex));
    }
}

// Main game loop
void Game::run() {
    sf::Clock dtClock;
    while (window.isOpen()) {
        // Calculate delta time
        float deltaTime = dtClock.restart().asSeconds();
        
        // Handle input events
        processEvents();
        // Update game logic if in playing state
        update(deltaTime);
        // Render everything to screen
        render();
    }
}

// Input and Event processing
void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        // Check if window close button clicked
        if (event.type == sf::Event::Closed) {
            window.close();
        }

        // Handle keyboard presses
        if (event.type == sf::Event::KeyPressed) {
            // Escape to close window anywhere
            if (event.key.code == sf::Keyboard::Escape) window.close();

            // Menu state logic
            if (state == GameState::Menu) {
                if (event.key.code == sf::Keyboard::Enter) {
                    resetGame();
                    state = GameState::Playing; // Start game
                } else if (event.key.code == sf::Keyboard::A) {
                    state = GameState::About; // Go to About screen
                }
            } 
            // About state logic
            else if (state == GameState::About) {
                if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Escape) state = GameState::Menu;
            } 
            // End game state logic
            else if (state == GameState::GameOver || state == GameState::Win) {
                if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::R) state = GameState::Menu;
            } 
            // Playing state logic
            else if (state == GameState::Playing) {
                // Up or Space to jump
                if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::Space) {
                    player.jump();
                } 
                // Down to duck
                else if (event.key.code == sf::Keyboard::Down) {
                    player.duck();
                }
            }
        }
        
        // Handle keyboard releases
        if (event.type == sf::Event::KeyReleased) {
            // Stand up when Down key is released
            if (state == GameState::Playing && event.key.code == sf::Keyboard::Down) player.standUp();
        }
    }
}

// Core physics, movement, and collision logic
void Game::update(float deltaTime) {
    // Only update gameplay elements if the state is Playing
    if (state != GameState::Playing) return;

    // Handle Parallax Background scrolling
    if (hasBgTexture) {
        float bgSpeed = 100.f; 
        // Move both sprites to the left
        bgSprite1.move(-bgSpeed * deltaTime, 0);
        bgSprite2.move(-bgSpeed * deltaTime, 0);

        // Seamlessly loop sprites when they go completely offscreen
        if (bgSprite1.getPosition().x + 800.f <= 0) bgSprite1.setPosition(bgSprite2.getPosition().x + 800.f, 0);
        if (bgSprite2.getPosition().x + 800.f <= 0) bgSprite2.setPosition(bgSprite1.getPosition().x + 800.f, 0);
    }

    // Increment timers
    elapsedTime += deltaTime;
    obstacleSpawnTimer += deltaTime;

    // Update Progress UI bar
    float progressRatio = elapsedTime / timeLimit;
    if (progressRatio > 1.f) progressRatio = 1.f;
    progressBarFill.setSize(sf::Vector2f(400.f * progressRatio, 20.f));

    // Update Score UI string
    scoreText.setString("Bananes : " + std::to_string(bananaScore));

    // Calculate and update remaining time UI string
    int secondsLeft = static_cast<int>(std::ceil(timeLimit - elapsedTime));
    if (secondsLeft < 0) secondsLeft = 0;
    timerText.setString("Temps: " + std::to_string(secondsLeft) + " s");

    // Check strict time over loss condition
    if (elapsedTime >= timeLimit) {
        state = GameState::GameOver;
        statusText.setString("Temps ecoule !");
        statusText.setFillColor(sf::Color::Red);
        sf::FloatRect bounds = statusText.getLocalBounds();
        statusText.setOrigin(bounds.left + bounds.width/2.0f, bounds.top + bounds.height/2.0f);
        statusText.setPosition(400.f, 250.f);
        return; // Stop updating further this frame
    }

    // Spawn new entities periodically
    if (obstacleSpawnTimer > 1.5f) { 
        obstacleSpawnTimer = 0.f;
        spawnEntities();
    }

    // Capture arrow keys for horizontal movement
    bool moveLeft = sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
    bool moveRight = sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
    
    // Update player physics and animations
    player.update(deltaTime, platforms, moveLeft, moveRight);

    // Update health bar UI size based on player lives (100px per life)
    healthBarFill.setSize(sf::Vector2f(100.f * player.getLives(), 20.f));

    // Update Platforms and cleanup memory if offscreen
    for (auto it = platforms.begin(); it != platforms.end(); ) {
        (*it)->update(deltaTime);
        if ((*it)->isOffScreen()) {
            delete *it; // Free memory
            it = platforms.erase(it); // Remove from vector securely
        } else ++it;
    }

    // Update Collectibles, handle collection, and cleanup memory
    for (auto it = collectibles.begin(); it != collectibles.end(); ) {
        (*it)->update(deltaTime);
        // Collision check
        if (player.getBounds().intersects((*it)->getBounds()) && !(*it)->isCollected()) {
            (*it)->collect(); // Mark collected
            bananaScore += 10; // Add points
        }
        // Cleanup if offscreen or collected
        if ((*it)->isOffScreen() || (*it)->isCollected()) {
            delete *it;
            it = collectibles.erase(it);
        } else ++it;
    }

    // Update Obstacles, handle damage/win conditions, and cleanup memory
    for (auto it = obstacles.begin(); it != obstacles.end(); ) {
        // Polymorphic update (e.g. Bird kamikaze vs standard move)
        (*it)->update(deltaTime); 
        
        // Check intersection with player hitbox
        if (player.getBounds().intersects((*it)->getBounds())) {
            // Polymorphic RTTI casting to determine exact obstacle type
            if (dynamic_cast<Treasure*>(*it)) {
                // Collided with treasure -> Win condition
                state = GameState::Win;
                statusText.setString("Victoire ! Tresor trouve !");
                statusText.setFillColor(sf::Color::Green);
                sf::FloatRect bounds = statusText.getLocalBounds();
                statusText.setOrigin(bounds.left + bounds.width/2.0f, bounds.top + bounds.height/2.0f);
                statusText.setPosition(400.f, 250.f);
            } 
            // Collided with dangerous obstacle
            else if (dynamic_cast<Enemy*>(*it) || dynamic_cast<Mine*>(*it) || dynamic_cast<Drone*>(*it) || dynamic_cast<Bird*>(*it)) {
                // Apply damage; if takeDamage returns true, player is out of lives
                if (player.takeDamage()) {
                    state = GameState::GameOver;
                    statusText.setString("Game Over ! Mort !");
                    statusText.setFillColor(sf::Color::Red);
                    sf::FloatRect bounds = statusText.getLocalBounds();
                    statusText.setOrigin(bounds.left + bounds.width/2.0f, bounds.top + bounds.height/2.0f);
                    statusText.setPosition(400.f, 250.f);
                }
            }
        }

        // Cleanup offscreen obstacles
        if ((*it)->isOffScreen()) {
            // Special rule: If the Treasure goes offscreen before the player grabs it, they lose
            if (dynamic_cast<Treasure*>(*it) && state == GameState::Playing) {
                state = GameState::GameOver;
                statusText.setString("Tresor manque ! Game Over !");
                statusText.setFillColor(sf::Color::Red);
                sf::FloatRect bounds = statusText.getLocalBounds();
                statusText.setOrigin(bounds.left + bounds.width/2.0f, bounds.top + bounds.height/2.0f);
                statusText.setPosition(400.f, 250.f);
            }
            delete *it; // Free memory
            it = obstacles.erase(it);
        } else ++it;
    }
}

// Render logic to draw to the window buffer
void Game::render() {
    // Clear the screen with a dark blueish background
    window.clear(sf::Color(20, 20, 30));

    // Draw Parallax Background if available
    if (hasBgTexture) {
        window.draw(bgSprite1);
        window.draw(bgSprite2);
    }

    // Render depending on the current state
    if (state == GameState::Menu) {
        // Draw Main Menu Texts
        window.draw(titleText);
        window.draw(instructionText);
    } else if (state == GameState::About) {
        // Draw About Menu Text
        sf::Text aboutText;
        if (fontLoaded) aboutText.setFont(font);
        aboutText.setCharacterSize(20);
        aboutText.setFillColor(sf::Color::White);
        aboutText.setString("REGLES DU JEU :\n\n- Vous devez atteindre l'abri vivant.\n- Relance via R ou Entree depuis ecran de fin.\n\n[Entree] Retour Menu");
        aboutText.setPosition(50.f, 200.f);
        window.draw(titleText);
        window.draw(aboutText);
    } else if (state == GameState::Playing) {
        // Playing state: draw everything in correct back-to-front layering order
        
        // Draw platforms (background)
        for (size_t i = 0; i < platforms.size(); ++i) platforms[i]->draw(window);
        // Draw collectibles (midground)
        for (size_t i = 0; i < collectibles.size(); ++i) collectibles[i]->draw(window);
        
        // Draw player
        player.draw(window);
        
        // Draw obstacles (foreground)
        for (size_t i = 0; i < obstacles.size(); ++i) obstacles[i]->draw(window); 
        
        // Draw UI overlays (on top of everything)
        window.draw(progressBarBackground);
        window.draw(progressBarFill);
        window.draw(scoreText);
        window.draw(healthBarFill);
        window.draw(healthText);
        window.draw(timerText);
    } else if (state == GameState::GameOver || state == GameState::Win) {
        // End game state: Dim the screen with a semi-transparent black overlay
        sf::RectangleShape overlay(sf::Vector2f(800.f, 600.f));
        overlay.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(overlay);

        // Draw central status message
        window.draw(statusText);
        
        // Draw instructions to return to menu
        sf::Text returnText;
        if (fontLoaded) returnText.setFont(font);
        returnText.setCharacterSize(20);
        returnText.setFillColor(sf::Color::Yellow);
        returnText.setString("[R] pour Rejouer  -  [Entree] pour Menu");
        sf::FloatRect bounds = returnText.getLocalBounds();
        returnText.setOrigin(bounds.left + bounds.width/2.0f, bounds.top + bounds.height/2.0f);
        returnText.setPosition(400.f, 350.f);
        window.draw(returnText);
    }

    // Display the newly rendered frame
    window.display();
}