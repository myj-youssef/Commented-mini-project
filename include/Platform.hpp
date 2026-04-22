// Header guard to prevent multiple inclusions of this file during compilation
#ifndef PLATFORM_HPP
#define PLATFORM_HPP

// Include SFML Graphics module for rendering shapes and sprites
#include <SFML/Graphics.hpp>

// Class representing a floating platform the player can stand on
class Platform {
private: // Private attributes to enforce encapsulation
    // Movement speed of the platform (moves left to simulate forward running)
    float speed;
    // Sprite object used to display the platform's texture
    sf::Sprite sprite;
    // Fallback rectangle shape used if the texture cannot be loaded
    sf::RectangleShape fallbackShape;
    // Boolean flag indicating if a valid texture was provided
    bool hasTexture;
    
public:
    // Constructor taking the Y-height, starting X position, width of the platform, texture, and a valid flag
    Platform(float height, float startX, float length, const sf::Texture& tex, bool isValidTex);
    
    // Destructor to clean up resources when the platform is destroyed
    ~Platform();

    // Updates the platform's position each frame based on delta time
    void update(float deltaTime);
    
    // Renders the platform (either sprite or fallback shape) to the game window
    void draw(sf::RenderWindow& window);
    
    // Returns the bounding box of the platform, used for collision detection with the player
    sf::FloatRect getBounds() const;
    
    // Checks if the platform has moved entirely past the left edge of the screen
    bool isOffScreen() const;
};

// End of header guard
#endif // PLATFORM_HPP
