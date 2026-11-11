#pragma once
#include <atomic>
#include <typeinfo>
#include "BlazeEngine/Graphics/Core/RenderContext.h"

namespace Blaze::Graphics
{
	class GraphicsContext;

	using RendererTypeID = uint64;

#pragma warning(disable : 4250) //Disable "inherits via dominance" warning

	class BLAZE_API IRenderer
	{
	public:
		virtual ~IRenderer() { }

		virtual void StartRender(const RenderContext& context) = 0;
		virtual void EndRender() = 0;

		virtual RendererTypeID GetTypeID() const = 0;
		virtual GraphicsContext& GetGraphicsContext() const = 0;
	private:
		static std::atomic_uint64_t typeIDCounter;
	};
}