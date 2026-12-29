#include "Level1.h"

void Level1::Start() {
    auto player = CreateEntity();
    player.Get<Friday::Transform>().position = {10,10};
    player.Get<Friday::Transform>().scale = {0.5f,0.5f};
    player.Add<Friday::Texture>().path = "resource/geometry_dash.png";
}

void Level1::Update(const float& deltaTime) {
}
