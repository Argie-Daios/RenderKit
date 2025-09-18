#pragma once

#include <memory>

namespace RenderKit
{
	template<typename Type>
	using ScopePtr = std::unique_ptr<Type>;
	template<typename Type>
	using RefPtr = std::shared_ptr<Type>;

	template<typename Type, typename ... Args>
	inline ScopePtr<Type> CreateScopePtr(Args&& ... args)
	{
		return std::make_unique<Type>(std::forward<Args>(args)...);
	}

	template<typename Type, typename ... Args>
	inline RefPtr<Type> CreateRefPtr(Args&& ... args)
	{
		return std::make_shared<Type>(std::forward<Args>(args)...);
	}
}