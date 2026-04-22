// Include the Player class definition
#include "Player.hpp"
// Include the Platform class definition to use platform boundaries for collision
#include "Platform.hpp"
// Include standard input/output stream for potential debugging
#include <iostream>
// Include cmath for math functions like fmod (modulo on floats) and abs
#include <cmath>

// Default constructor implementation
Player::Player() {
    // Initialize texture pointers to null by default
    pTexRun1 = nullptr;
    pTexRun2 = nullptr;
    pTexDuck = nullptr;
    
    // Initialize texture flags to false
    hasTexRun1 = false;
    hasTexRun2 = false;
    hasTexDuck = false;
}

/**
 * @brief Parameterized constructor using texture references
 * Optimizes memory footprint by avoiding texture duplication.
 */
Player::Player(const sf::Texture& texR1, bool hasT1, const sf::Texture& texR2, bool hasT2, const sf::Texture& texD, bool hasTD) {
    // Set normal width of the player slightly wider to match the aspect ratio
    normalWidth = 60.f;  
    // Set normal standing height of the player
    normalHeight = 80.f;
    // Set the Y-coordinate corresponding to the ground level
    groundHeight = 460.f;
    
    // Initial vertical velocity is zero
    velocityY = 0.f;
    // Gravity value pulling the player down
    gravity = 1500.f;
    // Initial impulse force when the player jumps (negative goes up)
    jumpForce = -700.f;
    // Horizontal movement speed
    speedX = 350.f;
    
    // Player starts on the ground, so not jumping
    isJumping = false;
    // Player starts standing, so not ducking
    isDucking = false;
    
    // Player gets a maximum of 2 lives
    maxLives = 2;
    // Set current lives to the maximum at the start
    currentLives = 2;
    // Timer for invincibility frames starts at 0 (not invincible)
    invincibilityTimer = 0.f;
    
    // Timer for running animation frames
    animTimer = 0.f;
    // Start at the first animation frame
    currentFrame = 1;

    // Initialize the visual fallback shape size
    fallbackShape.setSize(sf::Vector2f(normalWidth, normalHeight));
    // Set the fallback shape color to green
    fallbackShape.setFillColor(sf::Color::Green);
    // Position the fallback shape on the left side, resting on the ground
    fallbackShape.setPosition(100.f, groundHeight - normalHeight);

    // Store pointers to the passed textures if they were successfully loaded
    pTexRun1 = hasT1 ? &texR1 : nullptr;
    pTexRun2 = hasT2 ? &texR2 : nullptr;
    pTexDuck = hasTD ? &texD : nullptr;
    
    // Store boolean flags indicating which textures are available
    hasTexRun1 = hasT1;
    hasTexRun2 = hasT2;
    hasTexDuck = hasTD;

    // If the first running texture is available, set it up
    if (hasTexRun1) {
        // Apply the texture to the sprite
        sprite.setTexture(*pTexRun1);
        
        // Calculate the scale factor required to match the target normal width
        float sX = normalWidth / pTexRun1->getSize().x;
        // Calculate the scale factor required to match the target normal height
        float sY = normalHeight / pTexRun1->getSize().y;
        
        // Scale the sprite accordingly
        sprite.setScale(sX, sY);
        // Position the sprite on the ground
        sprite.setPosition(100.f, groundHeight - sprite.getGlobalBounds().height);
    }
}

// Destructor definition (currently empty as no dynamic memory is allocated by Player directly)
Player::~Player() {}

