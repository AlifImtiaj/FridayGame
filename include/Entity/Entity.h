#pragma once
#include <entt/entt.hpp>
#include "Entity/Entity.h"

namespace Friday {
    class Entity {
    public:
        Entity(entt::entity id, entt::registry& registry) : m_id(id) , m_registry(&registry) {}

        template <typename T>
        T& Get() { return m_registry->get<T>(m_id); }
        template <typename T>
        T& Add() { return m_registry->emplace<T>(m_id); }

    private:
        entt::entity m_id;
        entt::registry* m_registry;

    };


}