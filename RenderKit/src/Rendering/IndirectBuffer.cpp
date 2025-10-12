#include "IndirectBuffer.h"

#include "Specific/OpenGLIndirectBuffer.h"

namespace RenderKit
{
	RefPtr<IndirectBuffer> RenderKit::IndirectBuffer::Create(
		DrawElementsIndirectCommand cmd)
	{
	#ifdef RENDERKIT_OPENGL
			return CreateRefPtr<OpenGLIndirectBuffer>(cmd);
	#else
		#error You need to specify graphics api macro. Options: (RENDERKIT_OPENGL)
	#endif
		return nullptr;
	}
}