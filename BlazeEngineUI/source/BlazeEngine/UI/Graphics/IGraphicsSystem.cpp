#include "pch.h"
#include "BlazeEngine/UI/Graphics/IGraphicsSystem.h"

#include "BlazeEngine/UI/Graphics/RenderComponent.h"

namespace Blaze::UI
{
	void*& IGraphicsSystem::GetComponentDataPointer(RenderComponent& component)
	{
		return component.data;
	}
}
