#include "OpenGLShader.h"

#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <array>
#include <iostream>

namespace RenderKit
{
	OpenGLShader::OpenGLShader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath)
	{
		std::unordered_map<uint32_t, std::string> shaderSources;
		shaderSources[GL_VERTEX_SHADER] = GetShaderContent(vertexShaderPath);
		shaderSources[GL_FRAGMENT_SHADER] = GetShaderContent(fragmentShaderPath);
		CompileShaders(shaderSources);
	}

	OpenGLShader::~OpenGLShader()
	{
		glDeleteProgram(m_RenderHandle);
	}

	void OpenGLShader::Bind() const
	{
		glUseProgram(m_RenderHandle);
	}

	void OpenGLShader::Unbind() const
	{
		glUseProgram(0);
	}

	void OpenGLShader::SetMat4(const std::string& name, const glm::mat4& matrix)
	{
		GLint location = glGetUniformLocation(m_RenderHandle, name.c_str());

		if (location == -1)
			std::cout << "There is no uniform named '" << name << "'." << std::endl;

		glUniformMatrix4fv(location, 1, GL_FALSE, &matrix[0][0]);
	}

	std::string OpenGLShader::GetShaderContent(const std::string& shaderPath) const
	{
		std::ifstream stream(shaderPath);
		std::stringstream ss;
		ss << stream.rdbuf();
		return ss.str();
	}
	
	void OpenGLShader::CompileShaders(const std::unordered_map<uint32_t, std::string>& shaderSources)
	{
		m_RenderHandle = glCreateProgram();
		std::array<uint32_t, 2> shaderIDs;
		size_t shaderIDIndex = 0U;
		for (auto& [shaderType, shaderSrc] : shaderSources)
		{
			uint32_t shader = glCreateShader(shaderType);
			const char* sourceCStr = shaderSrc.c_str();
			glShaderSource(shader, 1, &sourceCStr, 0);
			glCompileShader(shader);

			GLint successfulCompilation = 0;
			glGetShaderiv(shader, GL_COMPILE_STATUS, &successfulCompilation);
			if (successfulCompilation == GL_FALSE)
			{
				GLint maxLength = 0;
				glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &maxLength);

				std::vector<GLchar> infoLog(maxLength);
				glGetShaderInfoLog(shader, maxLength, &maxLength, &infoLog[0]);

				glDeleteShader(shader);
				std::cout << infoLog.data() << std::endl;
				break;
			}
			glAttachShader(m_RenderHandle, shader);
			shaderIDs[shaderIDIndex++] = shader;
		}

		glLinkProgram(m_RenderHandle);
		GLint isLinked = 0;
		glGetProgramiv(m_RenderHandle, GL_LINK_STATUS, (int*)&isLinked);
		if (isLinked == GL_FALSE)
		{
			GLint maxLength = 0;
			glGetProgramiv(m_RenderHandle, GL_INFO_LOG_LENGTH, &maxLength);

			std::vector<GLchar> infoLog(maxLength);
			glGetProgramInfoLog(m_RenderHandle, maxLength, &maxLength, &infoLog[0]);
			glDeleteProgram(m_RenderHandle);

			for (auto id : shaderIDs)
				glDeleteShader(id);

			std::cout << infoLog.data() << std::endl;
			return;
		}

		for (auto id : shaderIDs)
		{
			glDetachShader(m_RenderHandle, id);
			glDeleteShader(id);
		}
	}
}