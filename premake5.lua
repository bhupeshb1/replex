workspace "RePlex"
  configurations { "Debug", "Release" }
  language "C++"
  targetdir "bin/%{cfg.buildcfg}"

  -- FIX: Google Test requires C++17 now
  cppdialect "C++17"

  filter "configurations:Debug"
    defines { "DEBUG" }
    flags { "Symbols" }

  filter "configurations:Release"
    defines { "RELEASE" }
    optimize "On"

  project "RePlex"
    kind "SharedLib"
    files { "lib/**.h", "lib/**.cpp" }

  project "RePlexTest"
    kind "SharedLib"
    files { "test/**.h", "test/**.cpp", "test/pub/*.h" }
    includedirs { "lib/pub" }

  project "GoogleTest"
    kind "StaticLib"
    files { "googletest/googletest/src/gtest-all.cc" }
    includedirs { "googletest/googletest/include", "googletest/googletest" }

  project "RePlexRuntime"
    kind "ConsoleApp"
    files { "runtime/**.h", "runtime/**.cpp" }
    -- Link both libraries here
    links { "RePlex", "GoogleTest" }
    -- Include all paths here
    includedirs { "lib/pub", "test/pub", "googletest/googletest/include" }
