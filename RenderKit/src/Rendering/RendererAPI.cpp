#include "RendererAPI.h"

#include "Specific/OpenGLRendererAPI.h"

namespace RenderKit
{
	ScopePtr<RendererAPI> RendererAPI::Create()
	{
	#ifdef RENDERKIT_OPENGL
		return CreateScopePtr<OpenGLRendererAPI>();
	#else
		#error You need to specify graphics api macro. Options: (RENDERKIT_OPENGL)
	#endif
		return nullptr;
	}
}