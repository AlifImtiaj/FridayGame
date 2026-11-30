#include "SpriteRenderer.h"
#include <iostream>

namespace Friday {
SpriteRenderer::SpriteRenderer() : m_position({0,0}),  m_scale({1,1}), m_rotation(0.f), m_usesSpriteSheet(false), m_currentFrameIndex(0)
{
}

void SpriteRenderer::UpdateTransform() {
    if (m_texture == nullptr) return;
    if (!m_usesSpriteSheet) {
        m_sourceRect = {0, 0, m_texture->textureSize.x, m_texture->textureSize.y};
        m_destinationRect = {m_position.x, m_position.y, m_scale.x * m_texture->textureSize.x, m_scale.y * m_texture->textureSize.y};
    }
    else {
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
        SDL_Log("TEXTURE NULL ERROR\n");
        return;
    }
    m_texture = texture2D;
    UpdateTransform();
}

// setter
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
}

void SpriteRenderer::SetCurrentFrame(int currentFrame) {
    m_currentFrameIndex = currentFrame;
}

void SpriteRenderer::SetTextureScaleMode() {
    if (m_texture == nullptr || m_texture->GetTexture() == nullptr) {
        SDL_Log("No texture found. Error from %s function\n", __func__);
        return;
    }
    SDL_SetTextureScaleMode(m_texture->GetTexture(), SDL_SCALEMODE_NEAREST);
}

// Getter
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

void SpriteRenderer::FlipHorizontal(bool flip) {
    m_flipHorizontally = flip;
    SetFlipMode();
}

void SpriteRenderer::FlipVertical(bool flip) {
    m_flipVertically = flip;
    SetFlipMode();
}

void SpriteRenderer::Render(SDL_Renderer *renderer) {
    UpdateTransform();
    if (!m_texture || !m_texture->GetTexture() || !renderer) return;
    SDL_RenderTextureRotated(renderer, m_texture->GetTexture(), &m_sourceRect, &m_destinationRect, m_rotation, NULL, m_flipMode);
}

}