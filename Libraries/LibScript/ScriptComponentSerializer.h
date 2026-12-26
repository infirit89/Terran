#pragma once

#include "ScriptComponent.h"
#include "ScriptEngine.h"
#include "ScriptInstance.h"

#include <LibCore/Base.h>
#include <LibCore/Log.h>
#include <LibCore/SerializerExtensions.h>
#include <LibScene/ComponentSerializer.h>
#include <LibScene/Entity.h>

#include <LibScript/ScriptFieldType.h>
#include <LibScript/ScriptTypes.h>
#include <yaml-cpp/emitter.h>
#include <yaml-cpp/emittermanip.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <tuple>

namespace Terran::Script {

#define WRITE_SCRIPT_FIELD(FieldType, Type)                                                         \
    case ScriptFieldType::FieldType:                                                                \
        out << YAML::Key << field.Name << YAML::Value << instance->field_value<Type>(field_handle); \
        break

#define WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(FieldType, Type)         \
    case ScriptFieldType::FieldType: {                            \
        Type value = instance->array_field_value<Type>(array, i); \
        out << value;                                             \
    } break

#define READ_SCRIPT_FIELD(FieldType, Type)              \
    case ScriptFieldType::FieldType: {                  \
        Type value = field_description.as<Type>();      \
        instance->set_field_value(field_handle, value); \
    } break

#define READ_SCRIPT_FIELD_ARRAY_ELEMENT(FieldType, Type)  \
    case ScriptFieldType::FieldType: {                    \
        Type value = field_description[i].as<Type>();     \
        instance->set_array_field_value(array, value, i); \
    } break
class ScriptComponentSerialzier final : public World::ComponentSerializer {
public:
    ScriptComponentSerialzier(Core::RawPtr<ScriptEngine> script_engine)
        : m_script_engine(script_engine)
    {
    }

    virtual void serialize(YAML::Emitter& out, World::Entity entity) override
    {
        if (!entity.has_component<ScriptComponent>()) {
            return;
        }

        ScriptComponent& script_component = entity.get_component<ScriptComponent>();

        auto script_instance = m_script_engine->script_instance(entity);

        out << YAML::Key << TR_STRINGIFY(ScriptComponent);
        out << YAML::BeginMap;
        out << YAML::Key << "ModuleName" << script_component.ModuleName;

        out << YAML::Key << "Fields" << YAML::Value << YAML::BeginSeq;
        for (auto& field_handle : script_component.FieldHandles) {
            ScriptField const& field = script_instance->field(field_handle);

            if (field.IsArray) {
                serialize_array_field(out, field, field_handle, script_instance);
                continue;
            }

            serialize_non_array_field(out, field, field_handle, script_instance);
        }
        out << YAML::EndSeq;
        out << YAML::EndMap;
    }

    virtual void deserialize(YAML::Node const& entity_description, World::Entity entity, YAML::Node const& scene_description, Core::RefPtr<World::Scene> scene) override
    {
        auto script_component_description = entity_description["ScriptComponent"];
        if (!script_component_description) {
            return;
        }

        auto& script_component = entity.add_component<ScriptComponent>();
        script_component.ModuleName = script_component_description["ModuleName"].as<std::string>();

        Core::Shared<ScriptInstance> script_instance = m_script_engine->create_script_instance(entity);
        auto script_fields_description = script_component_description["Fields"];

        for (auto const& field_handle : script_component.FieldHandles) {
            ScriptField script_field = script_instance->field(field_handle);
            YAML::Node script_field_description;
            bool valid = false;

            for (auto field : script_fields_description) {
                if (field[script_field.Name]) {
                    script_field_description = field[script_field.Name];
                    valid = true;
                    break;
                }
            }

            if (!valid)
                continue;

            if (script_field.IsArray) {
                deserialize_array_field(script_field_description, script_field, field_handle, script_instance);
            }

            deserialize_non_array_field(script_field_description, script_field, field_handle, script_instance);
        }
    }

private:
    static void serialize_non_array_field(
        YAML::Emitter& out,
        ScriptField const& field,
        int32_t field_handle,
        Core::Shared<ScriptInstance> const& instance)
    {
        switch (field.Type) {
            WRITE_SCRIPT_FIELD(Int8, std::int8_t);
            WRITE_SCRIPT_FIELD(UInt8, std::uint8_t);
            WRITE_SCRIPT_FIELD(Int16, std::int16_t);
            WRITE_SCRIPT_FIELD(UInt16, std::uint16_t);
            WRITE_SCRIPT_FIELD(Int32, std::int32_t);
            WRITE_SCRIPT_FIELD(UInt32, std::uint32_t);
            WRITE_SCRIPT_FIELD(Int64, std::int64_t);
            WRITE_SCRIPT_FIELD(UInt64, std::uint64_t);
            WRITE_SCRIPT_FIELD(Float, float);
            WRITE_SCRIPT_FIELD(Double, double);
            WRITE_SCRIPT_FIELD(Bool, bool);
            WRITE_SCRIPT_FIELD(Char, char);
            WRITE_SCRIPT_FIELD(String, std::string);
            WRITE_SCRIPT_FIELD(Vector2, glm::vec2);
            WRITE_SCRIPT_FIELD(Vector3, glm::vec3);
            WRITE_SCRIPT_FIELD(Color, glm::vec4);
            WRITE_SCRIPT_FIELD(Entity, Core::UUID);
        default:
            break;
        }
    }

