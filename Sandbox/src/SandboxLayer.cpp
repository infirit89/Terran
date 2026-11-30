#include "SandboxLayer.h"
#include "LibAsset/AssetMetadata.h"
#include "LibCore/Log.h"
#include "LibScene/Components.h"

#include <LibCore/Memory.h>
#include <LibCore/Base.h>
#include <LibCore/Delegate.h>
#include <LibCore/Event.h>
#include <LibCore/Layer.h>
#include <LibCore/UUID.h>

#include <LibMain/Application.h>
#include <LibScene/Scene.h>
#include <LibScene/SceneSerializer.h>
#include <LibScript/ScriptComponent.h>

#define GLM_ENABLE_EXPERIMENTAL
#include <LibWindow/Window.h>
#include <LibWindow/WindowEvent.h>
#include <LibWindow/WindowSystem.h>
#include <glm/gtx/projection.hpp>

#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/mat4x4.hpp>
#include <imgui.h>

#include <math.h>

using namespace Terran;
namespace TerranEngine {

static void TestFunc()
{
    for (size_t i = 0; i < 100; i++)
        TR_CLIENT_TRACE(i * (i + i));

    TR_CLIENT_ERROR("Error: something");

    TR_CLIENT_WARN("Some warning");
}

SandboxLayer::SandboxLayer(Terran::Core::EventDispatcher& event_dispatcher,
    Terran::Core::RawPtr<Terran::Window::WindowSystem> windowSystem,
    Terran::Core::RawPtr<Terran::World::SceneManager> scene_system,
    Terran::Core::RawPtr<Terran::Script::ScriptEngine> script_system)
    : Layer("Sandbox Layer", event_dispatcher)
    , m_windowSystem(windowSystem)
    , m_scene_system(scene_system)
    , m_script_system(script_system)
{
    Terran::Core::EventDispatcher dispatcher;
    Window::WindowData windowData {
        .Name = "Test Window",
        .Maximized = false,
    };

    Core::UUID windowId = m_windowSystem->create(windowData);
    auto const& window = m_windowSystem->window(windowId);

    event_dispatcher.handlers<Terran::Window::WindowCloseEvent>().connect<&SandboxLayer::on_window_close>(this);
}

Core::Result<void> SandboxLayer::on_attach()
{
    auto scene = m_scene_system->create_empty_scene();
    m_scene_system->set_current_scene(scene);
    auto entity = scene->create_entity("Test");
    entity.add_component<Terran::Script::ScriptComponent>()
        .ModuleName
        = "Terran.Test";
    auto scriptInstance = m_script_system->create_script_instance(entity);
    scene->start_runtime();
    return {};
}

Core::Result<void> SandboxLayer::on_dettach()
{
    return {};
}

void SandboxLayer::update(Terran::Core::Time& time)
{
    m_scene_system->current_scene()->update(time);
}

void SandboxLayer::imgui_render()
{
    TR_CLIENT_TRACE("Render imgui");
}

void SandboxLayer::on_window_close(Terran::Window::WindowCloseEvent& event)
{
    Terran::Main::Application::get()->close();
}

}
