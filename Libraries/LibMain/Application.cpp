/**
 * @file Application.cpp
 * @brief Implementation of the core Application class
 */

#include "Application.h"
#include "LibCore/Assert.h"
#include "LibCore/Time.h"
#include <LibCore/Profiler.h>
#include <LibCore/Result.h>

namespace Terran {
namespace Main {

Application* Application::m_Instance = nullptr;

Application::Application() noexcept
    : m_LayerStack(&m_event_dispatcher)
{
    TR_ASSERT(!m_Instance, "There is already another instance of the application");
    m_Instance = this;
}

Application::~Application()
{
    m_LayerStack.clear();
}

void Application::close()
{
    m_Running = false;
}

Terran::Core::Result<void> Application::run()
{
    TR_ASSERT(!m_Instance->m_Running, "The application is already running");

    for (auto const& hook : m_startupHooks) {
        auto result = hook();
        if (!result.is_ok())
            return result;
    }
    m_Running = true;
    float lastFrameTime = 0.0f;

    while (m_Running) {
        TR_PROFILE_SCOPE("MainUpdateLoop");
        // TODO: Re-enable profiling when system is stabilized
        // TR_PROFILE_FRAME("MainThread");

        // TODO: Implement proper frame timing
        // NOTE: Consider changing frametime to be a double for better precision
        // float frameTime = glfwGetTime();
        // Terran::Core::Time time(frameTime - lastFrameTime);
        // lastFrameTime = frameTime;

        Terran::Core::Time time(0.0f);

        {
            // TODO: Re-enable profiling scope
            // TR_PROFILE_SCOPE("Layer::OnUpdate");
            for (auto& layer : m_LayerStack)
                layer->update(time);
        }

        // TODO: Re-enable ImGui rendering when ImGui layer is restored
        // m_ImGuiLayer->BeginFrame();
        // {
        //     TR_PROFILE_SCOPE("Layer::ImGuiRender");
        //     for (Terran::Core::Layer* layer : m_Stack.GetLayers())
        //         layer->ImGuiRender();
        // }
        // m_ImGuiLayer->EndFrame();

        for (auto& layer : m_LayerStack) {
            layer->post_update();
        }

        TR_PROFILE_MARK_FRAME();
    }

    for (auto const& hook : m_shutdownHooks) {
        auto result = hook();
        if (!result.is_ok())
            return result;
    }

    return { };
}

// void Application::DispatchEvent(Terran::Core::Event& event)
// {
//     Terran::Core::EventDispatcher dispatcher(event);
//
//     // NOTE: should also pause the engine while it's unfocused
//     dispatcher.Dispatch<WindowCloseEvent>(TR_EVENT_BIND_FN(Application::OnWindowClose));
//     dispatcher.Dispatch<WindowResizeEvent>(TR_EVENT_BIND_FN(Application::OnWindowResize));
//
//     for (Terran::Core::Layer* layer : m_Stack.GetLayers()) {
//         if (event.IsHandled)
//             break;
//
//         layer->OnEvent(event);
//     }
// }

}

}
