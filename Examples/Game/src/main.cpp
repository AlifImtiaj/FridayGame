#include "Core/Engine.h"
#include "Level1.h"

using Friday::Engine;

int main() {
	Engine e("Game", 1280, 720);
	e.AddScene("Level1", std::make_unique<Level1>());
	if (e.Init()) {
		e.Run();
	}

	return 0;
}