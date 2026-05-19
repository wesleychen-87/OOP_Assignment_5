// ============================================================
//  GameObjectFactory.cpp
//  Implementation of the GameObjectFactory class.
// ============================================================

#include "GameObjectFactory.h"
#include "Player.h"
#include "SimpleProp.h"

#include <algorithm>   // std::transform
#include <cctype>      // std::tolower

// Helper: normalise input to lowercase for case-insensitive matching
static std::string ToLower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return s;
}

// ---------------------------------------------------------------
// CreateObject(type) — uses default positions
// ---------------------------------------------------------------
GameObject* GameObjectFactory::CreateObject(const std::string& type)
{
    std::string t = ToLower(type);

    if (t == "player")
        return CreateObject(type, 400.0f, 300.0f);

    if (t == "simpleprop")
        return CreateObject(type, 200.0f, 200.0f);

    // Unknown type
    return nullptr;
}

// ---------------------------------------------------------------
// CreateObject(type, x, y) — explicit position
// ---------------------------------------------------------------
GameObject* GameObjectFactory::CreateObject(const std::string& type,
                                             float x, float y)
{
    std::string t = ToLower(type);

    if (t == "player")
    {
        return new Player(x, y);
    }

    if (t == "simpleprop")
    {
        // Default size 60x60, warm brown colour, labelled "CRATE"
        return new SimpleProp(x, y, 60.0f, 60.0f, { 139, 90, 43, 255 }, "CRATE");
    }

    // Unknown type — return nullptr; caller should check before use
    return nullptr;
}
