#pragma once

#include "Rendering/IndirectBuffer.h"

namespace RenderKit
{
	class OpenGLIndirectBuffer : public IndirectBuffer
	{
	public:
		OpenGLIndirectBuffer(const DrawElementsIndirectCommand& cmd);

		virtual void Bind() const override;
		virtual void Unbind() const override;
	private:
		uint32_t m_RenderHandle;
	};
}