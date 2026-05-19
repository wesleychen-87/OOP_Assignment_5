// ============================================================
//  Player.cpp
//  Implementation of the Player class.
// ============================================================

#include "Player.h"
#include "raylib.h"

// ---------------------------------------------------------------
Player::Player(float startX, float startY)
    : m_position{ startX, startY }
    , m_radius(20.0f)
    , m_speed(200.0f)
    , m_color(SKYBLUE)
{
}

// ---------------------------------------------------------------
// Update() — Data / Logic duty
//   Reads WASD input and translates the player position.
//   Uses frame-time (GetFrameTime) for smooth, FPS-independent movement.
// ---------------------------------------------------------------
void Player::Update()
{
    float dt = GetFrameTime();

    if (IsKeyDown(KEY_W)) m_position.y -= m_speed * dt;
    if (IsKeyDown(KEY_S)) m_position.y += m_speed * dt;
    if (IsKeyDown(KEY_A)) m_position.x -= m_speed * dt;
    if (IsKeyDown(KEY_D)) m_position.x += m_speed * dt;

    // Clamp within screen boundaries so the player never leaves the window
    float screenW = static_cast<float>(GetScreenWidth());
    float screenH = static_cast<float>(GetScreenHeight());

    if (m_position.x - m_radius < 0.0f)         m_position.x = m_radius;
    if (m_position.x + m_radius > screenW)       m_position.x = screenW - m_radius;
    if (m_position.y - m_radius < 0.0f)         m_position.y = m_radius;
    if (m_position.y + m_radius > screenH)       m_position.y = screenH - m_radius;
}

// ---------------------------------------------------------------
// Draw() — UI duty
//   Renders the player as a filled circle with an outline and
//   a small "eye" dot so orientation is visually clear.
//   Must NOT modify any game state.
// ---------------------------------------------------------------
void Player::Draw()
{
    // Outer glow ring
    DrawCircleV(m_position, m_radius + 4.0f, Fade(m_color, 0.25f));

    // Main body
    DrawCircleV(m_position, m_radius, m_color);

    // Outline
    DrawCircleLines(
        static_cast<int>(m_position.x),
        static_cast<int>(m_position.y),
        m_radius,
        WHITE
    );

    // Small eye dot
    Vector2 eyePos = { m_position.x + m_radius * 0.35f,
                       m_position.y - m_radius * 0.35f };
    DrawCircleV(eyePos, 4.0f, DARKBLUE);

    // HUD label
    DrawText(
        "PLAYER",
        static_cast<int>(m_position.x - m_radius),
        static_cast<int>(m_position.y - m_radius - 18),
        12,
        WHITE
    );
}