    static void serialize_array_field(
        YAML::Emitter& out,
        ScriptField const& field,
        int32_t field_handle,
        Core::Shared<ScriptInstance> const& instance)
    {
        ScriptArray array = instance->script_array(field_handle);
        if (array.Rank > 1)
            return;

        out << YAML::BeginMap;
        out << YAML::Key << field.Name << YAML::Value << YAML::Flow;
        out << YAML::BeginSeq;

        int32_t length = instance->array_field_length(array, 0);
        for (int32_t i = 0; i < length; i++) {
            switch (field.Type) {
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Bool, bool);
                // NOTE: maybe wchar_t?
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Char, char);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Int8, int8_t);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Int16, int16_t);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Int32, int32_t);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Int64, int64_t);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(UInt8, std::byte);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(UInt16, uint16_t);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(UInt32, uint32_t);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(UInt64, uint64_t);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Float, float);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Double, double);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(String, std::string);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Vector2, glm::vec2);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Vector3, glm::vec3);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Color, glm::vec4);
                WRITE_SCRIPT_FIELD_ARRAY_ELEMENT(Entity, Core::UUID);
            default:
                break;
            }
        }
        out << YAML::EndSeq;
        out << YAML::EndMap;
    }

    static void deserialize_non_array_field(
        YAML::Node const& field_description,
        ScriptField const& field,
        int32_t field_handle,
        Core::Shared<ScriptInstance> const& instance)
    {
        switch (field.Type) {
            READ_SCRIPT_FIELD(Bool, bool);
            READ_SCRIPT_FIELD(Char, char);
            READ_SCRIPT_FIELD(Int64, int64_t);
            READ_SCRIPT_FIELD(Int32, int32_t);
            READ_SCRIPT_FIELD(Int16, int16_t);
            READ_SCRIPT_FIELD(Int8, int8_t);
            READ_SCRIPT_FIELD(UInt64, uint64_t);
            READ_SCRIPT_FIELD(UInt32, uint32_t);
            READ_SCRIPT_FIELD(UInt16, uint16_t);
            READ_SCRIPT_FIELD(UInt8, uint8_t);
            READ_SCRIPT_FIELD(Float, float);
            READ_SCRIPT_FIELD(Double, double);
            READ_SCRIPT_FIELD(String, std::string);
            READ_SCRIPT_FIELD(Vector2, glm::vec2);
            READ_SCRIPT_FIELD(Vector3, glm::vec3);
            READ_SCRIPT_FIELD(Color, glm::vec4);
            READ_SCRIPT_FIELD(Entity, Core::UUID);
        default:
            break;
        }
    }

    static void deserialize_array_field(
        YAML::Node const& field_description,
        ScriptField const& field,
        int32_t field_handle,
        Core::Shared<ScriptInstance> const& instance)
    {
        ScriptArray array = instance->script_array(field_handle);
        if (array.Rank > 1)
            return;

        // TODO: n dimensional arrays someday in the future?
        int32_t length = instance->array_field_length(array);
        for (int32_t i = 0; i < length && i < field_description.size(); i++) {
            switch (field.Type) {
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Bool, bool);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Char, char);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Int64, int64_t);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Int32, int32_t);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Int16, int16_t);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Int8, int8_t);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(UInt64, uint64_t);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(UInt32, uint32_t);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(UInt16, uint16_t);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(UInt8, uint8_t);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Float, float);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Double, double);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(String, std::string);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Vector2, glm::vec2);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Vector3, glm::vec3);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Color, glm::vec4);
                READ_SCRIPT_FIELD_ARRAY_ELEMENT(Entity, Core::UUID);
            default:
                break;
            }
        }
    }

private:
    Core::RawPtr<ScriptEngine> m_script_engine;
};

}
