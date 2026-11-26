newoption {
    trigger = "buildImport",
    value = "bool",
    description = "Choose a linking result",
    allowed = {
        { "no",     "Don't build asset importers" },
        { "false",  "Don't build asset importers" },
        { "yes",    "Build asset importers" },
        { "true",   "Build asset importers" },
    },
    default = "yes"
}

local localBinLocation = "%{wks.location}/bin/%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}/%{prj.name}"
local localBinIntLocation = "%{wks.location}/bin-int/%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}/%{prj.name}"

if (outputBinDirectory ~= nil) then localBinLocation = outputBinDirectory .. "/%{prj.name}" end
if (outputInterDirectory ~= nil) then localBinIntLocation = outputInterDirectory .. "/%{prj.name}" end

MOON_ASSET_OUTPUT_DIR = localBinLocation

local g = premake.api.scope.group
local name = g and g.name or ""

project "*"
    group "Dependencies"
        include "Dependencies/MoonCore" -- Core
    group (name)

project "MoonAsset"
    kind "SharedLib"
    language "C++"
    cppdialect "C++23"
    staticruntime "off"
    allmodulespublic "off"
    scanformoduledependencies "off"
    exceptionhandling "off"
    multiprocessorcompile "on"

    targetdir (localBinLocation)
    objdir    (localBinIntLocation)

    characterset "Unicode"

    files 
    {
        -- Include
        "Include/**.h",
        "Include/**.hpp",
        "Include/**.cppm",
        "Include/**.inl",
        
        -- Source
        "Source/**.h",
        "Source/**.hpp",
        "Source/**.inl",
        "Source/**.cpp",
        "Source/**.cppm"
    }

    uses { "Core" }

    includedirs 
    {
        "Include/MoonAsset",
        "Source",
    }

    defines 
    {
        "MOON_ASSET_BUILD", 
        "_WINDLL",
    }

    links
    {
        "Core",
    }

    libdirs
    {
        MOON_CORE_OUTPUT_DIR,
        DXC_OUTPUT_DIR,
        SPIRV_TOOLS_OUTPUT_DIR,
    }

    filter "system:windows"
        systemversion "latest"
        includedirs { "C:/Windows/System32" }
       
    filter "action:vs*"
        buildoptions { "/utf-8" }
    filter "action:clang*"
        --buildoptions { "-fmodules-ts", "-fimplicit-modules", "-fimplicit-module-maps" }

    -- Option configurations
    filter { "options:buildImport=false or no" }
        removefiles {
            -- Include
            "Include/MoonAsset/Importers/**.h",
            "Include/MoonAsset/Importers/**.hpp",
            "Include/MoonAsset/Importers/**.cppm",
            "Include/MoonAsset/Importers/**.inl",
            
            -- Source
            "Source/Importers/**.h",
            "Source/Importers/**.hpp",
            "Source/Importers/**.inl",
            "Source/Importers/**.cpp",
            "Source/Importers/**.cppm"
        }

    filter "files:**.cppm"
        compileas "Module"
    filter "files:**.cpp"
        compileas "C++"

    filter "configurations:Debug"
        defines "MA_DEBUG"
        symbols "on"
        runtime "Debug"
    filter "configurations:Release"
        defines "MA_RELEASE"
        optimize "on"
        runtime "Release"
    filter {}

    usage "PUBLIC"
        includedirs
        {
            "Include",
        }
        defines { "FMT_HEADER_ONLY" }
        filter "options:link=static"
            defines { "MOON_CORE_STATIC_LIB" }
        filter {}