#include "GraphicsContext.h"

#include "Specific/OpenGLContext.h"

namespace RenderKit
{
	ScopePtr<GraphicsContext> GraphicsContext::Create(void* window)
	{
	#ifdef RENDERKIT_OPENGL
			return CreateScopePtr<OpenGLContext>(static_cast<GLFWwindow*>(window));
	#else
		#error You need to specify graphics api macro. Options: (RENDERKIT_OPENGL)
	#endif
		return nullptr;
	}
}