#pragma once
#include "Entity/Entity.h"
#include "Entity/Components.h"


namespace Friday {
class SceneManager;
class Scene {

    friend class SceneManager;

public:
    
    virtual void Start() = 0;
    virtual void Update(const float& deltaTime) = 0;
    virtual ~Scene() = default;
protected:
    Entity CreateEntity() {
        Entity entity(m_registry.create(), m_registry);
        entity.Add<Transform>();
        return entity;
    }
    entt::registry m_registry;
    
private:
    
};


}