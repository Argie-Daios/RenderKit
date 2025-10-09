#pragma once

#include "VertexArray.h"
#include "Shader.h"
#include <glm/glm.hpp>

namespace RenderKit
{
	class Shape
	{
	public:
		Shape();

		void Bind() const;
		void Unbind() const;

		void SetPosition(const glm::vec3& position) { m_Position = position; }
		void SetRotation(float rotation) { m_Rotation = rotation; }

		glm::vec3 GetPosition() const { return m_Position; }
		float GetRotation() const { return m_Rotation; }
		glm::mat4 GetModelMatrix();
		inline RefPtr<VertexArray> GetVertexArray() const { return m_VAO; }
		inline RefPtr<Shader> GetShader() const { return m_Shader; }
	protected:
		RefPtr<VertexArray> m_VAO;
		RefPtr<Shader> m_Shader;

		glm::vec3 m_Position = glm::vec3(0.0f);
		float m_Rotation = 0.0f;
	};
}