// Include the Platform header file
#include "Platform.hpp"

// Constructor initializing the movement speed and setting up visual properties
Platform::Platform(float height, float startX, float length, const sf::Texture& tex, bool isValidTex) : speed(350.f) {
    // Set up the fallback rectangle shape with the requested length and a fixed height of 40
    fallbackShape.setSize(sf::Vector2f(length, 40.f));
    // Set the fallback shape's color to a brown hue (R=139, G=69, B=19)
    fallbackShape.setFillColor(sf::Color(139, 69, 19)); 
    // Position the fallback shape at the specified X and Y coordinates
    fallbackShape.setPosition(startX, height);
    
    // Store whether the provided texture is valid
    hasTexture = isValidTex;
    
    // If a valid texture was provided, configure the sprite
    if (hasTexture) {
        // Apply the texture to the sprite
        sprite.setTexture(tex);
        // Position the sprite at the specified coordinates
        sprite.setPosition(startX, height);
        // Get the original width of the texture
        float texWidth = tex.getSize().x;
        // Get the original height of the texture
        float texHeight = tex.getSize().y;
        // Scale the sprite so its width matches 'length' and its height matches 40.f
        sprite.setScale(length / texWidth, 40.f / texHeight);
    }
}

// Destructor definition (empty because there are no dynamic allocations inside Platform)
Platform::~Platform() {}

// Update method called every frame to animate movement
void Platform::update(float deltaTime) {
    // If using a texture, move the sprite to the left based on speed and time
    if (hasTexture) sprite.move(-speed * deltaTime, 0.f);
    // Always move the fallback shape to the left to keep them synchronized
    fallbackShape.move(-speed * deltaTime, 0.f);
}

// Draw method to render the platform
void Platform::draw(sf::RenderWindow& window) {
    // Prioritize drawing the textured sprite if available
    if (hasTexture) window.draw(sprite);
    // Otherwise, draw the colored fallback rectangle
    else window.draw(fallbackShape);
}

// Returns the collision boundary box for the platform
sf::FloatRect Platform::getBounds() const {
    // Return the global bounding box of the sprite if it has a texture
    if (hasTexture) return sprite.getGlobalBounds();
    // Return the global bounding box of the fallback shape if untextured
    return fallbackShape.getGlobalBounds();
}

// Checks if the platform has scrolled past the left edge of the screen
bool Platform::isOffScreen() const {
    // Calculate the rightmost X coordinate (position X + width) depending on whether texture or fallback is used
    float x = hasTexture ? sprite.getPosition().x + sprite.getGlobalBounds().width : fallbackShape.getPosition().x + fallbackShape.getSize().x;
    // Return true if the rightmost coordinate is negative (completely off-screen to the left)
    return x < 0;
}
