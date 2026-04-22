// Header guard to prevent multiple inclusions of this file during compilation
#ifndef OBSTACLE_HPP
#define OBSTACLE_HPP

// Include SFML Graphics module for rendering shapes and sprites
#include <SFML/Graphics.hpp>
// Include input/output stream for debugging purposes
#include <iostream>

/**
 * @brief Base class for all obstacles in the game.
 * Implements the Single Responsibility Principle (SRP) and Abstraction.
 * Memory management for fallback shapes is handled using raw pointers
 * to demonstrate fundamental C++ memory lifecycle concepts.
 */
class Obstacle {
protected: // Protected access so derived classes can use these members
    // Movement speed of the obstacle
    float speed;
    // Sprite object to display the texture
    sf::Sprite sprite;
    // Boolean flag indicating if a valid texture was provided
    bool hasTexture;
    // Pointer to a polymorphic SFML shape used as a visual fallback if texture fails
    sf::Shape* fallbackShape; 

public:
    // Default constructor for the base obstacle
    Obstacle();
    
    // Virtual destructor ensuring proper cleanup of derived class resources
    virtual ~Obstacle(); 

    // Virtual update method, allows derived classes to implement custom movement logic
    virtual void update(float deltaTime);
    
    // Virtual draw method to render either the sprite or the fallback shape
    virtual void draw(sf::RenderWindow& window);
    
    // Virtual method returning the bounding box for collision detection
    virtual sf::FloatRect getBounds() const;
    
    // Virtual method to check if the obstacle has moved off the left side of the screen
    virtual bool isOffScreen() const;
};

// Derived class representing a basic Enemy obstacle
class Enemy : public Obstacle {
public:
    // Constructor taking ground height, spawn X position, texture reference, and validity flag
    Enemy(float groundHeight, float startX, const sf::Texture& tex, bool isValidTex);
    
    // Destructor overriding the base destructor
    ~Enemy() override;
    
    // Overridden getBounds method to provide a custom, tighter hitbox for the enemy
    sf::FloatRect getBounds() const override; 
};

// Derived class representing a Collectible Treasure (acts as an obstacle class structurally)
class Treasure : public Obstacle {
public:
    // Constructor taking air height, spawn X position, texture reference, and validity flag
    Treasure(float airHeight, float startX, const sf::Texture& tex, bool isValidTex);
    
    // Destructor overriding the base destructor
    ~Treasure() override;
    
    // Overridden getBounds method to provide a custom hitbox for the treasure
    sf::FloatRect getBounds() const override; 
};

// Derived class representing a Mine obstacle (usually placed on the ground)
class Mine : public Obstacle {
public:
    // Constructor taking ground height, spawn X position, texture reference, and validity flag
    Mine(float groundHeight, float startX, const sf::Texture& tex, bool isValidTex);
    
    // Destructor overriding the base destructor
    ~Mine() override;
};

// Derived class representing a flying Drone obstacle
class Drone : public Obstacle {
public:
    // Constructor taking air height, spawn X position, texture reference, and validity flag
    Drone(float airHeight, float startX, const sf::Texture& tex, bool isValidTex);
    
    // Destructor overriding the base destructor
    ~Drone() override;
};

// Derived class representing a Bird obstacle with special Kamikaze movement
class Bird : public Obstacle {
private:
    // Starting Y position used for movement calculations
    float startY;
    // Timer tracking how long the bird has been alive for potential wave patterns
    float timeAlive;
public:
    // Constructor taking air height, spawn X position, texture reference, and validity flag
    Bird(float airHeight, float startX, const sf::Texture& tex, bool isValidTex);
    
    // Destructor overriding the base destructor
    ~Bird() override;
    
    // Overridden update method implementing a unique Kamikaze diagonal trajectory
    void update(float deltaTime) override; 
};

// End of header guard
#endif // OBSTACLE_HPP