// Method called every frame to update player state
void Player::update(float deltaTime, const std::vector<Platform*>& platforms, bool moveLeft, bool moveRight) {
    // Check if the player is currently invincible after taking damage
    if (invincibilityTimer > 0.f) {
        // Decrease the timer by the time elapsed since the last frame
        invincibilityTimer -= deltaTime;
        
        // If textures are available, handle the blinking effect
        if (hasTexRun1 || hasTexDuck) {
            // Use fmod to make the sprite blink transparent every 0.1 seconds
            if (fmod(invincibilityTimer, 0.2f) < 0.1f) {
                // Set alpha to 128 (semi-transparent)
                sprite.setColor(sf::Color(255, 255, 255, 128));
            } else {
                // Set alpha to 255 (fully opaque)
                sprite.setColor(sf::Color(255, 255, 255, 255));
            }
        }
    } else {
        // If not invincible, ensure the sprite is fully visible
        if (hasTexRun1 || hasTexDuck) sprite.setColor(sf::Color(255, 255, 255, 255));
    }

    // Get the current horizontal position of the player
    float currentX = getPosition().x;
    
    // If moving right and not at the right screen edge (800.f)
    if (moveRight && currentX + normalWidth < 800.f) {
        // Move the sprite to the right based on speed and delta time
        if (hasTexRun1 || hasTexDuck) sprite.move(speedX * deltaTime, 0);
        // Move the fallback shape as well
        fallbackShape.move(speedX * deltaTime, 0);
    } 
    // If moving left and not at the left screen edge (0.f)
    else if (moveLeft && currentX > 0.f) {
        // Move the sprite to the left
        if (hasTexRun1 || hasTexDuck) sprite.move(-speedX * deltaTime, 0);
        // Move the fallback shape as well
        fallbackShape.move(-speedX * deltaTime, 0);
    }

    // Handle jumping and gravity logic
    if (isJumping) {
        // Apply gravity to vertical velocity (accelerate downwards)
        velocityY += gravity * deltaTime;
        
        // Move fallback shape vertically based on current velocity
        fallbackShape.move(0, velocityY * deltaTime);
        // Move sprite vertically if available
        if (hasTexRun1) sprite.move(0, velocityY * deltaTime);
        
        // Calculate the current Y position of the player's bottom edge (feet)
        float currentY = hasTexRun1 ? sprite.getPosition().y + sprite.getGlobalBounds().height : fallbackShape.getPosition().y + fallbackShape.getSize().y;
        
        // Default target landing position is the ground
        float targetY = groundHeight;
        
        // Get the player's collision bounding box
        sf::FloatRect playerBounds = getBounds();
        
        // Check platform collisions only if the player is falling downward
        if (velocityY > 0) { 
            // Iterate over all platforms
            for (Platform* plat : platforms) {
                // Get the bounding box of the current platform
                sf::FloatRect pBounds = plat->getBounds();
                
                // Check if player is horizontally aligned with the platform
                if (playerBounds.left + playerBounds.width > pBounds.left && playerBounds.left < pBounds.left + pBounds.width) {
                    
                    // Calculate the player's previous bottom edge position (before the movement this frame)
                    float playerPrevBottom = currentY - (velocityY * deltaTime);
                    
                    // If the player was above the platform last frame and is now below or at its top surface
                    if (playerPrevBottom <= pBounds.top + 15.f && currentY >= pBounds.top) {
                        // Set the landing target to the top of the platform
                        targetY = pBounds.top;
                        break; // Stop checking further platforms since we landed
                    }
                }
            }
        }
        
        // If the player has reached or passed their target Y position (landed)
        if (currentY >= targetY) {
            // Snap sprite exactly to the surface
            if (hasTexRun1) sprite.setPosition(sprite.getPosition().x, targetY - sprite.getGlobalBounds().height);
            // Snap fallback shape exactly to the surface
            fallbackShape.setPosition(fallbackShape.getPosition().x, targetY - fallbackShape.getSize().y);
            
            // Player is no longer jumping
            isJumping = false;
            // Reset vertical velocity
            velocityY = 0.f;
        }
    } else {
        // Player is not jumping (assumed on the ground or a platform)
        // Check if player should fall off a platform
        float currentY = hasTexRun1 ? sprite.getPosition().y + sprite.getGlobalBounds().height : fallbackShape.getPosition().y + fallbackShape.getSize().y;
        
        // If the player is above the base ground height
        if (currentY < groundHeight) {
            bool onPlatform = false;
            sf::FloatRect playerBounds = getBounds();
            
            // Iterate over all platforms to see if player is still standing on one
            for (Platform* plat : platforms) {
                sf::FloatRect pBounds = plat->getBounds();
                
                // Check horizontal overlap
                if (playerBounds.left + playerBounds.width > pBounds.left && playerBounds.left < pBounds.left + pBounds.width) {
                    // Check if player's feet are exactly on the platform top (with minor margin)
                    if (std::abs(currentY - pBounds.top) < 5.f) {
                        onPlatform = true; // Player is standing on this platform
                        break;
                    }
                }
            }
            
            // If the player is not on any platform, they must fall
            if (!onPlatform) {
                isJumping = true; // Set to jump state (in air)
                velocityY = 0.f;  // Start with 0 downward velocity
            }
        }

        // Handle running animation if the player is not ducking and textures exist
        if (!isDucking && (hasTexRun1 || hasTexRun2)) {
            // Only animate if the player is moving left or right
            if (moveRight || moveLeft) {
                // Increment animation timer
                animTimer += deltaTime;
                
                // Switch frame every 0.15 seconds
                if (animTimer > 0.15f) { 
                    animTimer = 0.f; // Reset timer
                    // Toggle current frame between 1 and 2
                    currentFrame = (currentFrame == 1) ? 2 : 1;
                    
                    // Apply the correct texture based on the current frame
                    if (currentFrame == 1 && hasTexRun1) sprite.setTexture(*pTexRun1);
                    else if (currentFrame == 2 && hasTexRun2) sprite.setTexture(*pTexRun2);
                }
            } else {
                // If not moving, reset to the idle (standing) frame
                currentFrame = 1;
                if (hasTexRun1) sprite.setTexture(*pTexRun1);
                animTimer = 0.f; // Reset timer
            }
        }
    }
}

