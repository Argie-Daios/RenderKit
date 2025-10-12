#pragma once

#include "Rendering/RendererAPI.h"

namespace RenderKit
{
	class OpenGLRendererAPI : public RendererAPI
	{
	public:
		virtual void Init() override;
		virtual void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override;

		virtual void SetClearColor(const glm::vec4& color) override;
		virtual void Clear() override;

		virtual void DrawIndexed(const RefPtr<VertexArray>& vertexArray, uint32_t indexCount = 0) override;
		virtual void DrawIndexedIndirect(const RefPtr<VertexArray>& vertexArray,
			const RefPtr<IndirectBuffer>& indirectBuffer) override;
		virtual void DrawLines(const RefPtr<VertexArray>& vertexArray, uint32_t count) override;

		virtual void SetLineWidth(float width) override;
	};
}