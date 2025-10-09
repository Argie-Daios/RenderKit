#pragma once

#include "Core/Core.h"
#include <string>
#include <glm/glm.hpp>

namespace RenderKit
{
	class Shader
	{
	public:
		virtual ~Shader() {}

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		virtual void SetMat4(const std::string& name, const glm::mat4& matrix) = 0;

		static RefPtr<Shader> Create(const std::string& vertexShaderPath, const std::string& fragmentShaderPath);
	};
}