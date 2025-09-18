workspace "RenderKit"
	platforms { "x86", "x64" }
	configurations { "Debug", "Release" }
	startproject "RenderKit"
	buildoptions { "/utf-8" }

	configurations 
	{
		"Debug",
		"Release"
	}

	outputdir = "%{cfg.buildcfg}-%{cfg.architecture}"

	IncludeDirs = {}
	IncludeDirs["GLFW"] = "RenderKit/vendor/GLFW/include"
	IncludeDirs["GLAD"] = "RenderKit/vendor/GLAD/include"
	IncludeDirs["glm"] = "RenderKit/vendor/glm"

	filter "system:windows"
    	systemversion "latest"
    	defines { "RENDERKIT_WINDOWS", "RENDERKIT_GLFW", "RENDERKIT_OPENGL" }

	filter "system:linux"
   		defines { "RENDERKIT_LINUX" }

	filter "platforms:x86"
		architecture "x86"

	filter "platforms:x64"
		architecture "x64"

	filter "configurations:Debug"
		defines "RENDERKIT__DEBUG"
		runtime "Debug"
		symbols "On"

	filter "configurations:Release"
		defines "RENDERKIT__RELEASE"
		runtime "Release"
		optimize "On"

	group "Dependencies"
		include "RenderKit/vendor/GLFW"
		include "RenderKit/vendor/GLAD"
	group ""

	project "RenderKit"
		location "RenderKit"
		kind "ConsoleApp"
		language "C++"
		cppdialect "C++20"

		targetdir  ("bin/" .. outputdir .. "/%{prj.name}")
		objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

		files
		{
			"%{prj.name}/src/**.h",
			"%{prj.name}/src/**.cpp",

			"%{IncludeDirs.glm}/glm/**.hpp",
			"%{IncludeDirs.glm}/glm/**.inl"
		}

		includedirs
		{
			"%{prj.name}/src",
			"%{IncludeDirs.GLFW}",
			"%{IncludeDirs.GLAD}",
			"%{IncludeDirs.glm}"
		}

		links
		{
			"GLFW",
			"GLAD",
			"opengl32.lib"
		}