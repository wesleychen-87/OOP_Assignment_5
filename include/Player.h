#pragma once

// ============================================================
//  Player.h
//  Represents the user-controlled character.
//  Inherits from GameObject.
// ============================================================

#include "GameObject.h"
#include "raylib.h"

class Player : public GameObject
{
public:
    // Constructor: spawn at a given position
    Player(float startX, float startY);

    // --- GameObject interface ---
    // Update: processes WASD keyboard input and moves the player
    void Update() override;

    // Draw: renders a circle (+ direction indicator) for the player
    void Draw() override;

    // Accessors
    Vector2 GetPosition() const { return m_position; }
    float   GetRadius()   const { return m_radius;   }

private:
    Vector2 m_position;   // World-space centre position
    float   m_radius;     // Collision / visual radius
    float   m_speed;      // Movement speed (pixels / second)
    Color   m_color;      // Body fill colour
};
