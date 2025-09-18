#include "RenderCommand.h"

namespace RenderKit
{
	ScopePtr<RendererAPI> RenderCommand::s_RendererAPI = RendererAPI::Create();
}