// Method to render the player
void Player::draw(sf::RenderWindow& window) {
    // If textures are available, draw the sprite
    if (hasTexRun1 || hasTexDuck) window.draw(sprite);
    // Otherwise, draw the colored fallback rectangle
    else window.draw(fallbackShape);
}

// Method called to make the player jump
void Player::jump() {
    // Only jump if not already jumping and not ducking
    if (!isJumping && !isDucking) {
        isJumping = true; // Mark player as airborne
        velocityY = jumpForce; // Apply upward force
    }
}

// Method called to make the player duck
void Player::duck() {
    // Only duck if not already ducking
    if (!isDucking) { 
        isDucking = true; // Mark player as ducking
        
        // Save the old bottom position (feet) to realign correctly after changing height
        float oldBottom = fallbackShape.getPosition().y + fallbackShape.getSize().y;
        if (hasTexRun1 || hasTexDuck) {
            oldBottom = sprite.getPosition().y + sprite.getGlobalBounds().height;
        }
        
        // Halve the height of the fallback shape
        fallbackShape.setSize(sf::Vector2f(normalWidth, normalHeight / 2.f));
        // Change color to darker green to indicate ducking
        fallbackShape.setFillColor(sf::Color(0, 200, 0)); 
        
        // Apply duck texture if available
        if (hasTexDuck) {
            sprite.setTexture(*pTexDuck);
            float sX = normalWidth / pTexDuck->getSize().x;
            float sY = (normalHeight / 2.f) / pTexDuck->getSize().y;
            sprite.setScale(sX, sY);
        } else if (hasTexRun1) {
            // Fallback: squish the running texture if duck texture is missing
            float sX = normalWidth / pTexRun1->getSize().x;
            float sY = (normalHeight / 2.f) / pTexRun1->getSize().y;
            sprite.setScale(sX, sY);
        }

        // Re-position the player so their feet remain at the same level
        fallbackShape.setPosition(fallbackShape.getPosition().x, oldBottom - fallbackShape.getSize().y);
        if (hasTexDuck || hasTexRun1) {
            sprite.setPosition(sprite.getPosition().x, oldBottom - sprite.getGlobalBounds().height);
        }

        // Fast-Fall logic: If ducking while moving up in the air, cancel upward velocity
        if (isJumping && velocityY < 0.f) {
            velocityY = 0.f; 
        }
    }
}

// Method called to stop ducking
void Player::standUp() {
    if (isDucking) {
        isDucking = false; // Mark player as standing
        
        // Save the old bottom position to prevent clipping into the ground
        float oldBottom = fallbackShape.getPosition().y + fallbackShape.getSize().y;
        if (hasTexRun1 || hasTexDuck) {
            oldBottom = sprite.getPosition().y + sprite.getGlobalBounds().height;
        }
        
        // Restore fallback shape's original height and color
        fallbackShape.setSize(sf::Vector2f(normalWidth, normalHeight));
        fallbackShape.setFillColor(sf::Color::Green);
        
        // Restore original running texture and scale
        if (hasTexRun1) {
            float sX = normalWidth / pTexRun1->getSize().x;
            float sY = normalHeight / pTexRun1->getSize().y;
            sprite.setScale(sX, sY);
            sprite.setTexture(*pTexRun1);
        }

        // Re-position the player so their feet remain at the same level
        fallbackShape.setPosition(fallbackShape.getPosition().x, oldBottom - fallbackShape.getSize().y);
        if (hasTexRun1) {
            sprite.setPosition(sprite.getPosition().x, oldBottom - sprite.getGlobalBounds().height);
        }
    }
}

// Returns a customized hitbox to make collision detection more forgiving
sf::FloatRect Player::getBounds() const {
    if (hasTexRun1 || hasTexDuck) {
        // Get the actual sprite bounds
        sf::FloatRect bounds = sprite.getGlobalBounds();
        
        // Shrink the hitbox slightly (20% from left, width reduced to 60%)
        bounds.left += bounds.width * 0.2f;
        bounds.width *= 0.6f;
        
        // Shrink the top by 10% and overall height by 10%
        bounds.top += bounds.height * 0.1f;
        bounds.height *= 0.9f;
        
        return bounds;
    }
    // Return standard fallback shape bounds if no texture
    return fallbackShape.getGlobalBounds();
}

// Returns the top-left position of the player
sf::Vector2f Player::getPosition() const {
    return hasTexRun1 || hasTexDuck ? sprite.getPosition() : fallbackShape.getPosition();
}

// Handles damage taken by the player
bool Player::takeDamage() {
    // If player is currently invincible, ignore damage
    if (invincibilityTimer > 0.f) return false;
    
    // Decrement life count
    currentLives--;
    
    // If no lives remain, return true indicating the player is dead
    if (currentLives <= 0) return true;
    
    // Grant 1.5 seconds of invincibility after taking damage
    invincibilityTimer = 1.5f;
    
    // Return false, player is still alive
    return false;
}
