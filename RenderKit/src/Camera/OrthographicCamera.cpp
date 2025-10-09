#include "OrthographicCamera.h"

#include <glm/gtc/matrix_transform.hpp>

namespace RenderKit
{
	OrthographicCamera::OrthographicCamera(float left, float right, float bottom, float top)
	{
		m_ProjectionMatrix = glm::ortho(left, right, bottom, top);
		m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
	}
}