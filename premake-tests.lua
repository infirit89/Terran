require "vendor/premake-vscode"
--require "extensions/vscode"
require "dependecies"

workspace "Terran-Tests"

--  NOTE: for now setting the startproj to be Sandbox only for the rework

configurations {
    "Debug",
    "Release",
}

multiprocessorcompile "On"

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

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
include "vendor/gtest/googletest"
include "vendor/Coral/Coral.Native"

group "Libraries"
include "Libraries/LibMain"
include "Libraries/LibCore"
include "Libraries/LibAsset"
include "Libraries/LibScene"
include "Libraries/LibScript"
include "Libraries/LibWindow"

group "Tests"
include "Tests/LibCore"
include "Tests/LibScene"
include "Tests/LibAsset"
