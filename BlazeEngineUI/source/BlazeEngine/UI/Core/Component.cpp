#include "pch.h"
#include "BlazeEngine/UI/Core/Component.h"

#include "BlazeEngine/UI/Core/Node.h"

namespace Blaze::UI
{
	Component::Component(Node& node)
		: node(node)
	{
		node.AddComponent(*this);
	}
	Component::~Component()
	{
		node.RemoveComponent(*this);
	}
}
