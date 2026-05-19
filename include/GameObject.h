#pragma once

// ============================================================
//  GameObject.h
//  Abstract base class for all game objects.
//  Enforces UI / Data duty separation via pure virtual methods.
// ============================================================

class GameObject
{
public:
    // Virtual destructor ensures proper cleanup for derived classes
    virtual ~GameObject() = default;

    // --- Data / Logic duty ---
    // Handles physics, input, state changes, etc.
    virtual void Update() = 0;

    // --- UI / Draw duty ---
    // Handles all Raylib draw calls. Must NOT mutate game state.
    virtual void Draw() = 0;
};
