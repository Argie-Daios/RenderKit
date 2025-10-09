#pragma once

#include <glm/glm.hpp>

namespace RenderKit
{
	class Camera
	{
	public:
		Camera() = default;

		inline virtual void SetPosition(const glm::vec3& position) 
		{
			m_Position = position;
			CalculateViewMatrix();
		}
		inline virtual const glm::vec3& GetPosition() const { return m_Position; }

		inline virtual void SetRotation(float rotation) 
		{ 
			m_Rotation = rotation;
			CalculateViewMatrix();
		}
		inline virtual float GetRotation() const { return m_Rotation; }

		inline virtual const glm::mat4& GetProjectionMatrix() const { return m_ProjectionMatrix; }
		inline virtual const glm::mat4& GetViewMatrix() const { return m_ViewMatrix; }
		inline virtual const glm::mat4& GetViewProjectionMatrix() const { return m_ViewProjectionMatrix; }
	protected:
		virtual void CalculateViewMatrix();
	protected:
		glm::vec3 m_Position = glm::vec3(0.0f);
		float m_Rotation = 0.0f;

		glm::mat4 m_ProjectionMatrix = glm::mat4(1.0f);
		glm::mat4 m_ViewMatrix = glm::mat4(1.0f);
		glm::mat4 m_ViewProjectionMatrix = glm::mat4(1.0f);
	};
}