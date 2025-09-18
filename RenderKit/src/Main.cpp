#include <iostream>

#include "Core/Window.h"

#include "Rendering/VertexArray.h"
#include "Rendering/Shader.h"
#include "Rendering/RenderCommand.h"

int main() 
{
	RenderKit::ScopePtr<RenderKit::Window> window(RenderKit::Window::Create());

	RenderKit::RefPtr<RenderKit::VertexArray> vao = RenderKit::VertexArray::Create();

	float vertices[] = {
		-0.5,  0.5,
		-0.5, -0.5,
		 0.5, -0.5,
		 0.5,  0.5 
	};
	RenderKit::RefPtr<RenderKit::VertexBuffer> vbo = RenderKit::VertexBuffer::Create(vertices, 
		8 * sizeof(float));
	vbo->SetLayout({
		{RenderKit::ShaderDataType::Float2, "Position"}
	});

	uint32_t indices[] = {
		0, 1, 3,
		3, 1, 2
	};
	RenderKit::RefPtr<RenderKit::IndexBuffer> ibo = RenderKit::IndexBuffer::Create(indices, 6);

	vao->AddVertexBuffer(vbo);
	vao->SetIndexBuffer(ibo);

	RenderKit::RefPtr<RenderKit::Shader> shader = RenderKit::Shader::Create("res/vertex.glsl",
		"res/fragment.glsl");

	RenderKit::RenderCommand::Init();
	RenderKit::RenderCommand::SetClearColor(glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));
	while (true)
	{
		RenderKit::RenderCommand::Clear();

		shader->Bind();
		RenderKit::RenderCommand::DrawIndexed(vao);

		window->OnUpdate();
	}

	return 0;
}