#pragma once
#include <BlazeEngine/Graphics/Core/GraphicsContext.h>

namespace Blaze::UI
{
	class RenderComponent;

	class BLAZE_API IGraphicsSystem
	{
	public:
		IGraphicsSystem() = default;
		virtual ~IGraphicsSystem() = default;
				
		virtual void Render(const Graphics::RenderContext& renderContext) = 0;

		virtual Graphics::GraphicsContext& GetGraphicsContext() const = 0;
	protected:
		virtual void ComponentAdded(RenderComponent& renderComponent) = 0;
		virtual void ComponentRemoved(RenderComponent& renderComponent) = 0;
		virtual void ComponentDirty(RenderComponent& renderComponent) = 0;

		static void*& GetComponentDataPointer(RenderComponent& renderComponent);
	private:

		friend class RenderComponent;
	};
}