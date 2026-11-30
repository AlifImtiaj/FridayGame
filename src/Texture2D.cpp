#include "Texture2D.h"

namespace Friday {
Texture2D::Texture2D(glm::vec2 unitTexSize) : unitTextureSize(unitTexSize) {    
}

Texture2D::~Texture2D() {
    if (m_texture) SDL_DestroyTexture(m_texture);
}
void Texture2D::AcquireRenderer(SDL_Renderer *renderer) {
    m_renderer = renderer;
}

bool Texture2D::CreateTextureFromPath(const std::string &filepath) {
    if (!m_renderer) {
        SDL_Log("No renderer acquired\n");
        return false;
    }

    SDL_Surface * surface = IMG_Load(filepath.c_str());

    if (!surface) {
        SDL_Log("Failed to load image '%s'. Error: %s", filepath.c_str(), SDL_GetError());
        return false;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);;

    if (!texture) {
        SDL_Log("Failed to create texture. Error: %s", SDL_GetError());
        SDL_DestroySurface(surface);
        return false;
    }
    glm::vec2 size { static_cast<float>(surface->w), static_cast<float>(surface->h) };
    SDL_DestroySurface(surface);

    if (m_texture) {
        SDL_DestroyTexture(m_texture);
    }
    m_texture = texture;
    textureSize = size;

    return true;
}

// the previous implementation had an issue where the existing m_texture could be 
// destroyed before the replacement was successfully created, if loading or creating 
// the new texture failed, the old texture would be lost permanently

// i did analysis using AI on this code and AI pointed that issue

SDL_Texture *Texture2D::GetTexture() const {
    return m_texture;
}
}