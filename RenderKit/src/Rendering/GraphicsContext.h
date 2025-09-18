#pragma once

#include "Core/Core.h"

namespace RenderKit
{
	class GraphicsContext
	{
	public:
		virtual ~GraphicsContext() = default;

		virtual void Init() = 0;
		virtual void SwapBuffers() = 0;

		static ScopePtr<GraphicsContext> Create(void* window);
	};
}