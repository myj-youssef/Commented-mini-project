// Header guard to prevent multiple inclusions of this file during compilation
#ifndef PLAYER_HPP
#define PLAYER_HPP

// Include the SFML Graphics module for rendering and visual elements
#include <SFML/Graphics.hpp>
// Include the standard vector library for dynamic arrays
#include <vector>

// Forward declaration of the Platform class to use it without including the full header
class Platform;

/**
 * @brief Player class encapsulating the logic and physics of the avatar.
 * It respects encapsulation (private attributes) and memory optimization
 * by using Texture references passed without duplicating data.
 */
class Player {
private:
    // Vertical velocity for jumping and falling
    float velocityY;
    // Gravity constant affecting the player's downward acceleration
    float gravity;
    // Force applied when the player jumps
    float jumpForce;
    // Horizontal speed of the player
    float speedX;
    // Y-coordinate representing the ground level
    float groundHeight;
    // Boolean flag tracking if the player is currently in the air
    bool isJumping;
    // Boolean flag tracking if the player is currently ducking
    bool isDucking;
    
    // Maximum number of lives the player can have
    int maxLives;
    // Current number of lives the player has remaining
    int currentLives;
    // Timer to track how long the player remains invincible after taking damage
    float invincibilityTimer;
    
    // Fallback rectangle shape to render if texture assets are missing
    sf::RectangleShape fallbackShape;
    
    // The main Sprite object which visually represents the player on screen
    sf::Sprite sprite;
    
    // Constant pointer to the first running animation frame texture
    const sf::Texture* pTexRun1;
    // Constant pointer to the second running animation frame texture
    const sf::Texture* pTexRun2;
    // Constant pointer to the ducking animation texture
    const sf::Texture* pTexDuck;

    // Boolean flag indicating if the first run texture is successfully loaded
    bool hasTexRun1;
    // Boolean flag indicating if the second run texture is successfully loaded
    bool hasTexRun2;
    // Boolean flag indicating if the duck texture is successfully loaded
    bool hasTexDuck;

    // Timer to track animation frame transitions
    float animTimer;
    // Integer indicating the current animation frame (1 or 2)
    int currentFrame;
    // Normal standing width of the player
    float normalWidth;
    // Normal standing height of the player
    float normalHeight;

public:
    // Default constructor for creating an empty Player object
    Player();
    
    // Parameterized constructor to initialize the player with specific textures and states
    Player(const sf::Texture& texR1, bool hasT1, const sf::Texture& texR2, bool hasT2, const sf::Texture& texD, bool hasTD);
    
    // Destructor to clean up resources when the Player object is destroyed
    ~Player();

    // Method to update player physics, animations, and collisions every frame
    void update(float deltaTime, const std::vector<Platform*>& platforms, bool moveLeft, bool moveRight);
    
    // Method to render the player (either sprite or fallback shape) to the game window
    void draw(sf::RenderWindow& window);
    
    // Method triggered to make the player jump
    void jump();
    
    // Method triggered to make the player duck (reduce height)
    void duck();
    
    // Method triggered to make the player stand up from a ducking state
    void standUp();

    // Method to handle the player taking damage, returns true if dead
    bool takeDamage();
    
    // Getter method returning the current number of lives
    int getLives() const { return currentLives; }

    // Getter method returning the bounding box for collision detection
    sf::FloatRect getBounds() const;
    
    // Getter method returning the current position of the player (X, Y)
    sf::Vector2f getPosition() const;
};

// End of the header guard
#endif // PLAYER_HPP
