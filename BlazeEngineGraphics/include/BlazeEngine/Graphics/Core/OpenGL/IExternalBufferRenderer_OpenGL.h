#pragma once
#include "BlazeEngine/Graphics/Core/IRenderer.h"
#include "OpenGLWrapper/OpenGLGraphicsBuffer.h"

namespace Blaze::Graphics::OpenGL
{
	class BLAZE_API IExternalBufferRenderer_OpenGL : public virtual IRenderer
	{
	public:
		virtual void Render(const GraphicsBuffer& buffer) = 0;
	};
}
