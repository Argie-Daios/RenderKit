#pragma once

#include "Rendering/Shader.h"
#include <unordered_map>

namespace RenderKit
{
	class OpenGLShader : public Shader
	{
	public:
		OpenGLShader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath);
		virtual ~OpenGLShader();

		virtual void Bind() const override;
		virtual void Unbind() const override;

		virtual void SetMat4(const std::string& name, const glm::mat4& matrix) override;
	private:
		std::string GetShaderContent(const std::string& shaderPath) const;
		void CompileShaders(const std::unordered_map<uint32_t, std::string>& shaderSources);
	private:
		uint32_t m_RenderHandle;
	};
}