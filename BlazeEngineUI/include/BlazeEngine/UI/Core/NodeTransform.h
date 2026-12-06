#pragma once
#include "BlazeEngine/Core/Math/Vector.h"

namespace Blaze::UI
{
	struct BLAZE_API NodeTransform
	{
		Vec2f position = Vec2f(0.0f, 0.0f);
		Vec2f parentPivot = Vec2f(0.5f, 0.5f);
		Vec2f pivot = Vec2f(0.5f, 0.5f);
		Vec2f size = Vec2f(100.0f, 100.0f);
		float rotation = 0.0f;

		bool operator==(const NodeTransform& other) const = default;
		bool operator!=(const NodeTransform& other) const = default;
	};

	/*
		Region a node clips its children to when its clip children flag is set, in the node's frame. Each corner is
		anchor * finalSize + offset * finalScale, the same way NodeTransform places a node in its parent. The default is
		the node's bounds, a uniform inset of b is offsetMin = (b, b), offsetMax = (-b, -b)
	*/
	struct BLAZE_API NodeChildrenClip
	{
		Vec2f anchorMin = Vec2f(0.0f, 0.0f);
		Vec2f offsetMin = Vec2f(0.0f, 0.0f);
		Vec2f anchorMax = Vec2f(1.0f, 1.0f);
		Vec2f offsetMax = Vec2f(0.0f, 0.0f);

		bool operator==(const NodeChildrenClip& other) const = default;
		bool operator!=(const NodeChildrenClip& other) const = default;
	};
}