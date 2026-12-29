#include "Scene/SceneManager.h"

namespace Friday {
    std::string SceneManager::m_requestedScene;
    void SceneManager::LoadScene(const std::string &sceneName) {
        m_requestedScene = sceneName;
    }

    bool SceneManager::Init(SDL_Renderer *renderer) {
        if (!renderer) return false;
        m_renderer = renderer;
        return true;
    }

    void SceneManager::Start() {
        SwitchIfRequested();
    }

    void SceneManager::Update(const float &deltaTime) {
        if (m_current) m_current->Update(deltaTime);
        SwitchIfRequested();
    }

    void SceneManager::Render() {
        if (!m_current) return;

        auto& registry = m_current->m_registry;
        std::vector<entt::entity> order;

        for (auto id : registry.view<Transform, Texture>()) order.push_back(id);

        for (auto id : order) {
            const auto& transform = registry.get<Transform>(id);
            const auto& image = registry.get<Texture>(id);

            auto [entry, isNew] = m_textures.try_emplace(image.path, nullptr);
            if (isNew) {
                entry->second = IMG_LoadTexture(m_renderer, image.path.c_str());
                if (entry->second) SDL_SetTextureScaleMode(entry->second, SDL_SCALEMODE_NEAREST);
                else SDL_Log("Failed to load '%s': %s\n", image.path.c_str(), SDL_GetError());
            }
            SDL_Texture* texture = entry->second;
            if (!texture) continue;

            const SDL_FRect target {transform.position.x, transform.position.y, texture->w * transform.scale.x, texture->h * transform.scale.y};
            SDL_RenderTexture(m_renderer, texture, nullptr, &target);
        }
    }

    void SceneManager::AddScene(const std::string& sceneName, std::unique_ptr<Scene> scene) {
        if (!scene) return;
        m_scenes[sceneName] = std::move(scene);
        if (m_requestedScene.empty()) m_requestedScene = sceneName;
    }
    void SceneManager::SwitchIfRequested() {
        if (m_requestedScene.empty()) return;
        std::string sceneName = m_requestedScene;
        m_requestedScene.clear();
        auto found = m_scenes.find(sceneName);
        if (found == m_scenes.end()) {
            printf("No scene found named: %s\n", sceneName.c_str());
            return;
        }
        m_current = found->second.get();
        m_current->m_registry.clear();
        m_current->Start();
    }
}
