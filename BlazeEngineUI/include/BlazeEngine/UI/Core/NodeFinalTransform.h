#pragma once
#include "BlazeEngine/Core/Math/Vector.h"

namespace Blaze::UI
{
	struct BLAZE_API NodeFinalTransform
	{
		Vec2f position;
		Vec2f size;
		float rotation = 0.0f;
		Vec2f right;

		inline Vec2f Right() const
		{
			return right;
		}
		inline Vec2f Up() const
		{
			return Vec2f(-right.y, right.x);
		}

		bool operator==(const NodeFinalTransform&) const = default;
		bool operator!=(const NodeFinalTransform&) const = default;
	};

	/*
		Axis aligned rectangle in a node's frame. Coordinates are relative to the node's final position, along the node's
		right and up vectors, in final (scaled) units. If min > max on any axis the rect is empty.
	*/
	struct BLAZE_API NodeClipRect
	{
		Vec2f min;
		Vec2f max;

		inline bool IsEmpty() const
		{
			return min.x >= max.x || min.y >= max.y;
		}
		inline bool Contains(Vec2f point) const
		{
			return point.x >= min.x && point.y >= min.y && point.x < max.x && point.y < max.y;
		}
		inline NodeClipRect Intersect(const NodeClipRect& other) const
		{
			return {
				.min = { min.x > other.min.x ? min.x : other.min.x, min.y > other.min.y ? min.y : other.min.y },
				.max = { max.x < other.max.x ? max.x : other.max.x, max.y < other.max.y ? max.y : other.max.y }
			};
		}

		/*
			Returns a rect that doesn't clip anything. The bounds are finite so that the rect can be transformed without
			producing infinities or NaNs.
		*/
		static constexpr NodeClipRect Unbounded()
		{
			return { .min = { -1e6f, -1e6f }, .max = { 1e6f, 1e6f } };
		}

		bool operator==(const NodeClipRect&) const = default;
		bool operator!=(const NodeClipRect&) const = default;
	};
}