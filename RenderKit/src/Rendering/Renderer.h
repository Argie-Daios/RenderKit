#pragma once

#include "VertexArray.h"
#include "Shader.h"
#include "Core/Buffer.h"

#include <vector>
#include <unordered_map>
#include <functional>
#include <glm/glm.hpp>

namespace RenderKit
{
	enum class RendererBatchPreset
	{
		Quad, Triangle, Line
	};

	enum class RendererDrawMethod
	{
		Elements, Lines
	};

	struct RendererBatchData
	{
	public:
		std::vector<glm::vec4> VertexBufferPositions;
	private:
		RendererDrawMethod DrawMethod;
		RefPtr<VertexArray> VAO;
		RefPtr<VertexBuffer> VBO;
		RefPtr<Shader> Shader;
		std::function<void(const RefPtr<RenderKit::Shader>&)> UniformCallback;

		Buffer VertexBufferBase;
		Buffer VertexBufferPtr;

		uint32_t TotalIndicesToDraw = 0;

		uint32_t VertexCount = 0;
		uint32_t IndexCount = 0;
		uint32_t MaxIndices = 0;
		uint32_t MaxVertices = 0;

		friend class Renderer;
	};

	struct RendererStats
	{
		size_t TotalDrawCalls = 0U;
		size_t TotalVertices = 0U;
		size_t TotalIndices = 0U;
	};

	struct RendererVertexAttributeHandle
	{
		uint32_t BatchID;

		RendererVertexAttributeHandle(uint32_t batchID)
			: BatchID(batchID)
		{

		}
		virtual void OnBufferWrite(Buffer& buffer, RendererBatchData& batchData, size_t vertexIndex) const = 0;
	};

	class Renderer
	{
	public:
		static void Init(size_t quadsPerBuffer);
		static void Shutdown();
		
		static uint32_t RegisterBatchInstance(const RendererBatchPreset& preset,
			RefPtr<Shader> shader,
			const BufferLayout& bufferLayout,
			const std::function<void(const RefPtr<Shader>&)>& uniformCallback);

		static uint32_t RegisterBatchDrawElementsInstance(RefPtr<Shader> shader,
			const std::vector<glm::vec4>& vertexPositions,
			const std::vector<uint32_t>& indices,
			const BufferLayout& bufferLayout,
			const std::function<void(const RefPtr<Shader>&)>& uniformCallback =
			[](const RefPtr<Shader>&) {} );
		static uint32_t RegisterBatchDrawLinesInstance(RefPtr<Shader> shader,
			const std::vector<glm::vec4>& vertexPositions,
			const BufferLayout& bufferLayout,
			const std::function<void(const RefPtr<Shader>&)>& uniformCallback =
			[](const RefPtr<Shader>&) {});

		inline static const RendererBatchData& GetBatchData(uint32_t batchInstanceID) 
		{
			return s_BatchInstances.at(batchInstanceID);
		}
		inline static const RendererStats& GetStats() { return s_Stats; }

		static void Begin();
		static void End();

		static void Draw(const RendererVertexAttributeHandle& handle);

		static void SetLineWidth(float width);
	private:
		static void Flush();
		static void ResetBatches();
		static void ResetStats();
		static size_t GetSizeOfLayout(const BufferLayout& bufferLayout);
	private:
		inline static std::unordered_map<uint32_t, RendererBatchData> s_BatchInstances;
		inline static RendererStats s_Stats;
	};
}