project "Tracy"
kind "StaticLib"
staticruntime "off"
language "C++"
cppdialect "C++17"

targetdir("%{prj.location}/bin/" .. outputdir)
objdir("%{prj.location}/bin-int/" .. outputdir)

files {
    "tracy/public/TracyClient.cpp",
    "tracy/public/**/*.h",
    "tracy/public/**/*.hpp",
}

includedirs {
    "tracy/public/"
}

filter "system:windows"
    architecture "x86_64"
    systemversion "latest"

filter "system:linux"
    architecture "x86_64"

filter "configurations:Debug"
    runtime "Debug"
    symbols "on"
    conformancemode "on"

filter "configurations:Release"
    runtime "Release"
    optimize "on"
    conformancemode "on"

filter {}
