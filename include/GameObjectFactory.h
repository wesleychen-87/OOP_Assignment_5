#pragma once

// ============================================================
//  GameObjectFactory.h
//  Factory Pattern implementation.
//
//  Provides a single static factory method that accepts a type
//  string and returns a heap-allocated GameObject pointer.
//  Callers are responsible for lifetime management (or use
//  smart pointers as shown in main.cpp).
// ============================================================

#include "GameObject.h"
#include <string>

class GameObjectFactory
{
public:
    // Supported type strings:
    //   "player"     -> returns new Player  (default position 400, 300)
    //   "simpleprop" -> returns new SimpleProp (default position 200, 200)
    //
    // Returns nullptr for unknown type strings.
    static GameObject* CreateObject(const std::string& type);

    // Overload: create with an explicit position
    static GameObject* CreateObject(const std::string& type,
                                    float x, float y);

private:
    // Static-only class — no construction allowed
    GameObjectFactory() = delete;
};
