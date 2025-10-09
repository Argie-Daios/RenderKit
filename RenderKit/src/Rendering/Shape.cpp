#include "Shape.h"

#include <glm/gtc/matrix_transform.hpp>

namespace RenderKit
{
	Shape::Shape()
	{
		m_VAO = VertexArray::Create();
	}

	void Shape::Bind() const
	{
		m_VAO->Bind();
		m_Shader->Bind();
	}

	void Shape::Unbind() const
	{
		m_VAO->Unbind();
		m_Shader->Unbind();
	}

	glm::mat4 Shape::GetModelMatrix()
	{
		return glm::translate(glm::mat4(1.0f), m_Position) * glm::rotate(glm::mat4(1.0f),
			glm::radians(m_Rotation), glm::vec3(0.0f, 0.0f, 1.0));
	}
}