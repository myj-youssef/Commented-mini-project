// Header guard to prevent multiple inclusions of this file during compilation
#ifndef COLLECTIBLE_HPP
#define COLLECTIBLE_HPP

// Include SFML Graphics module for rendering shapes and sprites
#include <SFML/Graphics.hpp>

// Class representing items the player can pick up in the game
class Collectible {
private: // Private attributes to maintain encapsulation
    // The speed at which the collectible moves to the left (simulating player running right)
    float speed;
    // Sprite used to render the texture
    sf::Sprite sprite;
    // Fallback circular shape used if the texture cannot be loaded
    sf::CircleShape fallbackShape;
    // Flag indicating if a valid texture is present
    bool hasTexture;
    // Flag indicating if the player has successfully collected this item
    bool collected;
    
public:
    // Constructor taking the vertical height, starting X position, texture reference, and validity flag
    Collectible(float height, float startX, const sf::Texture& tex, bool isValidTex);
    
    // Destructor to clean up resources when the collectible is destroyed
    ~Collectible();

    // Updates the collectible's position based on delta time
    void update(float deltaTime);
    
    // Renders the collectible to the provided game window
    void draw(sf::RenderWindow& window);
    
    // Returns the bounding box of the collectible for collision detection
    sf::FloatRect getBounds() const;
    
    // Checks if the collectible has moved completely off the left side of the screen
    bool isOffScreen() const;
    
    // Getter returning true if the collectible has already been picked up
    bool isCollected() const { return collected; }
    
    // Method to mark the collectible as picked up, so it is no longer drawn or active
    void collect() { collected = true; }
};

// End of header guard
#endif // COLLECTIBLE_HPP
