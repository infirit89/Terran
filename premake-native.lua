require "vendor/premake-vscode"
--require "extensions/vscode"
require "dependecies"

workspace "Terran"

newoption {
    trigger = "performance-profiling",
    value = "on",
    description = "Whether performance profiling is turned on",
    allowed = {
        { "on" },
        { "off" },
    },
    default = "on",
}

--  NOTE: for now setting the startproj to be Sandbox only for the rework
startproject "Sandbox"

configurations {
    "Debug",
    "Release",
}

defines {
    "TRACY_ENABLE",
    "TRACY_ON_DEMAND",
    "TRACY_CALLSTACK=10",
}

multiprocessorcompile "On"

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"
ENABLE_PROFILING = _OPTIONS["performance-profiling"] == "on"

group "Dependencies"
include "vendor/glfw"
-- include "TerranEngine/vendor/ImGui"
-- include "TerranEngine/vendor/GLAD"
-- include "TerranEngine/vendor/msdf-atlas-gen"
-- include "TerranEngine/vendor/msdf-atlas-gen/msdfgen"
-- include "TerranEngine/vendor/msdf-atlas-gen/msdfgen/freetype"
-- include "TerranEngine/vendor/Box2D"
-- include "TerranEngine/vendor/Optick" Think about replacing with Tracy
include "vendor/yaml-cpp"
include "vendor/tracy"
include "vendor/gtest/googletest"
include "vendor/Coral/Coral.Native"

group "Libraries"
include "Libraries/LibMain"
include "Libraries/LibCore"
include "Libraries/LibAsset"
include "Libraries/LibScene"
include "Libraries/LibScript"
include "Libraries/LibWindow"

group "Tools"
-- NOTE: removing the terran editor during the rework as it will cause
-- a lot of build errors and it can be dealt with separately
--include "TerranEditor"

group "Runtime"
include "Sandbox"

