#include <iostream>

#include "Core/Window.h"

int main() 
{
	RenderKit::ScopePtr<RenderKit::Window> window(RenderKit::Window::Create());

	while (true)
	{
		window->OnUpdate();
	}

	return 0;
}