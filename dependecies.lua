VULKAN_SDK = os.getenv "VULKAN_SDK"

Dependencies = {
    spdlog = {
        include = "%{wks.location}/vendor/spdlog/include",
    },
    glm = {
        include = "%{wks.location}/vendor/glm",
    },
    yaml = {
        include = "%{wks.location}/vendor/yaml-cpp/include",
        link = "yaml-cpp",
    },
    glfw = {
        include = "%{wks.location}/vendor/glfw/include",
        link = "glfw",
    },
    entt = {
        include = "%{wks.location}/vendor/entt/include",
    },
    coral = {
        include = "%{wks.location}/vendor/Coral/Coral.Native/Include",
        external = "%{wks.location}/vendor/Coral/Coral.Managed/Coral.Managed.runtimeconfig.json",
    },
    script_core = {
        link = "%{wks.location}/Terran.Core/Build/%{cfg.buildcfg}/",
    },
    tracy = {
        include = "%{wks.location}/vendor/tracy/tracy/public",
        link = "tracy"
    }
}
IncludeDirectories = {}

IncludeDirectories["imgui"] = "%{wks.location}/TerranEngine/vendor/ImGui/"
IncludeDirectories["glad"] = "%{wks.location}/TerranEngine/vendor/GLAD/include/"
IncludeDirectories["stb"] = "%{wks.location}/TerranEngine/vendor/stb/"
IncludeDirectories["msdfgen"] = "%{wks.location}/TerranEngine/vendor/msdf-atlas-gen/msdfgen/"
IncludeDirectories["msdf_atlas_gen"] = "%{wks.location}/TerranEngine/vendor/msdf-atlas-gen/"
IncludeDirectories["box2d"] = "%{wks.location}/TerranEngine/vendor/Box2D/include/"
IncludeDirectories["optick"] = "%{wks.location}/TerranEngine/vendor/Optick/src/"
IncludeDirectories["yaml"] = "%{wks.location}/TerranEngine/vendor/yaml-cpp/include/"
IncludeDirectories["imguizmo"] = "%{wks.location}/TerranEditor/vendor/ImGuizmo/"
IncludeDirectories["shaderc"] = "%{VULKAN_SDK}/include/"
-- IncludeDirectories["shaderc"] = "%{wks.location}/TerranEngine/vendor/shaderc/include/"

ExternalLibraries = {}
ExternalLibraries["optick"] = "%{wks.location}/TerranEngine/vendor/Optick/bin/%{outputdir}/OptickCore.dll"
ExternalLibraries["shaderc"] = "%{wks.location}/TerranEngine/vendor/shaderc/lib/shaderc_shared.lib"
ExternalLibraries["shaderc_shared"] = "%{wks.location}/TerranEngine/vendor/shaderc/bin/shaderc_shared.dll"
ExternalLibraries["imm32"] = "Imm32.lib"
ExternalLibraries["rpcrt4"] = "Rpcrt4.lib"
