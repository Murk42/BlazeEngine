 #pragma once
#include "BlazeEngine/Core/Common/Color.h"
#include "BlazeEngine/Runtime/IO/Window.h"
#include "BlazeEngine/Graphics/Core/GraphicsContext.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLEnums.h"

namespace Blaze::Graphics::OpenGL
{
	class Texture2DArray_OpenGL;
	class GraphicsBuffer;
	class Texture1D;
	class Texture2D_OpenGL;
	class VertexArray;
	class ShaderProgram;
	class Renderbuffer;
}

namespace Blaze::Graphics::OpenGL
{
	class RenderWindow_OpenGL;
	class FramebufferBase_OpenGL;

	enum class ProfileType
	{
		Core, Compatibility, ES
	};
	enum class ContextFlags
	{
		None = 0, Debug = 1, ForwardCompatible = 2, RobustAccess = 4, ResetIsolation = 8, Default = 16
	};
	ENUM_CLASS_BITWISE_OPERATIONS(ContextFlags)

	enum class ReleaseBehaviour
	{
		None, Flush
	};

	enum class WindowSwapInterval
	{
		None,
		VSync,
		AdaptiveVSync
	};

	struct GraphicsContextProperties_OpenGL
	{
		uint majorVersion = 4;
		uint minorVersion = 6;
		ProfileType profileType = ProfileType::Core;
		ContextFlags contextFlags = ContextFlags::None;// = ContextFlags::Debug | ContextFlags::RobustAccess | ContextFlags::ForwardCompatible | ContextFlags::ResetIsolation;
		ReleaseBehaviour releaseBehaviour = ReleaseBehaviour::Flush;

		uint minDepthBufferBitCount = 16;
		uint minStencilBufferBitCount = 0;
		uint minRedBitCount = 8;
		uint minGreenBitCount = 8;
		uint minBlueBitCount = 8;
		uint minAlphaBitCount = 8;

		bool acceleratedVisual = true;
		bool doubleBuffer = true;
		bool framebufferSRGBCapable = false;
		bool useSeparateInitWindow = false;
	};

	//Not moveable because external references to the object might be invalidated
	class BLAZE_API GraphicsContext_OpenGL : public GraphicsContext
	{
	public:
		GraphicsContext_OpenGL(RenderWindow_OpenGL& window, const GraphicsContextProperties_OpenGL& properties = { });
		~GraphicsContext_OpenGL() override;

		RenderWindow* GetRenderWindow() const override final;
		inline StringView GetImplementationName() const override final { return "OpenGL"; }

		Handle<Texture2D> CreateTexture() override;

		void MakeContextActive();

		inline void* GetSDLOpenGLContext() const { return SDLOpenGLContext; }

		void SelectTexture(const OpenGL::Texture1D*);
		void SelectTexture(const OpenGL::Texture2D_OpenGL*);
		void SelectTexture(const OpenGL::Texture2DArray_OpenGL*);
		void SelectVertexBuffer(const OpenGL::GraphicsBuffer* buffer);
		void SelectUniformBuffer(const OpenGL::GraphicsBuffer* buffer);
		void SelectVertexArray(const OpenGL::VertexArray* vertexArray);
		void SelectProgram(const OpenGL::ShaderProgram* program);
		void SelectFramebuffer(const FramebufferBase_OpenGL* framebuffer);
		void SelectDrawFramebuffer(const FramebufferBase_OpenGL* framebuffer);
		void SelectReadFramebuffer(const FramebufferBase_OpenGL* framebuffer);
		void SelectRenderbuffer(const OpenGL::Renderbuffer* renderbuffer);
		void SelectShaderStorageBufferToSlot(uint slotIndex, const OpenGL::GraphicsBuffer* buffer, uintMem offset, uintMem size);

		void SetActiveTextureSlot(uint slot);

		void BindUniformBuffer(const OpenGL::GraphicsBuffer& buffer, uint bindingPoint);
		void BindUniformBufferRange(const OpenGL::GraphicsBuffer& buffer, uint bindingPoint, uint offset, uint size);
		void SetShaderUniformBlockBindingPoint(const ShaderProgram& program, uintMem uniformBlockIndex, uint bindingPoint);

		void SelectImage(uint slot, const OpenGL::Texture2D_OpenGL& texture, uint level, OpenGL::ImageAccess access, OpenGL::ImageFormat format);
		void SelectImage(uint slot, const OpenGL::Texture1D& texture, uint level, OpenGL::ImageAccess access, OpenGL::ImageFormat format);

		void SetRenderArea(Vec2i pos, Vec2u size);
		void SetPatchSize(uint size);
		void SetPointSize(float size);
		void SetScissorRect(Vec2i pos, Vec2u size);

		//Returns false if AdaptiveVSync is requirested but it isn't supported, in which case VSync is used.
		//Otherwise returns true
		bool SetSwapInterval(WindowSwapInterval swapInterval);

		uint GetMaxBoundTextures();

		void SetPolygonMode(OpenGL::PolygonMode mode);

		void EnableProgramPointSize(bool enable);
		void EnableBlending(bool enable);
		void EnableFaceCulling(bool enable);
		void EnableDepthTest(bool enable);
		void EnableWritingToDepthBuffer(bool enable);
		void EnableStencilTest(bool enable);
		void EnableScissorTest(bool enable);
		void EnableSRGBFramebuffer(bool enable);

		void SetStencilOperation(OpenGL::ScreenBufferType bufferType, OpenGL::StencilOperationType bothFail, OpenGL::StencilOperationType depthFailStencilSucceed, OpenGL::StencilOperationType bothSucceed);
		void SetStencilFunction(OpenGL::ScreenBufferType bufferType, OpenGL::StencilComparison comparison, int reference, uint mask);

		void RenderIndexedPrimitives(OpenGL::PrimitiveType type, OpenGL::IndexType indexType, uintMem indexCount, uintMem indexBufferByteOffset);
		void RenderInstancedPrimitiveArray(OpenGL::PrimitiveType type, uintMem firstVertexIndex, uintMem vertexCount, uintMem firstInstanceIndex, uintMem instanceCount);
		void RenderPrimitiveArray(OpenGL::PrimitiveType type, uintMem firstVertexIndex, uintMem vertexCount);

		void BlitFramebuffer(FramebufferBase_OpenGL& writeFramebuffer, FramebufferBase_OpenGL& readFramebuffer, Vec2i dstP1, Vec2i dstP2, Vec2i srcP1, Vec2i srcP2, bool copyColor, bool copyDepth, bool copyStencil, TextureFiltering sampling);

		void DispatchCompute(uint x, uint y, uint z);

		void Flush();
		void MemoryBarrier();

		static bool IsExtensionSupported(StringView name);
	private:
		GraphicsContextProperties_OpenGL properties;

		RenderWindow_OpenGL* window;
		void* SDLOpenGLContext;

		Window::DestructionEvent::Subscription windowDestructionSubscription;

		void WindowDestroyed(const Window::DestructionEvent& event);
	};
}