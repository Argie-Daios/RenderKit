#pragma once

#include "Camera.h"

namespace RenderKit
{
	class OrthographicCamera : public Camera
	{
	public:
		OrthographicCamera(float left, float right, float bottom, float top);
	};
}