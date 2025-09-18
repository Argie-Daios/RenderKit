#include "GLFWWindow.h"

namespace RenderKit
{
	static bool s_GLFWInitialized = false;

	GLFWWindow::GLFWWindow(const WindowProps& windowProps)
	{
		Init(windowProps);
	}

	GLFWWindow::~GLFWWindow()
	{
		Shutdown();
	}

	void GLFWWindow::OnUpdate()
	{
		glfwPollEvents();
		glfwSwapBuffers(m_Window);
	}

	void GLFWWindow::SetVSync(bool enabled)
	{
		glfwSwapInterval(enabled ? 1 : 0);
		m_Data.VSync = enabled;
	}

	bool GLFWWindow::IsVSync() const
	{
		return m_Data.VSync;
	}

	void GLFWWindow::Init(const WindowProps& windowProps)
	{
		m_Data.Title = windowProps.Title;
		m_Data.Width = windowProps.Width;
		m_Data.Height = windowProps.Height;
		
		if (!s_GLFWInitialized)
		{
			int success = glfwInit();
			s_GLFWInitialized = true;
		}

		m_Window = glfwCreateWindow((int)windowProps.Width, (int)windowProps.Height,
			m_Data.Title.c_str(), nullptr, nullptr);

		SetVSync(true);
	}

	void GLFWWindow::Shutdown()
	{
		
	}
}