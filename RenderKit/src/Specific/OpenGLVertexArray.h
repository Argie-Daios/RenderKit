#pragma once

#include "Rendering/VertexArray.h"

namespace RenderKit
{
	class OpenGLVertexArray : public VertexArray
	{
	public:
		OpenGLVertexArray();
		virtual ~OpenGLVertexArray();

		virtual void Bind() const override;
		virtual void Unbind() const override;

		virtual void AddVertexBuffer(const RefPtr<VertexBuffer>& vertexBuffer) override;
		virtual void SetIndexBuffer(const RefPtr<IndexBuffer>& indexBuffer) override;

		virtual const std::vector<RefPtr<VertexBuffer>>& GetVertexBuffers() const override { return m_VertexBuffers; }
		virtual const RefPtr<IndexBuffer>& GetIndexBuffer() const override { return m_IndexBuffer; }
	private:
		uint32_t m_RenderHandle;
		uint32_t m_VertexBufferIndex = 0;
		std::vector<RefPtr<VertexBuffer>> m_VertexBuffers;
		RefPtr<IndexBuffer> m_IndexBuffer;
	};
}