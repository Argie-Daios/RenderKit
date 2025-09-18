#include "VIBuffer.h"

#include "Specific/OpenGLVIBuffer.h"

namespace RenderKit
{
	RefPtr<VertexBuffer> VertexBuffer::Create(uint32_t size)
	{
	#ifdef RENDERKIT_OPENGL
		return CreateRefPtr<OpenGLVertexBuffer>(size);
	#else
		#error You need to specify graphics api macro. Options: (RENDERKIT_OPENGL)
	#endif
		return nullptr;
	}

	RefPtr<VertexBuffer> VertexBuffer::Create(float* vertices, uint32_t size)
	{
	#ifdef RENDERKIT_OPENGL
			return CreateRefPtr<OpenGLVertexBuffer>(vertices, size);
	#else
		#error You need to specify graphics api macro. Options: (RENDERKIT_OPENGL)
	#endif
		return nullptr;
	}

	RefPtr<IndexBuffer> IndexBuffer::Create(uint32_t* indices, uint32_t count)
	{
	#ifdef RENDERKIT_OPENGL
			return CreateRefPtr<OpenGLIndexBuffer>(indices, count);
	#else
		#error You need to specify graphics api macro. Options: (RENDERKIT_OPENGL)
	#endif
		return nullptr;
	}
}