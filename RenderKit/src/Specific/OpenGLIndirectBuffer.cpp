#include "OpenGLIndirectBuffer.h"

#include <glad/glad.h>

namespace RenderKit
{
	OpenGLIndirectBuffer::OpenGLIndirectBuffer(const DrawElementsIndirectCommand& cmd)
	{
		glGenBuffers(1, &m_RenderHandle);
		glBindBuffer(GL_DRAW_INDIRECT_BUFFER, m_RenderHandle);
		glBufferData(GL_DRAW_INDIRECT_BUFFER, sizeof(cmd), &cmd, GL_STATIC_DRAW);
	}

	void OpenGLIndirectBuffer::Bind() const
	{
		glBindBuffer(GL_DRAW_INDIRECT_BUFFER, m_RenderHandle);
	}

	void OpenGLIndirectBuffer::Unbind() const
	{
		glBindBuffer(GL_DRAW_INDIRECT_BUFFER, 0);
	}
}