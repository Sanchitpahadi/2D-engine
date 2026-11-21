#include "Engine.h"
#include "AssetManager.h"
#include "SceneSerializer.h"
#include "GameState.h"
#include "EntityFactory.h"
#include <iostream>


Engine::Engine(int w, int h, const char* ti)
    : width(w), height(h), title(ti),
      window(new Window(w, h, ti))
{}

Engine::~Engine()
{
    delete window;
}

void Engine::initEverything(Scene& scene)
{
    std::cout << "1. Renderer init\n";
    render.Init();

    std::cout << "2. Editor init\n";
    edit.init(window->GetNativeWindow());

    edit.GetGameState().scene = &scene;
    edit.state(scene);

    std::cout << "3. Camera setup\n";
    camera.Position = glm::vec3(0.0f, 2.0f, 5.0f);
    camera.SetProjection(60.0f, (float)width / height, 0.1f, 1000.0f);
    glViewport(0, 0, width, height);

    std::cout << "4. Mesh and shader\n";
    cubeMesh.Initc(cubeVertices, cubeIndices);
    shader.Init("Resources/shader.vs", "Resources/shader.fs");

    lshader.Init("Resources/light.vs", "Resources/light.fs");

    material.shader = &shader;

    DefaultManager::Init(&cubeMesh, nullptr, &material);
    

    std::cout << "5. Render system\n";
    renderSystem.Init();

    std::cout << "6. Asset panel\n";
    assetPanel.Init("Resources", &shader);

    std::cout << "7. Resources\n";
    resources.Init();

    std::cout << "Initialization complete\n";
}

void Engine::ProcessRequests(GameState& gs)
{
    if (!gs.scene) return;
    for (auto& req : gs.createRequests)
    {
        Entity e = EntityFactory::Create(gs.scene, req);
        gs.selectedObjectID = (int)e;
    }
    gs.createRequests.clear();
}

// GAME STATE LOGIC
void Engine::ApplyGameStateLogic()
{
    auto& gs = edit.GetGameState();

    if (gs.isPlaying) {
        if (!gs.isPaused) {
            // Simulation tick happens in loop() via physics.Update
        } else {
            // Paused — nothing runs
        }
    } else {
        gs.isPaused = false;
    }
}

void Engine::loop(Scene& scene)
{
    size_t knownEntityCount = scene.entities.size();
    Entity selectedEntity   = (Entity)-1;
    bool   wasMousePressed  = false;

    while (!window->ShouldClose())
    {
        // Clear 
        render.SetClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        render.Clear();

        float deltaTime = t.Delta();
        totalTime += deltaTime;

        //  Camera 
        camera.ProcessKeyboard(window->GetNativeWindow(), deltaTime);
        
        // Creating Entity
        ProcessRequests(edit.GetGameState());       
        
        //  Physics only while playing and not paused
        if (edit.IsPlaying() && !edit.IsPaused())
        {
            physicsSystem.Update(scene, deltaTime);
            orbitSystem.Update(scene, totalTime);
        }        

        //  Mouse picking (one-shot per click)
        bool mouseDown = glfwGetMouseButton(window->GetNativeWindow(),GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        if (mouseDown && !wasMousePressed) {
            if (!ImGui::GetIO().WantCaptureMouse) {
                double mx, my;
                glfwGetCursorPos(window->GetNativeWindow(), &mx, &my);
                Ray ray = ScreenToRay(mx, my, width, height,camera.GetViewMatrix(),camera.GetProjection());
                selectedEntity = PickEntity(ray, scene);
            }
        }
        wasMousePressed = mouseDown;

        if (selectedEntity != (Entity)-1)
        {
            edit.SetSelectedEntity(selectedEntity);
        }
 

        renderSystem.Update(scene,render,camera,light,selectedEntity);
        //Input system takes input only closing with esc but latter will devlop
        iS.Update(window->GetNativeWindow(), deltaTime);
        // UI Interface and that controls User
        edit.newFrame();
        edit.basic();
        assetPanel.Render(scene, selectedEntity);
        edit.rendering();

        // Game state side-effects 
        ApplyGameStateLogic();

        window->SwapBuffers(); 
        window->PollEvents();
    }
}