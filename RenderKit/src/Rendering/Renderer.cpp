#include "Renderer.h"

#include "RenderCommand.h"

#include <iostream>
#include <glad/glad.h>
#include <Timer.h>

namespace RenderKit
{
	struct RendererData
	{
		size_t MaxBatchCount = 50000;
		const uint32_t MaxTextureSlots = 32;
	};
	static RendererData s_RendererData;

	void Renderer::Init(size_t quadsPerBuffer)
	{
		const GLubyte* renderer = glGetString(GL_RENDERER);
		const GLubyte* vendor = glGetString(GL_VENDOR);
		const GLubyte* version = glGetString(GL_VERSION);
		const GLubyte* glslver = glGetString(GL_SHADING_LANGUAGE_VERSION);

		std::cout << "GPU Vendor   : " << vendor << std::endl;
		std::cout << "Renderer     : " << renderer << std::endl;
		std::cout << "OpenGL Version  : " << version << std::endl;
		std::cout << "GLSL Version    : " << glslver << std::endl;
	}

	void Renderer::Shutdown()
	{
		for (auto& [batchID, batchData] : s_BatchInstances)
		{
			batchData.VertexBufferBase.Release();
		}
	}

	uint32_t Renderer::RegisterBatchInstance(const RendererBatchPreset& preset,
		RefPtr<Shader> shader,
		const BufferLayout& bufferLayout,
		const std::function<void(const RefPtr<Shader>&)>& uniformCallback)
	{
		std::vector<glm::vec4> vertices;
		std::vector<uint32_t> indices;
		uint32_t batchID = 0;
		switch (preset)
		{
		case RendererBatchPreset::Quad:
		{
			vertices = {
				{-0.5f,  0.5f, 0.0f, 1.0f},
				{-0.5f, -0.5f, 0.0f, 1.0f},
				{ 0.5f, -0.5f, 0.0f, 1.0f},
				{ 0.5f,  0.5f, 0.0f, 1.0f}
			};
			indices = {
				0, 1, 3,
				3, 1, 2
			};
			batchID = RenderKit::Renderer::RegisterBatchDrawElementsInstance(shader, vertices, indices,
				bufferLayout, uniformCallback);
			break;
		}
		case RendererBatchPreset::Triangle:
		{
			vertices = {
				{ 0.0f,  0.5f, 0.0f, 1.0f},
				{-0.5f, -0.5f, 0.0f, 1.0f},
				{ 0.5f, -0.5f, 0.0f, 1.0f}
			};
			indices = {
				0, 1, 2
			};
			batchID = RenderKit::Renderer::RegisterBatchDrawElementsInstance(shader, vertices, indices,
				bufferLayout, uniformCallback);
			break;
		}
		case RendererBatchPreset::Line:
		{
			vertices = {
				{-0.5f,  0.0f, 0.0f, 1.0f},
				{ 0.0f,  0.0f, 0.0f, 1.0f},
			};
			batchID = RenderKit::Renderer::RegisterBatchDrawLinesInstance(shader, vertices, bufferLayout,
				uniformCallback);
			break;
		}
		}

		return batchID;
	}

	uint32_t Renderer::RegisterBatchDrawElementsInstance(RefPtr<Shader> shader,
		const std::vector<glm::vec4>& vertexPositions,
		const std::vector<uint32_t>& indices,
		const BufferLayout& bufferLayout,
		const std::function<void(const RefPtr<Shader>&)>& uniformCallback)
	{
		uint32_t id = static_cast<uint32_t>(s_BatchInstances.size());
		s_BatchInstances.try_emplace(id);
		RendererBatchData& renderBatchData = s_BatchInstances.at(id);
		renderBatchData.DrawMethod = RendererDrawMethod::Elements;

		// Initialize quantity info

		renderBatchData.VertexCount = vertexPositions.size();
		renderBatchData.MaxVertices = renderBatchData.VertexCount * s_RendererData.MaxBatchCount;
		renderBatchData.IndexCount = indices.size();
		renderBatchData.MaxIndices = renderBatchData.IndexCount * s_RendererData.MaxBatchCount;

		// Initialize VAO, VBO, IBO

		renderBatchData.VAO = VertexArray::Create();

		uint32_t vboSize = GetSizeOfLayout(bufferLayout);
		renderBatchData.VBO = VertexBuffer::Create(vboSize * renderBatchData.MaxVertices);
		renderBatchData.VBO->SetLayout(bufferLayout);
		renderBatchData.VAO->AddVertexBuffer(renderBatchData.VBO);
		renderBatchData.VertexBufferPositions = vertexPositions;

		size_t bufferSize = vboSize * renderBatchData.MaxVertices;
		renderBatchData.VertexBufferBase = Buffer(::operator new(vboSize * renderBatchData.MaxVertices),
			bufferSize);

		std::vector<uint32_t> quadIndicies(renderBatchData.MaxIndices);

		uint32_t offset = 0;
		for (uint32_t i = 0; i < renderBatchData.MaxIndices; i += renderBatchData.IndexCount)
		{
			for (uint32_t j = 0; j < renderBatchData.IndexCount; j++)
			{
				quadIndicies[i + j] = offset + indices.at(j);
			}
			offset += renderBatchData.VertexCount;
		}

		RefPtr<IndexBuffer> ibo;
		ibo = IndexBuffer::Create(quadIndicies.data(), renderBatchData.MaxIndices);
		renderBatchData.VAO->SetIndexBuffer(ibo);

		renderBatchData.Shader = shader;
		renderBatchData.UniformCallback = uniformCallback;

		return id;
	}

