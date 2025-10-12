#pragma once

#include "Core/Core.h"

namespace RenderKit
{
	struct DrawElementsIndirectCommand 
	{
		unsigned int Count;
		unsigned int InstanceCount;
		unsigned int FirstIndex;
		unsigned int BaseVertex;
		unsigned int BaseInstance;
	};

	class IndirectBuffer
	{
	public:
		virtual ~IndirectBuffer() {};

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		static RefPtr<IndirectBuffer> Create(DrawElementsIndirectCommand cmd);
	};
}