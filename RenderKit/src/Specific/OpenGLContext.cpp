#include "OpenGLContext.h"

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace RenderKit
{
	OpenGLContext::OpenGLContext(GLFWwindow* windowHandle)
		: m_WindowHandle(windowHandle)
	{
	}

	void OpenGLContext::Init()
	{
		glfwMakeContextCurrent(m_WindowHandle);
		int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
		if (status == 0)
		{
			std::cout << "Failed to initialize Glad!" << std::endl;
			return;
		}
	}

	void OpenGLContext::SwapBuffers()
	{
		glfwSwapBuffers(m_WindowHandle);
	}
}