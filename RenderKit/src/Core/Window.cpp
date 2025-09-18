#include "Window.h"

#include "Specific/GLFWWindow.h"

namespace RenderKit
{
	Window* Window::Create(const WindowProps& windowProps)
	{
	#ifdef RENDERKIT_GLFW
		return new GLFWWindow(windowProps);
	#else
		#error You need to specify window api macro. Options: (RENDERKIT_GLFW)
	#endif
		return nullptr;
	}
}