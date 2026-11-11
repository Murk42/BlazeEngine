#pragma once
#include "BlazeEngine/Common/Bitmap.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLEnums.h"
#include <GL/glew.h>

#include "BlazeEngine/Graphics/Core/Texture2D.h"

namespace Blaze::Graphics::OpenGL
{
	bool OpenGLInternalPixelFormat(TextureInternalPixelFormat value, GLenum& result);
	bool BlazeInternalTexturePixelFormat(GLenum value, TextureInternalPixelFormat& result);
	bool BlazeInternalTexturePixelFormat(BitmapColorFormat colorFormat, BitmapColorComponentType componentType, TextureInternalPixelFormat& result);

	bool OpenGLColorFormat(BitmapColorFormat value, GLint& result);
	bool BlazeColorFormat(GLint value, BitmapColorFormat& result);
	bool BlazeColorFormat(TextureInternalPixelFormat value, BitmapColorFormat& result);

	bool OpenGLComponentType(BitmapColorComponentType type, GLint& result);
	bool BlazeComponentType(GLenum type, GLenum bits, BitmapColorComponentType& result);

	bool OpenGLBufferInternalPixelFormat(TextureBufferInternalPixelFormat format, GLenum& result);

	bool OpenGLTextureMinSampling(TextureFiltering min, TextureFiltering mip, bool mipmaps, GLint& result);
	bool OpenGLTextureMagSampling(TextureFiltering sampling, GLint& result);
	bool OpenGLTextureWrapping(TextureWrapping wrapping, GLint& result);

	bool OpenGLIntegerVertexAttributeType(IntegerVertexAttributeType type, GLenum& result);
	bool OpenGLDoubleVertexAttributeType(DoubleVertexAttributeType value, GLenum& result);
	bool OpenGLFloatVertexAttributeType(FloatVertexAttributeType type, GLenum& result);
	bool OpenGLNormalizedVertexAttributeType(NormalizedVertexAttributeType value, GLenum& result);
	bool OpenGLPackedVertexAttributeType(PackedVertexAttributeType type, GLenum& result);
	bool OpenGLBGRAVertexAttributeType(BGRAVertexAttributeType type, GLenum& result);

	bool OpenGLFramebufferAttachment(FramebufferAttachment attachment, GLenum& result);
	bool BlazeFramebufferStatus(GLenum status, FramebufferStatus& result);

	bool OpenGLRenderWindowFramebufferBufferTargets(RenderWindowFramebufferBufferTargets value, GLenum& result);
	bool OpenGLRenderWindowFramebufferBufferTarget(RenderWindowFramebufferBufferTarget value, GLenum& result);

	bool OpenGLBufferMappingAccess(GraphicsBufferMapAccessFlags mapping, GLenum& result);	
	bool OpenGLBufferMappingType(GraphicsBufferMapType type, GLenum& result);
	bool OpenGLBufferMappingOptions(GraphicsBufferMapOptions options, GLenum& result);

	bool BlazeUniformType(GLenum value, UniformType& result);

	enum class GraphicsBufferUseType
	{
		Draw, Read, Copy
	};
	bool OpenGLMutableBufferUsage(GraphicsBufferUseFrequency frequency, GraphicsBufferUseType use, GLenum& result);
}
