#pragma once
#include <BlazeEngine/Graphics/Core/RendererRegistry.h>
#include <BlazeEngine/UI/Graphics/RenderComponent.h>

namespace Blaze::UI
{
    class Screen;

    class IScreenGraphicsCache
    {
    public:
        struct RenderGroup
        {
            uintMem renderItemCount;
        };
        struct RenderItem
        {
            RenderComponent& renderComponent;
        };
 
        IScreenGraphicsCache() = default;
        virtual ~IScreenGraphicsCache() = default;

        virtual void MarkDirty() = 0;

        virtual void Order(ArrayView<UI::Node&> nodes) = 0;
        
        virtual ArrayView<RenderGroup> GetRenderGroups() const = 0;
        virtual ArrayView<RenderItem> GetRenderQueue() const = 0;
    };
}
