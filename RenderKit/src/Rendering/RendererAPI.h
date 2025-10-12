#pragma once

#include <glm/glm.hpp>
#include "VertexArray.h"
#include "IndirectBuffer.h"

namespace RenderKit
{
	class RendererAPI
	{
	public:
		virtual ~RendererAPI() = default;

		virtual void Init() = 0;
		virtual void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
		virtual void SetClearColor(const glm::vec4& color) = 0;
		virtual void Clear() = 0;

		virtual void DrawIndexed(const RefPtr<VertexArray>& vertexArray, uint32_t indexCount = 0) = 0;
		virtual void DrawIndexedIndirect(const RefPtr<VertexArray>& vertexArray,
			const RefPtr<IndirectBuffer>& indirectBuffer) = 0;
		virtual void DrawLines(const RefPtr<VertexArray>& vertexArray, uint32_t count) = 0;

		virtual void SetLineWidth(float width) = 0;

		static ScopePtr<RendererAPI> Create();
	};
}