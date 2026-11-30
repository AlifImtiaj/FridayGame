#include "SpriteRenderer.h"
#include <iostream>

namespace Friday {
SpriteRenderer::SpriteRenderer() : m_position({0,0}),  m_scale({1,1}), m_rotation(0.f), m_usesSpriteSheet(false), m_currentFrameIndex(0)
{
}


// Updates the source and destination rectangles based on the sprite's current settings
void SpriteRenderer::UpdateTransform() {
    // self explainatory
    if (m_texture == nullptr) return;

    // Use the entire texture when sprite sheet mode is disabled
    if (!m_usesSpriteSheet) {
        // Defines the portion of the texture to render
        m_sourceRect = {0, 0, m_texture->textureSize.x, m_texture->textureSize.y};
        // Defines the sprite's position and displayed size
        m_destinationRect = {m_position.x, m_position.y, m_scale.x * m_texture->textureSize.x, m_scale.y * m_texture->textureSize.y};
    }
    // Select the current frame from the sprite sheet with the help of m_currentFrameIndex
    else {
        // Use the configured frame size to select the source rectangle
        m_sourceRect = {
            m_currentFrameIndex * m_texture->unitTextureSize.x,
            0 * m_texture->unitTextureSize.y,
            m_texture->unitTextureSize.x,
            m_texture->unitTextureSize.y
        };
        m_destinationRect = {
            m_position.x, m_position.y,
            m_scale.x * m_texture->unitTextureSize.x, m_scale.y * m_texture->unitTextureSize.y
        };
    }

}

// Updates the SDL flip mode based on the horizontal and vertical flip settings
void SpriteRenderer::SetFlipMode() {
    if (m_flipHorizontally && m_flipVertically)
        m_flipMode = SDL_FlipMode::SDL_FLIP_HORIZONTAL_AND_VERTICAL;
    else if (m_flipHorizontally)
        m_flipMode = SDL_FlipMode::SDL_FLIP_HORIZONTAL;
    else if (m_flipVertically)
        m_flipMode = SDL_FlipMode::SDL_FLIP_VERTICAL;
    else
        m_flipMode = SDL_FlipMode::SDL_FLIP_NONE;
}

void SpriteRenderer::SetTexture2D(Texture2D * texture2D) {
    if (texture2D == nullptr) {
        SDL_Log("Cannot set SpriteRenderer texture: texture is null.");
        return;
    }
    m_texture = texture2D;
    UpdateTransform();
}

void SpriteRenderer::SetPosition(glm::vec2 position) {
    m_position = position;
    UpdateTransform();
}

void SpriteRenderer::SetPosition(float x, float y) {
    m_position.x = x;
    m_position.y = y;
    UpdateTransform();
}
void SpriteRenderer::SetScale(glm::vec2 scale) {
    m_scale = scale;          
    UpdateTransform();
}
void SpriteRenderer::SetScale(float x, float y) {
    m_scale.x = x;
    m_scale.y = y;
    UpdateTransform();
}
void SpriteRenderer::SetRotation(float rotation) {
    m_rotation = rotation;
    UpdateTransform();
}

void SpriteRenderer::SetUsesSpriteSheet(bool isSpriteSheet) {
    m_usesSpriteSheet = isSpriteSheet;
    UpdateTransform();
}

void SpriteRenderer::SetCurrentFrame(int currentFrame) {
    m_currentFrameIndex = currentFrame;
    UpdateTransform();
}

// i will rename this function later in the future with added things
void SpriteRenderer::SetTextureScaleMode() {
    if (m_texture == nullptr || m_texture->GetTexture() == nullptr) {
        SDL_Log("Cannot set texture scale mode: no valid texture is assigned.");
        return;
    }
    SDL_SetTextureScaleMode(m_texture->GetTexture(), SDL_SCALEMODE_NEAREST);
}

glm::vec2 SpriteRenderer::GetPosition() const{
    return m_position;
}
glm::vec2 SpriteRenderer::GetScale() const{
    return m_scale;
}
float SpriteRenderer::GetRotation() const{
    return m_rotation;
}
glm::vec2 SpriteRenderer::GetTextureSize() const{
    return m_texture->textureSize;
}

// Enables or disables horizontal flipping
void SpriteRenderer::FlipHorizontal(bool flip) {
    m_flipHorizontally = flip;
    SetFlipMode();
}

// Enables or disables vertical flipping
void SpriteRenderer::FlipVertical(bool flip) {
    m_flipVertically = flip;
    SetFlipMode();
}

// Updates the sprite's rectangles and renders it with the configured rotation and flip mode
void SpriteRenderer::Render(SDL_Renderer *renderer) {
    UpdateTransform();
    if (!m_texture || !m_texture->GetTexture() || !renderer) return;
    SDL_RenderTextureRotated(renderer, m_texture->GetTexture(), &m_sourceRect, &m_destinationRect, m_rotation, NULL, m_flipMode);
}

}