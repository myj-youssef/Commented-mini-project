// Include the Obstacle header file defining the classes
#include "Obstacle.hpp"

// --- OBSTACLE BASE CLASS IMPLEMENTATION ---

// Default constructor for the base Obstacle class
// Initializes default speed to 350, indicates no texture by default, and sets fallback shape pointer to null
Obstacle::Obstacle() : speed(350.f), hasTexture(false), fallbackShape(nullptr) {}

// Virtual destructor for the base Obstacle class
Obstacle::~Obstacle() {
    // Check if a fallback shape was dynamically allocated
    if (fallbackShape != nullptr) {
        // Free the memory allocated for the fallback shape to prevent memory leaks
        delete fallbackShape;
        // Reset pointer to null after deletion as a safety measure
        fallbackShape = nullptr;
    }
}

// Update method called every frame to move the obstacle
void Obstacle::update(float deltaTime) {
    // If a texture is used, move the sprite to the left based on speed and delta time
    if (hasTexture) sprite.move(-speed * deltaTime, 0.f);
    // If a fallback shape is used, move it to the left identically
    if (fallbackShape) fallbackShape->move(-speed * deltaTime, 0.f);
}

// Draw method to render the obstacle to the window
void Obstacle::draw(sf::RenderWindow& window) {
    // Prioritize drawing the sprite if a valid texture is loaded
    if (hasTexture) {
        window.draw(sprite);
    } 
    // Otherwise, draw the generated fallback shape
    else if (fallbackShape) {
        window.draw(*fallbackShape);
    }
}

// Returns the bounding box of the obstacle for collision detection
sf::FloatRect Obstacle::getBounds() const {
    // Return the sprite's global bounding box if it has a texture
    if (hasTexture) return sprite.getGlobalBounds();
    // Return the fallback shape's global bounding box if it exists
    if (fallbackShape) return fallbackShape->getGlobalBounds();
    // Return an empty rect if neither exists (should not happen in normal flow)
    return sf::FloatRect();
}

// Checks if the obstacle has entirely left the left side of the screen
bool Obstacle::isOffScreen() const {
    // Variable to hold the right-most X coordinate of the obstacle
    float x = 0;
    // Calculate right-most coordinate using the sprite
    if (hasTexture) {
        x = sprite.getPosition().x + sprite.getGlobalBounds().width;
    } 
    // Calculate right-most coordinate using the fallback shape
    else if (fallbackShape) {
        x = fallbackShape->getPosition().x + fallbackShape->getGlobalBounds().width;
    }
    // Return true if the right edge is past the left edge of the screen (X < 0)
    return x < 0;
}

// --- ENEMY CLASS IMPLEMENTATION ---

// Constructor for the Enemy derived class
Enemy::Enemy(float groundHeight, float startX, const sf::Texture& tex, bool isValidTex) {
    // Dynamically allocate a RectangleShape as the fallback for an enemy
    sf::RectangleShape* shape = new sf::RectangleShape(sf::Vector2f(40.f, 30.f));
    // Set fallback color to red
    shape->setFillColor(sf::Color::Red);
    // Position the shape so its bottom rests exactly on the ground line
    shape->setPosition(startX, groundHeight - 30.f);
    // Assign the dynamically allocated shape to the base class pointer (Polymorphism)
    fallbackShape = shape; 
    
    // Set texture availability flag based on parameter
    hasTexture = isValidTex;
    if (hasTexture) {
        // Apply the texture to the sprite
        sprite.setTexture(tex);
        // Calculate scale to make the enemy sprite 100x80 pixels
        float sX = 100.f / tex.getSize().x;
        float sY = 80.f / tex.getSize().y;
        sprite.setScale(sX, sY);
        // Position the sprite so its bottom rests exactly on the ground line
        sprite.setPosition(startX, groundHeight - sprite.getGlobalBounds().height);
    }
}

// Destructor for the Enemy class
Enemy::~Enemy() {}

// Custom tighter hitbox for the Enemy to make dodging fairer
sf::FloatRect Enemy::getBounds() const {
    // If using texture, shrink the collision box
    if (hasTexture) {
        sf::FloatRect bounds = sprite.getGlobalBounds();
        // Shift left edge right by 10% of width
        bounds.left += bounds.width * 0.1f;
        // Shrink width to 80% of original
        bounds.width *= 0.8f;
        // Shift top edge down by 20% of height
        bounds.top += bounds.height * 0.2f;
        // Shrink height to 80% of original
        bounds.height *= 0.8f;
        // Return modified, fairer bounds
        return bounds;
    }
    // If using fallback shape, rely on the base class implementation (exact box size)
    return Obstacle::getBounds();
}

// --- TREASURE CLASS IMPLEMENTATION ---

