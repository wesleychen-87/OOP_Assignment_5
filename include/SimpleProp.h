#pragma once

// ============================================================
//  SimpleProp.h
//  A static, decorative game object (e.g. a crate / barrel).
//  Demonstrates a second concrete GameObject without any
//  movement logic — its Update() is intentionally a no-op.
// ============================================================

#include "GameObject.h"
#include "raylib.h"
#include <string>

class SimpleProp : public GameObject
{
public:
    // Constructor: position, size, colour, and optional label
    SimpleProp(float x, float y, float width, float height,
               Color color, const std::string& label = "PROP");

    // --- GameObject interface ---
    // Update: no logic needed for a static prop (intentional no-op)
    void Update() override;

    // Draw: renders a rectangle with a border and text label
    void Draw() override;

    // Accessors
    Rectangle GetRect()  const { return m_rect;  }
    Color     GetColor() const { return m_color; }

private:
    Rectangle   m_rect;    // Position + dimensions
    Color       m_color;   // Fill colour
    std::string m_label;   // Text shown above the prop
};