	uint32_t Renderer::RegisterBatchDrawLinesInstance(RefPtr<Shader> shader,
		const std::vector<glm::vec4>& vertexPositions,
		const BufferLayout& bufferLayout,
		const std::function<void(const RefPtr<Shader>&)>& uniformCallback)
	{
		uint32_t id = static_cast<uint32_t>(s_BatchInstances.size());
		s_BatchInstances.try_emplace(id);
		RendererBatchData& renderBatchData = s_BatchInstances.at(id);
		renderBatchData.DrawMethod = RendererDrawMethod::Lines;

		// Initialize quantity info

		renderBatchData.VertexCount = vertexPositions.size();
		renderBatchData.MaxVertices = renderBatchData.VertexCount * s_RendererData.MaxBatchCount;
		renderBatchData.IndexCount = 2U;
		renderBatchData.MaxIndices = renderBatchData.IndexCount * s_RendererData.MaxBatchCount;

		// Initialize VAO, VBO, IBO

		renderBatchData.VAO = VertexArray::Create();

		uint32_t vboSize = GetSizeOfLayout(bufferLayout);
		renderBatchData.VBO = VertexBuffer::Create(vboSize * renderBatchData.MaxVertices);
		renderBatchData.VBO->SetLayout(bufferLayout);
		renderBatchData.VAO->AddVertexBuffer(renderBatchData.VBO);
		renderBatchData.VertexBufferPositions = vertexPositions;

		size_t bufferSize = vboSize * renderBatchData.MaxVertices;
		renderBatchData.VertexBufferBase = Buffer(::operator new(vboSize * renderBatchData.MaxVertices),
			bufferSize);

		renderBatchData.Shader = shader;
		renderBatchData.UniformCallback = uniformCallback;

		return id;
	}

	void Renderer::Begin()
	{
		ResetBatches();
		ResetStats();
	}

	void Renderer::Flush()
	{
		for (auto& [batchID, batchData] : s_BatchInstances)
		{
			if (batchData.TotalIndicesToDraw <= 0) continue;
			uint32_t dataSize = (uint32_t)(batchData.VertexBufferPtr.As<uint8_t>() -
				batchData.VertexBufferBase.As<uint8_t>());
			batchData.VBO->SetData(batchData.VertexBufferBase.Data, dataSize);

			batchData.Shader->Bind();
			batchData.UniformCallback(batchData.Shader);

			switch (batchData.DrawMethod)
			{
			case RendererDrawMethod::Elements:
			{
				RenderCommand::DrawIndexed(batchData.VAO, batchData.TotalIndicesToDraw);

				/*DrawElementsIndirectCommand drawElements;
				drawElements.Count = batchData.VAO->GetIndexBuffer()->GetCount();
				drawElements.InstanceCount = 1;
				drawElements.FirstIndex = 0;
				drawElements.BaseVertex = 0;
				drawElements.BaseInstance = 0;
				RefPtr<IndirectBuffer> indirectBuffer =
					IndirectBuffer::Create(drawElements);
				RenderCommand::DrawIndexedIndirect(batchData.VAO, indirectBuffer);*/
				break;
			}
			case RendererDrawMethod::Lines:
			{
				RenderCommand::DrawLines(batchData.VAO, batchData.TotalIndicesToDraw);
				break;
			}
			}
			s_Stats.TotalDrawCalls++;
		}

		ResetBatches();
	}

	void Renderer::ResetBatches()
	{
		for (auto& [batchID, batchData] : s_BatchInstances)
		{
			batchData.TotalIndicesToDraw = 0;
			batchData.VertexBufferPtr = batchData.VertexBufferBase;
		}
	}

	void Renderer::ResetStats()
	{
		s_Stats.TotalDrawCalls = 0U;
		s_Stats.TotalVertices = 0U;
		s_Stats.TotalIndices = 0U;
	}

	void Renderer::End()
	{
		Flush();
	}

	void Renderer::Draw(const RendererVertexAttributeHandle& handle)
	{
		RendererBatchData& batchRenderData = s_BatchInstances.at(handle.BatchID);
		
		if (batchRenderData.TotalIndicesToDraw + batchRenderData.VertexCount *
			batchRenderData.IndexCount >= batchRenderData.MaxIndices)
		{
			Flush();
		}

		for (size_t index = 0; index < batchRenderData.VertexCount; index++)
		{
			handle.OnBufferWrite(batchRenderData.VertexBufferPtr, batchRenderData, index);
			size_t dataSize = GetSizeOfLayout(batchRenderData.VBO->GetLayout());
			batchRenderData.VertexBufferPtr.Advance(dataSize);
		}
		batchRenderData.TotalIndicesToDraw += batchRenderData.IndexCount;
	}

	void Renderer::SetLineWidth(float width)
	{
		RenderCommand::SetLineWidth(width);
	}

	size_t Renderer::GetSizeOfLayout(const BufferLayout& bufferLayout)
	{
		size_t totalSize = 0U;
		for (const BufferElement& bufferElement : bufferLayout)
		{
			totalSize += ShaderDataTypeSize(bufferElement.Type);
		}
		return totalSize;
	}
}