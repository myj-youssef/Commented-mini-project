// Include the Collectible header file
#include "Collectible.hpp"

// Constructor initializing movement speed and setting the default state to uncollected
Collectible::Collectible(float height, float startX, const sf::Texture& tex, bool isValidTex) : speed(350.f), collected(false) {
    // Set up the fallback visual shape (a circle with radius 15)
    fallbackShape.setRadius(15.f);
    // Set the fallback shape's color to yellow
    fallbackShape.setFillColor(sf::Color::Yellow);
    // Position the shape based on provided coordinates
    fallbackShape.setPosition(startX, height);
    
    // Record whether the provided texture is valid
    hasTexture = isValidTex;
    
    // If a valid texture was provided, configure the sprite
    if (hasTexture) {
        // Set the texture for the sprite
        sprite.setTexture(tex);
        // Position the sprite
        sprite.setPosition(startX, height);
        // Get the width of the texture to calculate proper scaling
        float texWidth = tex.getSize().x;
        // Scale the sprite uniformly so its width becomes 30 pixels
        sprite.setScale(30.f / texWidth, 30.f / texWidth);
    }
}

// Destructor definition (empty as there are no dynamic allocations inside Collectible)
Collectible::~Collectible() {}

// Update method called each frame to animate movement
void Collectible::update(float deltaTime) {
    // If texture is valid, move the sprite to the left
    if (hasTexture) sprite.move(-speed * deltaTime, 0.f);
    // Always move the fallback shape to the left as well to keep them synced
    fallbackShape.move(-speed * deltaTime, 0.f);
}

// Draw method to render the collectible
void Collectible::draw(sf::RenderWindow& window) {
    // If the item has already been collected, do not draw it
    if (collected) return;
    
    // Draw the sprite if a valid texture is present
    if (hasTexture) window.draw(sprite);
    // Otherwise, draw the fallback shape
    else window.draw(fallbackShape);
}

// Returns the collision boundary box for the collectible
sf::FloatRect Collectible::getBounds() const {
    // Return the global bounding box of the sprite if textured
    if (hasTexture) return sprite.getGlobalBounds();
    // Return the global bounding box of the fallback circle if untextured
    return fallbackShape.getGlobalBounds();
}

// Checks if the collectible has passed the left edge of the screen
bool Collectible::isOffScreen() const {
    // Calculate the rightmost X coordinate depending on whether texture or fallback is used
    float x = hasTexture ? sprite.getPosition().x + sprite.getGlobalBounds().width : fallbackShape.getPosition().x + fallbackShape.getRadius() * 2;
    // Return true if the rightmost coordinate is negative (offscreen to the left)
    return x < 0;
}
