#pragma once
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <memory>
#include <unordered_map>
#include <string>

#include "Scene/Scene.h"

namespace Friday {
class Engine;
    class SceneManager {
    private:
        friend class Engine;
        SDL_Renderer* m_renderer = nullptr;

        std::unordered_map<std::string, std::unique_ptr<Scene>> m_scenes;
        std::unordered_map<std::string, SDL_Texture*> m_textures;
        Scene* m_current = nullptr;
        static std::string m_requestedScene;
        
    public:
        SceneManager() = default;
        ~SceneManager() = default;

        static void LoadScene(const std::string& sceneName);

    private:
        bool Init(SDL_Renderer *renderer);
        void Start();
        void Update(const float& deltaTime);
        void Render();

        void AddScene(const std::string& sceneName, std::unique_ptr<Scene> scene);
        
        void SwitchIfRequested();
        
        void Clear() { m_current = nullptr; m_scenes.clear(); }
        bool HasScenes() const { return !m_scenes.empty(); }
    };
}