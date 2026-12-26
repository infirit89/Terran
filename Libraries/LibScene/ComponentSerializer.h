#pragma once

#include "Entity.h"
#include "Scene.h"

#include <LibCore/RefPtr.h>

#include <yaml-cpp/emitter.h>
#include <yaml-cpp/node/node.h>

namespace Terran::World {
class ComponentSerializer {
public: 
    virtual void serialize(YAML::Emitter& out, Entity entity) = 0;
    virtual void deserialize(YAML::Node const& entity_description, Entity entity, YAML::Node const& scene_description, Core::RefPtr<Scene> scene) = 0;
};
}
