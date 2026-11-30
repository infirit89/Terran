project "Sandbox"
pic "On"
kind "ConsoleApp"
language "C++"
cppdialect "C++20"
staticruntime "Off"

targetdir("%{prj.location}/bin/" .. outputdir)
objdir("%{prj.location}/bin-int/" .. outputdir)

debuggertype "NativeWithManagedCore"

files {
    "src/**.h",
    "src/**.cpp",
}

externalincludedirs {
    "%{wks.location}/Libraries",
    "%{Dependencies.spdlog.include}",
    "%{IncludeDirectories.imgui}",
    "%{Dependencies.glm.include}",
    "%{IncludeDirectories.imguizmo}",
    "%{Dependencies.entt.include}",
    "%{IncludeDirectories.optick}",
    "%{Dependencies.yaml.include}",
    "%{Dependencies.coral.include}",
    "%{Dependencies.tracy.include}",
    "%{wks.location}/TerranEditor/vendor/FontAwesome",
}

links {
    "LibMain",
    "LibWindow",
    "LibScene",
    "LibAsset",
    "LibScript",
    "LibCore",
}

defines {
    "_CRT_SECURE_NO_WARNINGS",
    "TR_SANDBOX",
    "TR_PROFILE_TRACY",
}

CopyCommands = {}
CopyCommands["optick"] = "{COPY} %{ExternalLibraries.optick} %{prj.location}/bin/%{outputdir}"
CopyCommands["shaderc"] = "{COPY} %{ExternalLibraries.shaderc_shared} %{prj.location}/bin/%{outputdir}"
CopyCommands["coral"] =
    "{COPYFILE} %[%{Dependencies.coral.external}] %[%{prj.location}/Resources/Scripts/%{cfg.buildcfg}/]"
CopyCommands["script_core"] =
    "{COPYDIR} %[%{Dependencies.script_core.link}] %[%{prj.location}/Resources/Scripts/%{cfg.buildcfg}]"

filter "system:windows"
architecture "x86_64"
systemversion "latest"

postbuildcommands {
    -- todo: copy the pdb
    "%{CopyCommands.optick}",
    "%{CopyCommands.shaderc}",
    "%{CopyCommands.coral}",
    "{MKDIR} %{prj.location}/Resources/Scripts",
    "%{CopyCommands.script_core}",
}

filter "system:macosx"
architecture "ARM64"

libdirs {
    "/usr/local/lib",
    -- "%{VULKAN_SDK}/lib",
    -- "%{wks.location}/TerranEngine/vendor/shaderc/lib"
}

links {
    "CoreFoundation.framework", -- no path needed for system frameworks
    "OpenGL.framework",
    "Cocoa.framework",
    "IOKit.framework",
    "QuartzCore.framework",
    "GLFW",
    -- "ImGui",
    -- "GLAD",
    -- "msdf-atlas-gen",
    -- "Box2D",
    "yaml-cpp",
    "Coral.Native",
    -- "msdfgen",
    -- "freetype",
    -- "shaderc_shared",
}

postbuildcommands {
    -- todo: copy the pdb
    "{MKDIR} %[%{prj.location}/Resources/Scripts/%{cfg.buildcfg}]",
    "%{CopyCommands.script_core}",
    "%{CopyCommands.coral}",
}

filter "system:linux"
architecture "x86_64"
systemversion "latest"

links {
    "uuid",
    "GLFW",
    -- "ImGui",
    -- "GLAD",
    -- "msdf-atlas-gen",
    -- "Box2D",
    "yaml-cpp",
    "Coral.Native",
    "Tracy",
    -- "msdfgen",
    -- "freetype",
}

postbuildcommands {
    -- todo: copy the pdb
    "{MKDIR} %{prj.location}/Resources/Scripts",
    "%{CopyCommands.script_core}",
    "%{CopyCommands.coral}",
}

filter "configurations:Debug"
defines "TR_DEBUG"
runtime "Debug"
symbols "on"

filter "configurations:Release"
defines "TR_RELEASE"
runtime "Release"
optimize "on"
