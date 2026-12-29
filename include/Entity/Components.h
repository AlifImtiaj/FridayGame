#pragma once
#include <string>
#include <glm/vec2.hpp>


namespace Friday {
    struct Transform {
        glm::vec2 position {0,0};
        glm::vec2 scale {1, 1};
        float rotation = 0;
    };

    struct Texture {
        std::string path;
        int layer = 0;
    };

}

