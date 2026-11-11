#pragma once
#include <BlazeEngine/Core/BlazeEngineCoreDefines.h>
#include "BlazeEngine/UI/Core/Node.h"

namespace Blaze::UI
{
	class BLAZE_API Component
	{
	public:
		Node& node;

		Component(Node& node);
		virtual ~Component();
	private:
	};
}