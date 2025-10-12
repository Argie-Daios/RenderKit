#include <iostream>
#include <random>
#include <chrono>

#include "Core/Window.h"

#include "Rendering/Quad.h"
#include "Rendering/RenderCommand.h"
#include "Camera/OrthographicCamera.h"
#include "Rendering/Renderer.h"
#include "Timer.h"

#include <glm/gtc/matrix_transform.hpp>

struct Entity : public RenderKit::RendererVertexAttributeHandle
{
	glm::vec3 Position;
	float Rotation = 0.0f;
	glm::vec2 Scale = glm::vec2(1.0f);
	glm::vec4 Color;

	Entity() = default;
	Entity(uint32_t batchID, const glm::vec3& position, float rotation,
		const glm::vec2& scale, const glm::vec4& color)
		: RenderKit::RendererVertexAttributeHandle(batchID), Position(position),
			Rotation(rotation), Scale(scale), Color(color)
	{
	}

	virtual void OnBufferWrite(RenderKit::Buffer& buffer, RenderKit::RendererBatchData& batchData,
		size_t vertexIndex) const override
	{
		using namespace RenderKit;

		glm::vec4& vertexPosition = batchData.VertexBufferPositions.at(vertexIndex);
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), Position) *
			glm::rotate(glm::mat4(1.0f), Rotation, glm::vec3(0.0f, 0.0f, 1.0f))
			* glm::scale(glm::mat4(1.0f), glm::vec3(Scale, 1.0f));
		glm::vec4 position = transform * vertexPosition;
		buffer.Write(&position[0], sizeof(float) * 4);
		buffer.Write(&Color[0], sizeof(float) * 4, sizeof(float) * 4);
	}
};

int main() 
{
	srand(time(NULL));
	RenderKit::ScopePtr<RenderKit::Window> window(RenderKit::Window::Create());
	RenderKit::RefPtr<RenderKit::Shader> shader = RenderKit::Shader::Create("res/vertex.glsl",
		"res/fragment.glsl");
	float aspectRatio = 16.0f / 9.0f;
	float zoomLevel = 20.0f;
	RenderKit::OrthographicCamera camera(-aspectRatio*zoomLevel, aspectRatio*zoomLevel,
		-zoomLevel, zoomLevel);

	uint32_t quadBatchID = RenderKit::Renderer::RegisterBatchInstance(
		RenderKit::RendererBatchPreset::Quad,
		shader, {
			{RenderKit::ShaderDataType::Float4, "Position"},
			{RenderKit::ShaderDataType::Float4, "Color"}
		},
		[&camera](const RenderKit::RefPtr<RenderKit::Shader>& shader) {
			shader->SetMat4("u_ViewProjectionMatrix", camera.GetViewProjectionMatrix());
		});

	RenderKit::RenderCommand::Init();
	RenderKit::Renderer::Init(1);
	RenderKit::RenderCommand::SetClearColor(glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));

	std::vector<Entity> entities;

	for (size_t i = 0U; i < 1000000; i++)
	{
		int xSign = rand() % 2 ? 1 : -1;
		int ySign = rand() % 2 ? 1 : -1;
		float xPos = rand() % 50;
		float yPos = rand() % 30;
		xPos *= xSign;
		yPos *= ySign;

		float rChannel = rand() % 255;
		float gChannel = rand() % 255;
		float bChannel = rand() % 255;
		rChannel /= 255.0f;
		gChannel /= 255.0f;
		bChannel /= 255.0f;

		entities.push_back(Entity(quadBatchID, glm::vec3(xPos, yPos, 0.0f),
			0.0f, glm::vec2(1.0f, 1.0f),
			glm::vec4(rChannel, gChannel, bChannel, 1.0f)));
	}

	RenderKit::Renderer::SetLineWidth(7.0f);

	bool increase = false;
	bool changed = false;
	TimerHandle timer;
	while (true)
	{
		RenderKit::RenderCommand::Clear();

		timer.Start();
		RenderKit::Renderer::Begin();

		for (Entity& entity : entities)
		{
			RenderKit::Renderer::Draw(entity);
		}
		if (changed)
		{
			increase = !increase;
			changed = false;
		}

		RenderKit::Renderer::End();
		timer.End();

		const RenderKit::RendererStats& stats = RenderKit::Renderer::GetStats();
		std::cout << "Total draw calls: " << stats.TotalDrawCalls << " estimate fps: "
			<< 1000000000.0f / timer.GetTimeElapsed() << "fps" << std::endl;

		window->OnUpdate();
	}

	return 0;
}