// Constructor for the Treasure derived class
Treasure::Treasure(float airHeight, float startX, const sf::Texture& tex, bool isValidTex) {
    // Make the treasure move 30% faster than standard obstacles
    speed = 350.f * 1.3f; 
    
    // Dynamically allocate a CircleShape as the fallback for a treasure
    sf::CircleShape* shape = new sf::CircleShape(20.f);
    // Set fallback color to orange
    shape->setFillColor(sf::Color(255, 165, 0));
    // Position the shape in the air
    shape->setPosition(startX, airHeight);
    // Assign to base class pointer
    fallbackShape = shape; 
    
    // Handle texture setup
    hasTexture = isValidTex;
    if (hasTexture) {
        // Apply texture
        sprite.setTexture(tex);
        // Scale to 60x60 pixels
        float sX = 60.f / tex.getSize().x;
        float sY = 60.f / tex.getSize().y;
        sprite.setScale(sX, sY);
        // Position the sprite in the air
        sprite.setPosition(startX, airHeight);
    }
}

// Destructor for the Treasure class
Treasure::~Treasure() {}

// Custom tighter hitbox for the Treasure
sf::FloatRect Treasure::getBounds() const {
    if (hasTexture) {
        sf::FloatRect bounds = sprite.getGlobalBounds();
        // Shrink box by 20% on all sides for a tighter pickup radius
        bounds.left += bounds.width * 0.2f;
        bounds.width *= 0.6f;
        bounds.top += bounds.height * 0.2f;
        bounds.height *= 0.6f;
        return bounds;
    }
    // Return base bounds if no texture
    return Obstacle::getBounds();
}

// --- MINE CLASS IMPLEMENTATION ---

// Constructor for the Mine derived class
Mine::Mine(float groundHeight, float startX, const sf::Texture& tex, bool isValidTex) {
    // Dynamically allocate a RectangleShape fallback
    sf::RectangleShape* shape = new sf::RectangleShape(sf::Vector2f(40.f, 40.f));
    // Set fallback color to gray
    shape->setFillColor(sf::Color(100, 100, 100));
    // Position the mine on the ground
    shape->setPosition(startX, groundHeight - 40.f);
    // Assign to base pointer
    fallbackShape = shape; 
    
    // Handle texture setup
    hasTexture = isValidTex;
    if (hasTexture) {
        sprite.setTexture(tex);
        // Scale to 50x50 pixels
        sprite.setScale(50.f / tex.getSize().x, 50.f / tex.getSize().y);
        // Position on the ground
        sprite.setPosition(startX, groundHeight - sprite.getGlobalBounds().height);
    }
}

// Destructor for the Mine class
Mine::~Mine() {}

// --- DRONE CLASS IMPLEMENTATION ---

// Constructor for the Drone derived class
Drone::Drone(float airHeight, float startX, const sf::Texture& tex, bool isValidTex) {
    // Increase speed by 20% compared to standard obstacles
    speed = 350.f * 1.2f; 
    
    // Dynamically allocate a RectangleShape fallback
    sf::RectangleShape* shape = new sf::RectangleShape(sf::Vector2f(50.f, 30.f));
    // Set fallback color to cyan
    shape->setFillColor(sf::Color::Cyan);
    // Position in the air
    shape->setPosition(startX, airHeight - 30.f);
    // Assign to base pointer
    fallbackShape = shape; 
    
    // Handle texture setup
    hasTexture = isValidTex;
    if (hasTexture) {
        sprite.setTexture(tex);
        // Scale to 70x40 pixels
        sprite.setScale(70.f / tex.getSize().x, 40.f / tex.getSize().y);
        // Position in the air
        sprite.setPosition(startX, airHeight - sprite.getGlobalBounds().height);
    }
}

// Destructor for the Drone class
Drone::~Drone() {}

// --- BIRD CLASS IMPLEMENTATION ---

// Constructor for the Bird derived class
Bird::Bird(float airHeight, float startX, const sf::Texture& tex, bool isValidTex) {
    // Store initial height for calculations
    startY = airHeight;
    // Initialize active time
    timeAlive = 0.f;
    
    // Dynamically allocate a RectangleShape fallback
    sf::RectangleShape* shape = new sf::RectangleShape(sf::Vector2f(40.f, 40.f));
    // Set fallback color to yellow
    shape->setFillColor(sf::Color::Yellow);
    // Position in the air
    shape->setPosition(startX, airHeight);
    // Assign to base pointer
    fallbackShape = shape; 
    
    // Handle texture setup
    hasTexture = isValidTex;
    if (hasTexture) {
        sprite.setTexture(tex);
        // Scale to 60x50 pixels
        sprite.setScale(60.f / tex.getSize().x, 50.f / tex.getSize().y);
        // Position in the air
        sprite.setPosition(startX, airHeight - sprite.getGlobalBounds().height);
    }
}

// Destructor for the Bird class
Bird::~Bird() {}

// Overridden update method to give the Bird a unique Kamikaze flight pattern
void Bird::update(float deltaTime) {
    // Calculate horizontal movement: moves left 50% faster than standard speed
    float moveX = -speed * 1.5f * deltaTime;
    // Calculate vertical movement: moves downward simultaneously (diagonal dive)
    float moveY = speed * 1.5f * 0.466f * deltaTime;
    
    // Apply calculated movement to sprite
    if (hasTexture) {
        sprite.move(moveX, moveY);
    }
    // Apply calculated movement to fallback shape
    if (fallbackShape) {
        fallbackShape->move(moveX, moveY);
    }
}
