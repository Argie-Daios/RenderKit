#include "VertexArray.h"

#include "Specific/OpenGLVertexArray.h"

namespace RenderKit
{
	RefPtr<VertexArray> VertexArray::Create()
	{
	#ifdef RENDERKIT_OPENGL
		return CreateRefPtr<OpenGLVertexArray>();
	#else
		#error You need to specify graphics api macro. Options: (RENDERKIT_OPENGL)
	#endif
		return nullptr;
	}
}