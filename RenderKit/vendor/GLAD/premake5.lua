project "GLAD"
	kind "StaticLib"
	language "C"

	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

	files
	{
		"include/glad/glad.h",
		"include/KHR/khrplatrform.h",
		"src/glad.c"
	}

	includedirs
	{
		"include"
	}

    filter "system:windows"
		systemversion "latest"