#pragma once

#include "ComponentSerializer.h"
#include "Scene.h"
#include "SceneManager.h"

#include <LibCore/Base.h>
#include <LibCore/RefPtr.h>
#include <LibCore/Result.h>

#include <LibAsset/Asset.h>
#include <LibAsset/AssetImporter.h>
#include <LibAsset/AssetMetadata.h>
#include <LibAsset/AssetTypes.h>

#include <LibCore/Unique.h>
#include <filesystem>
#include <span>

namespace Terran::World {

class SceneSerializer final : public Asset::AssetImporter {
public:
    explicit SceneSerializer(SceneManager& scene_system, std::span<Core::Unique<ComponentSerializer>> component_serializers)
        : m_scene_system(scene_system)
        , m_component_serializers(component_serializers)
    {
    }

    ~SceneSerializer() override = default;
    bool save(Asset::AssetMetadata const& assetMetadata, Core::RefPtr<Asset::Asset> const& asset) override;
    Asset::AssetLoadResult load(Asset::AssetMetadata const& assetMetadata) override;
    [[nodiscard]] bool can_handle(std::filesystem::path const& assetPath) override
    {
        return assetPath.extension() == ".terran";
    }
    [[nodiscard]] Asset::AssetTypeId asset_type() override
    {
        return Scene::static_type();
    }

private:
    void serialize_entity(YAML::Emitter& out, Entity entity);
    Entity deserialize_entity(YAML::Node const& entity_description, YAML::Node const& scene_description, Core::RefPtr<Scene> scene);
private:
    SceneManager& m_scene_system;
    std::span<Core::Unique<ComponentSerializer>> m_component_serializers;
};

}
