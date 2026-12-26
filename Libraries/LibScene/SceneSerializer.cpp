#include "SceneSerializer.h"
#include "Components.h"
#include "Entity.h"
#include "SceneManager.h"
#include "SceneSerializerError.h"
#include "SceneTypes.h"

#include <LibCore/Base.h>
#include <LibCore/Log.h>
#include <LibCore/RefPtr.h>
#include <LibCore/Result.h>
#include <LibCore/SerializerExtensions.h>
#include <LibCore/UUID.h>
#include <LibCore/Assert.h>

#include <LibAsset/Asset.h>
#include <LibAsset/AssetImporter.h>

#include <yaml-cpp/anchor.h>
#include <yaml-cpp/emitter.h>
#include <yaml-cpp/emittermanip.h>
#include <yaml-cpp/node/detail/iterator_fwd.h>
#include <yaml-cpp/null.h>
#include <yaml-cpp/yaml.h>

#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>

#include <fstream>

using namespace Terran::Core;
namespace Terran::World {

static char const* const SerializerVersion = "tr-0.1";

void SceneSerializer::serialize_entity(YAML::Emitter& out, Entity entity)
{
    if (!entity.has_component<TagComponent>()) {
        TR_WARN(SCENE_SYSTEM, "Can't serialize an entity that doesn't have a tag component. Skipping entity.");
    }

    out << YAML::BeginMap;
    out << YAML::Key << "Entity" << YAML::Value << entity.id();
    auto const& tag_component = entity.get_component<TagComponent>();
    out << YAML::Key << "TagComponent";
    out << YAML::BeginMap;
    out << YAML::Key << "Tag" << YAML::Value << tag_component.Name;
    out << YAML::EndMap;

    if (entity.has_component<TransformComponent>()) {
        auto const& transform_component = entity.transform();
        out << YAML::Key << "TransformComponent";
        out << YAML::BeginMap;
        out << YAML::Key << "Position" << YAML::Value << transform_component.Position;
        out << YAML::Key << "Scale" << YAML::Value << transform_component.Scale;
        out << YAML::Key << "Rotation" << YAML::Value << transform_component.Rotation;
        out << YAML::EndMap;
    }

    if (entity.has_component<RelationshipComponent>()) {
        auto const& relationship_component = entity.get_component<RelationshipComponent>();

        out << YAML::Key << "RelationshipComponent";
        out << YAML::BeginMap;

        out << YAML::Key << "Children" << YAML::Value << YAML::BeginSeq;
        for (auto const& child : relationship_component.Children)
            out << child;
        out << YAML::EndSeq;

        out << YAML::Key << "Parent";
        if (relationship_component.Parent)
            out << YAML::Value << relationship_component.Parent;
        else
            out << YAML::Null;

        out << YAML::EndMap;
    }

    for (auto const& component_serializer : m_component_serializers) {
        component_serializer->serialize(out, entity);
    }

    out << YAML::EndMap;
}

bool SceneSerializer::save(Asset::AssetMetadata const& assetMetadata, Core::RefPtr<Asset::Asset> const& asset)
{
    Core::RefPtr<Scene> scene = Core::dynamic_pointer_cast<Scene>(asset);
    if (!scene)
        return false;

    YAML::Emitter out;

    out << YAML::BeginMap;

    out << YAML::Key << "SerializerVersion" << YAML::Value << SerializerVersion;
    out << YAML::Key << "Entities";
    out << YAML::BeginSeq;

    auto const tagComponentView = scene->entities_with<TagComponent>();
    for (auto e : tagComponentView) {
        Entity entity(e, scene.data());
        serialize_entity(out, entity);
    }

    out << YAML::EndSeq;
    out << YAML::EndMap;

    std::ofstream ofs(assetMetadata.Path);
    ofs << out.c_str();
    return true;
}

static YAML::const_iterator find_entity_node(YAML::Node const& scene, Terran::Core::UUID const& entityID)
{
    for (auto it = scene.begin(); it != scene.end(); ++it) {
        auto const& entity = *it;
        Terran::Core::UUID id = entity["Entity"].as<Terran::Core::UUID>();
        if (id == entityID)
            return it;
    }

    return scene.end();
}

Entity SceneSerializer::deserialize_entity(
    YAML::Node const& entity_description,
    YAML::Node const& scene_description,
    Core::RefPtr<Scene> scene)
{
    try {
        Core::UUID id = entity_description["Entity"].as<Core::UUID>();
        if (!id) {
            TR_ERROR(SCENE_SYSTEM, "Invalid id");
            TR_ASSERT(false, "Invalid id");
            return { };
        }

        if (Entity entity = scene->find_entity(id); entity)
            return entity;

        auto tag_component_node = entity_description["TagComponent"];
        if (!tag_component_node) {
            TR_ASSERT(false, "Invalid tag component");
            return { };
        }

        std::string name = tag_component_node["Tag"].as<std::string>();
        Entity entity = scene->create_entity(name, id);

        if (auto transform_component_node = entity_description["TransformComponent"]; transform_component_node) {
            auto& transform_component = entity.transform();
            transform_component.Position = transform_component_node["Position"].as<glm::vec3>(glm::vec3(0.0f, 0.0f, 0.0f));
            transform_component.Rotation = transform_component_node["Rotation"].as<glm::vec3>(glm::vec3(0.0f, 0.0f, 0.0f));
            transform_component.Scale = transform_component_node["Scale"].as<glm::vec3>(glm::vec3(1.0f, 1.0f, 1.0f));
        }

        if (auto relationship_component_node = entity_description["RelationshipComponent"]; relationship_component_node) {
            entity.add_component<RelationshipComponent>();
            for (auto child_id_node : relationship_component_node["Children"]) {
                Core::UUID deserialized_child_id = child_id_node.as<Core::UUID>();
                Entity child = scene->find_entity(deserialized_child_id);

                if (child) {
                    child.set_parent(entity);
                    continue;
                }

                YAML::const_iterator child_node = find_entity_node(scene_description, deserialized_child_id);
                if (child_node == scene_description.end()) {
                    TR_WARN(SCENE_SYSTEM, "Entity {} references child entity with Id: {} could not be found! Child is skipped!", id, deserialized_child_id);
                } else {
                    child = deserialize_entity(*child_node, scene_description, scene);
                }

                child.set_parent(entity);
            }
        }

        for (auto const& component_serializer : m_component_serializers) {
            component_serializer->deserialize(entity_description, entity, scene_description, scene);
        }

        return entity;
    } catch (YAML::InvalidNode const& ex) {
        TR_ERROR(TR_LOG_CORE, ex.what());
        return Entity();
    }
}

Asset::AssetLoadResult SceneSerializer::load(Asset::AssetMetadata const& assetMetadata)
{
    YAML::Node data;
    try {
        data = YAML::LoadFile(assetMetadata.Path);
    } catch (YAML::ParserException const& ex) {
        TR_ERROR(SCENE_SYSTEM, ex.what());
        return { Core::CreateShared<SceneSerializerError>(SceneSerializerError::Code::InvalidFormat, ex.what()) };
    } catch (YAML::BadFile const& ex) {
        TR_ERROR(SCENE_SYSTEM, ex.what());
        return { Core::CreateShared<SceneSerializerError>(SceneSerializerError::Code::NotFound, ex.what()) };
    }

    Core::RefPtr<Scene> scene = m_scene_system.create_empty_scene();
    auto scene_description = data["Entities"];

    if (!scene_description) {
        return scene;
    }

    for (auto entity_description : scene_description) {
        if (!deserialize_entity(entity_description, scene_description, scene))
            return { Core::CreateShared<SceneSerializerError>(SceneSerializerError::Code::InvalidFormat) };
    }
    return scene;
}

}
