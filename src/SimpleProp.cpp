// ============================================================
//  SimpleProp.cpp
//  Implementation of the SimpleProp class.
// ============================================================

#include "SimpleProp.h"
#include "raylib.h"

// ---------------------------------------------------------------
SimpleProp::SimpleProp(float x, float y, float width, float height,
                       Color color, const std::string& label)
    : m_rect{ x, y, width, height }
    , m_color(color)
    , m_label(label)
{
}

// ---------------------------------------------------------------
// Update() — Data / Logic duty
//   Static props have no behaviour; this is an intentional no-op.
//   The override still satisfies the pure virtual contract.
// ---------------------------------------------------------------
void SimpleProp::Update()
{
    // Static object — no state changes required.
}

// ---------------------------------------------------------------
// Draw() — UI duty
//   Draws a filled + outlined rectangle and a text label above it.
//   Must NOT modify game state.
// ---------------------------------------------------------------
void SimpleProp::Draw()
{
    // Drop shadow (offset rectangle, semi-transparent)
    Rectangle shadow = { m_rect.x + 4.0f, m_rect.y + 4.0f,
                         m_rect.width,     m_rect.height };
    DrawRectangleRec(shadow, Fade(BLACK, 0.35f));

    // Main filled rectangle
    DrawRectangleRec(m_rect, m_color);

    // Border outline
    DrawRectangleLinesEx(m_rect, 2.0f, Fade(WHITE, 0.6f));

    // Cross lines to suggest a crate / box texture
    DrawLine(
        static_cast<int>(m_rect.x),
        static_cast<int>(m_rect.y),
        static_cast<int>(m_rect.x + m_rect.width),
        static_cast<int>(m_rect.y + m_rect.height),
        Fade(WHITE, 0.15f)
    );
    DrawLine(
        static_cast<int>(m_rect.x + m_rect.width),
        static_cast<int>(m_rect.y),
        static_cast<int>(m_rect.x),
        static_cast<int>(m_rect.y + m_rect.height),
        Fade(WHITE, 0.15f)
    );

    // Label above the prop
    DrawText(
        m_label.c_str(),
        static_cast<int>(m_rect.x),
        static_cast<int>(m_rect.y - 16),
        12,
        LIGHTGRAY
    );
}
