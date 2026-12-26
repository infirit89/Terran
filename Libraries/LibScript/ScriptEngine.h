#pragma once

#include "ManagedTypesCache.h"
#include "ScriptInstance.h"

#include <Coral/Assembly.hpp>
#include <Coral/FieldInfo.hpp>
#include <Coral/Type.hpp>
#include <LibCore/Assert.h>
#include <LibCore/Base.h>
#include <LibCore/Event.h>
#include <LibCore/Layer.h>
#include <LibCore/Result.h>
#include <LibCore/UUID.h>

#include <LibScene/SceneManager.h>
#include <LibScene/SceneEvent.h>

#include <LibCore/Unique.h>
#include <LibScene/Entity.h>
#include <LibScene/Scene.h>

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <queue>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>

#include <Coral/GC.hpp>
#include <Coral/HostInstance.hpp>
#include <Coral/TypeCache.hpp>

namespace Terran::Script {

#define TR_CORE_ASSEMBLY_INDEX 0
#define TR_APP_ASSEMBLY_INDEX 1
#define TR_ASSEMBLIES ((TR_APP_ASSEMBLY_INDEX) + 1)

struct ScriptEngineOptions final {
    std::filesystem::path script_directory;

    enum class BuildConfiguration : uint8_t {
        Debug,
        Release,
    };

    BuildConfiguration build_configuration;
    std::span<std::string_view> assemblies;
};

class ScriptEngine final : public Core::Layer {
public:
    using script_instance_container_type = std::unordered_map<Core::UUID, std::unordered_map<Core::UUID, Core::Shared<ScriptInstance>>>;
    using ScriptTypeFilterFn = std::function<bool()>;
    using internal_call_registration_fn = std::function<void(Coral::ManagedAssembly&)>;

    ScriptEngine(Core::EventDispatcher& event_dispatcher,
                 Core::RawPtr<World::SceneManager> scene_manager,
                 ScriptEngineOptions const& options);
    virtual ~ScriptEngine() override;

    virtual Core::Result<void> on_attach() override;

    void ReloadAppAssembly();

    Core::Shared<ScriptInstance> script_instance(World::Entity);

    Core::Shared<ScriptInstance> script_instance(Core::UUID const& scene_id, Core::UUID const& entity_id);
    Core::Shared<ScriptInstance> create_script_instance(World::Entity entity);
    void destroy_script_instance(World::Entity entity);

    bool is_type_scriptable(Coral::Type& type);

    template<typename TComponent>
    void register_component_binding(size_t assembly_index, std::string_view component_type_name)
    {
        Coral::ManagedAssembly& assembly = m_assemblies.at(assembly_index);
        Coral::Type component_type = assembly.GetType(component_type_name);
        TR_ASSERT(component_type, "Invalid component type: {} inside assembly: {}", component_type_name, assembly.GetName());

        m_has_component_type_delegate_map.emplace(
            component_type.GetTypeId(),
            [](World::Entity entity) {
                return entity.has_component<TComponent>();
            });

        m_add_component_type_delegate_map.emplace(
            component_type.GetTypeId(),
            [](World::Entity entity) {
                entity.add_component<TComponent>();
            });

        m_remove_component_type_delegate_map.emplace(
            component_type.GetTypeId(),
            [](World::Entity entity) {
                entity.remove_component<TComponent>();
            });
    }

    void register_internal_call(internal_call_registration_fn const& registration_fn) {
        m_internal_call_registration_queue.push(registration_fn);
    }

    void const* create_entity_type_instance(Core::UUID const& id);

    int32_t entity_id_field_handle() const
    {
        return m_entity_id_field_handle;
    }

    static void const* create_component_instance(int32_t componentTypeId, Core::UUID const& entityId);

    bool load_app_assembly(std::filesystem::path const& assembly_path);

    [[nodiscard]] constexpr ManagedTypesCache const& managed_types_cache() const
    {
        return m_managed_types_cache;
    }

private:
    void on_runime_start(World::SceneStartSimulationEvent&);
    void on_runtime_update(World::SceneUpdateEvent&);

    void create_assembly_load_context();
    bool load_core_assembly();
    bool intialize_type_map();
    void dispatch_log(std::string_view message, spdlog::level::level_enum logLevel);
    void on_exception(std::string_view message);
    ScriptFieldType convert_coral_type_to_field_type(Coral::Type const&);
    bool is_field_accessible(Coral::FieldInfo&);

    void bind_internal_calls(Coral::ManagedAssembly&);

private:
    using has_component_delegate = std::function<bool(World::Entity)>;
    using add_component_delegate = std::function<void(World::Entity)>;
    using remove_component_delegate = std::function<void(World::Entity)>;

    Core::RawPtr<World::SceneManager> m_scene_manager;
    Coral::HostInstance m_host_instance;
    Coral::AssemblyLoadContext m_load_context;
    std::array<Coral::ManagedAssembly, TR_ASSEMBLIES> m_assemblies;

    std::filesystem::path m_coral_directory;
    int32_t m_entity_id_field_handle = 0;

    script_instance_container_type script_instance_map;
    std::filesystem::path m_core_assembly_path;
    std::unordered_map<Coral::TypeId, ScriptFieldType> m_field_type_map;
    std::unordered_map<std::string, Coral::Type> m_type_map;

    ManagedTypesCache m_managed_types_cache;

    std::unordered_map<int32_t, has_component_delegate> m_has_component_type_delegate_map;
    std::unordered_map<int32_t, add_component_delegate> m_add_component_type_delegate_map;
    std::unordered_map<int32_t, remove_component_delegate> m_remove_component_type_delegate_map;

    std::queue<internal_call_registration_fn> m_internal_call_registration_queue;

    friend class ScriptBindings;
    friend class LogBinding;
    friend class EntityBinding;
};

}
