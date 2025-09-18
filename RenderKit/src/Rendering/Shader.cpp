#include "Shader.h"

#include "Specific/OpenGLShader.h"

namespace RenderKit
{
	RefPtr<Shader> Shader::Create(const std::string& vertexShaderPath, const std::string& fragmentShaderPath)
	{
	#ifdef RENDERKIT_OPENGL
		return CreateRefPtr<OpenGLShader>(vertexShaderPath, fragmentShaderPath);
	#else
		#error You need to specify graphics api macro. Options: (RENDERKIT_OPENGL)
	#endif
		return nullptr;
	}
}