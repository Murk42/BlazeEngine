#include "pch.h"
#include "BlazeEngine/UI/Core/StyleManager.h"

namespace Blaze::UI
{
	void StyleManager::CleanStyles()
	{
		if (!anyStyleDirty)
			return;

		for (auto& styleContainer : styleData)
			styleContainer->CleanStyles();

		anyStyleDirty = false;
	}
}
