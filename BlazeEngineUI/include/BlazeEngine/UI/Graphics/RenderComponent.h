#pragma once
#include "BlazeEngine/Core/Common/Color.h"
#include "BlazeEngine/Core/String/FixedString.h"
#include "BlazeEngine/UI/Core/Component.h"
#include "BlazeEngine/UI/Graphics/ImageView.h"

namespace Blaze::UI
{
	class IGraphicsSystem;

	struct RenderPrimitive
	{
		Vec2f offset = Vec2f();
		Vec2f size = Vec2f();

		ColorRGBAf fillColor;
		ColorRGBAf borderColor;
		Vec2f uv1;
		Vec2f uv2;
		float cornerRadius;

		float colorBlendFactor;
		float alphaBlendFactor;
		float borderThickness;

		//ImageView image;
		const Graphics::Texture2D* texture;
	};

	//struct RenderPrimitive
	//{
	//	Vec2f offset = Vec2f();
	//	Vec2f size = Vec2f();
	//
	//	ColorRGBAf fillColor;
	//	ColorRGBAf borderColor;
	//	float cornerRadius;
	//	float borderThickness;
	//
	//	ImageView image;
	//	Vec2f uv1;
	//	Vec2f uv2;
	//
	//	float colorBlendFactor;
	//	float alphaBlendFactor;
	//};

	class IRenderPrimitiveList
	{
	public:
		virtual ~IRenderPrimitiveList() = default;

		virtual void Add(const RenderPrimitive& primitive) = 0;
		virtual void Add(const ArrayView<RenderPrimitive>& primitives) = 0;
	};

	class BLAZE_API RenderComponent : public Component
	{
	public:
		explicit RenderComponent(Node& node);
		RenderComponent(const RenderComponent&) = delete;
		~RenderComponent() override;

		virtual StringView GetShaderName() const { return ""; }
		virtual void GetRenderPrimitives(IRenderPrimitiveList& renderPrimitiveList) = 0;

		void MarkDirty();

		/**
		* @brief Sets an additional clip for this component's primitives only, intersected with the node's clip rect. Same
		* space as NodeClipRect: the node's frame, relative to its final position, in final units. Doesn't affect the
		* node's children or hit testing. Unbounded by default.
		*/
		void SetClipRect(const NodeClipRect& newClipRect);
		const NodeClipRect& GetClipRect() const { return clipRect; }

		RenderComponent& operator=(const RenderComponent&) = delete;
	private:
		void* data;
		NodeClipRect clipRect = NodeClipRect::Unbounded();

		friend class IGraphicsSystem;
	};
}
