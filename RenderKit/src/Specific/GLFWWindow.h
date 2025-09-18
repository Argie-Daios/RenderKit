#pragma once

#include "Core/Window.h"

#include <GLFW/glfw3.h>
#include "Rendering/GraphicsContext.h"

namespace RenderKit
{
	class GLFWWindow : public Window
	{
	public:
		GLFWWindow(const WindowProps& windowProps);
		virtual ~GLFWWindow();

		virtual void OnUpdate();

		inline virtual unsigned int GetWidth() const { return m_Data.Width; }
		inline virtual unsigned int GetHeight() const { return m_Data.Height; }

		virtual void SetVSync(bool enabled);
		virtual bool IsVSync() const;

		virtual void* GetNativeWindow() const { return (void*)m_Window; }
	private:
		void Init(const WindowProps& windowProps);
		void Shutdown();
	private:
		GLFWwindow* m_Window;
		ScopePtr<GraphicsContext> m_Context;

		struct WindowData
		{
			std::string Title;
			unsigned int Width, Height;
			bool VSync;

			WindowData() = default;
		} m_Data;
	};
}