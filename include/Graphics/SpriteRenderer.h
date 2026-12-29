#pragma once
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_render.h>
#include <glm/vec2.hpp>

#include "Texture2D.h"

namespace Friday {
    class SpriteRenderer {
    private:
        SDL_Renderer * m_renderer = nullptr;

        Texture2D * m_texture = nullptr;
    
        glm::vec2 m_position {0,0};
        glm::vec2 m_scale {1,1};

        float m_rotation = 0.0f;

        SDL_FRect m_sourceRect;
        SDL_FRect m_destinationRect;


        bool m_flipHorizontally = false;
        bool m_flipVertically = false;
        SDL_FlipMode m_flipMode = SDL_FlipMode::SDL_FLIP_NONE;

        bool m_usesSpriteSheet = true;
        int m_currentFrameIndex = 0;

    public:
        SpriteRenderer();
        ~SpriteRenderer() = default;
        
    private:
        void UpdateTransform();
        void SetFlipMode();
    
    public:

        // setter
        // Texture
        void SetTexture2D(Texture2D * texture2D);

        // transform
        void SetPosition(glm::vec2 position);
        void SetPosition(float x, float y);
        void SetScale(glm::vec2 scale);
        void SetScale(float x, float y);
        void SetRotation(float rotation);

        void SetUsesSpriteSheet(bool isSpriteSheet);

        void SetCurrentFrame(int currentFrame);
        void SetTextureScaleMode();

        // getter 
        glm::vec2 GetPosition() const;
        glm::vec2 GetScale() const;
        float GetRotation() const;
        glm::vec2 GetTextureSize() const;

        void FlipHorizontal(bool flip);
        void FlipVertical(bool flip);


        void Render(SDL_Renderer* renderer);

    };
}
