#pragma once

#include "Rendering/Shader.h"

namespace RenderKit
{
	class OpenGLShader : public Shader
	{
	public:
		OpenGLShader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath);
		virtual ~OpenGLShader();

		virtual void Bind() const override;
		virtual void Unbind() const override;
	private:
		uint32_t m_RenderHandle;
	};
}