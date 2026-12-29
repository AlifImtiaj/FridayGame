#pragma once
#include <string>

#include <SDL3/SDL.h>
#include <glm/vec2.hpp>
#include <memory>
#include <SDL3_mixer/SDL_mixer.h>

#include "Scene/Scene.h"
#include "Scene/SceneManager.h"

namespace Friday {

	class Engine {
	private:
		SDL_Window* m_window = nullptr;
		SDL_Renderer* m_renderer = nullptr;
		MIX_Mixer* m_mixer = nullptr;

		SDL_Event e;

		std::string m_windowTitle;

		glm::vec2 m_windowSize;
		glm::vec2 m_logicalSize;

		bool m_isGameRunning = false;
		bool m_isVsyncOn = false;

		float m_targetFPS = 60;
		float m_deltaTime = 0;

		SceneManager m_sceneManager;

	public:
		Engine(const std::string& title, int width, int height);
		void AddScene(const std::string& sceneName, std::unique_ptr<Scene> scene);
		~Engine();

	private:
		void Tick();
		void Start();
		void HandleInput();
		void Update();
		void Render();

	public:
		bool Init();
		void Run();
	};


}
