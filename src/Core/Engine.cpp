#include "Core/Engine.h"
#include "Core/Input.h"


Friday::Engine::Engine(const std::string& title, int width, int height)
    : m_windowTitle(title),
    m_windowSize(width, height)
{
    m_logicalSize = m_windowSize;
}

void Friday::Engine::AddScene(const std::string& sceneName, std::unique_ptr<Scene> scene) {
    m_sceneManager.AddScene(sceneName, std::move(scene));
}

Friday::Engine::~Engine() {
    m_sceneManager.Clear();
    if (m_renderer)
        SDL_DestroyRenderer(m_renderer);

    if (m_window)
        SDL_DestroyWindow(m_window);

    if (m_mixer)
        MIX_DestroyMixer(m_mixer);

    MIX_Quit();
    SDL_Quit();
}

bool Friday::Engine::Init() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        SDL_Log("Initialization failed. Error: %s\n", SDL_GetError());
        return false;
    }
    if (!MIX_Init()) {
        SDL_Log("Initialization failed. Error: %s\n", SDL_GetError());
        return false;
    }
    m_window = SDL_CreateWindow(
        m_windowTitle.c_str(),
        static_cast<int>(m_windowSize.x),
        static_cast<int>(m_windowSize.y),
        SDL_WINDOW_RESIZABLE
    );

    if (!m_window) {
        SDL_Log("Window creation failed. Error: %s", SDL_GetError());
        return false;
    }

    m_renderer = SDL_CreateRenderer(m_window, nullptr);

    if (!m_renderer) {
        SDL_Log("Renderer creation failed. Error: %s", SDL_GetError());
        return false;
    }

    SDL_SetRenderLogicalPresentation(m_renderer, m_logicalSize.x, m_logicalSize.y, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    m_mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (!m_mixer) {
        SDL_Log("Mixer Initialization failed. Error: %s\n", SDL_GetError());
        return false;
    }

    m_isGameRunning = true;
    return true;
}

void Friday::Engine::Run() {

    if (!m_sceneManager.HasScenes()) {
        SDL_Log("No scene added. Call AddScene() before Run().");

        SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_ERROR,
        "Friday Engine Error",        // title of the box
        "No scene added. Call AddScene() before Run().",              // text inside the box
        m_window                      // parent window, nullptr is also OK
        );

        return;
    }

    Start();
    using clock = std::chrono::steady_clock;

    auto previousStart = clock::now();
    auto nextFrame = previousStart;
    // float m_fps = 0.0f;
    // float m_fpsElapsed = 0.0f;
    // int m_fpsFrames = 0;

    while (m_isGameRunning) {
        const auto frameStart = clock::now();
        // float rawDeltaTime = std::chrono::duration<float>(frameStart - previousStart).count();

        m_deltaTime = std::min(
            std::chrono::duration<float>(frameStart - previousStart).count(),
            0.1f);
        previousStart = frameStart;
        // ++m_fpsFrames;
        // m_fpsElapsed += rawDeltaTime;

        // if (m_fpsElapsed >= 1.0f) {
        //     m_fps = m_fpsFrames / m_fpsElapsed;

        //     m_fpsFrames = 0;
        //     m_fpsElapsed = 0.0f;
        // }

        Tick();

        if (m_isVsyncOn)
            continue;

        if (m_targetFPS > 0) {
            nextFrame += std::chrono::duration_cast<clock::duration>(
                std::chrono::duration<double>(1.0 / m_targetFPS)
            );

            const auto now = clock::now();
            if (nextFrame > now) {
                SDL_DelayPrecise(static_cast<Uint64>(
                    std::chrono::duration_cast<std::chrono::nanoseconds>(
                        nextFrame - now).count()));
            }
            else {
                nextFrame = now; 
            }
        }
        else {
            nextFrame = clock::now(); // this is for uncapped fps
        }
    }
}

void Friday::Engine::Tick() {
    HandleInput();
    Update();
    Render();
}

void Friday::Engine::HandleInput() {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                m_isGameRunning = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED: {
                m_windowSize.x = event.window.data1;
                m_windowSize.y = event.window.data2;
                break;
            }
            case SDL_EVENT_KEY_DOWN:
                if (event.key.repeat) break;
                switch (event.key.scancode) {
                    case SDL_SCANCODE_0:
                        m_isVsyncOn = !m_isVsyncOn;
                        SDL_SetRenderVSync(m_renderer, m_isVsyncOn);
                        break;
                    default:
                        break;
                }
                break;
            default:
                break;
        }
    }
}

void Friday::Engine::Start() {

    Input::Init();

    m_sceneManager.Init(m_renderer);
    m_sceneManager.Start();
}

void Friday::Engine::Update() {
    Input::Update();
    m_sceneManager.Update(m_deltaTime);
}

void Friday::Engine::Render() {
    SDL_SetRenderDrawColor(m_renderer, 0,0,0, 255);
    SDL_RenderClear(m_renderer);

    m_sceneManager.Render();

    SDL_RenderPresent(m_renderer);
}
