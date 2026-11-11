#include "pch.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2DArray.h"

#include <GL/glew.h>

#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLConversions.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2D.h"

namespace Blaze::Graphics::OpenGL
{
	Texture2DArray_OpenGL::Texture2DArray_OpenGL()
		: id(0), size(0, 0, 0)
	{
		glGenTextures(1, &id);

		//It is important to bind the texture to set it up as a GL_TEXTURE_2D, otherwise glTextureStorage2D wont work
		glBindTexture(GL_TEXTURE_2D_ARRAY, id);

		Texture2DArray_OpenGL::SetFilteringOptions(TextureFiltering::Nearest, TextureFiltering::Nearest, TextureFiltering::Nearest);
		Texture2DArray_OpenGL::SetWrappingOptions(TextureWrapping::ClampToEdge, TextureWrapping::ClampToEdge);
	}
	Texture2DArray_OpenGL::Texture2DArray_OpenGL(Texture2DArray_OpenGL&& other) noexcept
		: id(std::exchange(other.id, 0)), size(other.size)
	{
	}
	Texture2DArray_OpenGL::~Texture2DArray_OpenGL() noexcept
	{
		if (id != 0)
			glDeleteTextures(1, &id);
	}

	void Texture2DArray_OpenGL::Create(Vec3u size, BitmapColorFormat colorFormat, BitmapColorComponentType colorComponent)
	{
		TextureInternalPixelFormat internalFormat;
		if (!BlazeInternalTexturePixelFormat(colorFormat, colorComponent, internalFormat))
		{
			BLAZE_LOG_ERROR("Invalid TextureInternalPixelFormat enum value");
			return;
		}

		Create(size, internalFormat);
	}

	void Texture2DArray_OpenGL::Create(Vec3u size, TextureInternalPixelFormat internalFormat, uint textureLevelCount)
	{
		GLenum internalPixelFormat;
		if (!OpenGLInternalPixelFormat(internalFormat, internalPixelFormat))
		{
			BLAZE_LOG_ERROR("Invalid TextureInternalPixelFormat enum value");
			return;
		}

		this->size = size;

		glTextureStorage3D(id, textureLevelCount, internalPixelFormat, size.x, size.y, size.z);
	}

	void Texture2DArray_OpenGL::SetPixels(Vec3u dstOffset, const Texture2D& src, Vec2u srcOffset, Vec2u srcSize)
	{
		auto srcDerived = dynamic_cast<const Texture2D_OpenGL*>(&src);

		if (srcDerived == nullptr)
			return;

		glCopyImageSubData(
			srcDerived->GetHandle(),
			GL_TEXTURE_2D,
			0,
			static_cast<GLint>(srcOffset.x),
			static_cast<GLint>(srcOffset.y),
			0,
			id,
			GL_TEXTURE_2D_ARRAY,
			0,
			static_cast<GLint>(dstOffset.x),
			static_cast<GLint>(dstOffset.y),
			static_cast<GLint>(dstOffset.z),
			static_cast<GLsizei>(srcSize.x),
			static_cast<GLsizei>(srcSize.y),
			1
		);
	}

	void Texture2DArray_OpenGL::SetPixels(Vec3u dstOffset, const Texture2DArray& src, Vec3u srcOffset, Vec3u srcSize)
	{
		auto srcDerived = dynamic_cast<const Texture2DArray_OpenGL*>(&src);

		if (srcDerived == nullptr)
			return;

		glCopyImageSubData(
			srcDerived->id,
			GL_TEXTURE_2D_ARRAY,
			0,
			static_cast<GLint>(srcOffset.x),
			static_cast<GLint>(srcOffset.y),
			static_cast<GLint>(srcOffset.z),
			id,
			GL_TEXTURE_2D_ARRAY,
			0,
			static_cast<GLint>(dstOffset.x),
			static_cast<GLint>(dstOffset.y),
			static_cast<GLint>(dstOffset.z),
			static_cast<GLsizei>(srcSize.x),
			static_cast<GLsizei>(srcSize.y),
			static_cast<GLsizei>(srcSize.z)
		);
	}

	void Texture2DArray_OpenGL::SetPixels(Vec3u offset, BitmapView bm)
	{
		SetPixels(offset, bm, 0);
	}

	void Texture2DArray_OpenGL::SetPixels(Vec3u offset, BitmapView bm, uint textureLevel)
	{
		GLint format;
		if (!OpenGLColorFormat(bm.GetColorFormat(), format))
		{
			BLAZE_LOG_ERROR("Invalid BitmapColorFormats enum value");
			return;
		}
		GLint type;
		if (!OpenGLComponentType(bm.GetColorComponentType(), type))
		{
			BLAZE_LOG_ERROR("Invalid BitmapComponentColorType enum value");
			return;
		}

		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
		glTextureSubImage3D(id, textureLevel, offset.x, offset.y, offset.z, bm.GetSize().x, bm.GetSize().y, 1, format, type, bm.GetPixels());
	}

	void Texture2DArray_OpenGL::AutoGenerateMipmaps()
	{
		glGenerateTextureMipmap(id);
	}

	void Texture2DArray_OpenGL::SetFilteringOptions(TextureFiltering min, TextureFiltering mag, TextureFiltering mip)
	{
		GLint levels;
		glGetTextureParameteriv(id, GL_TEXTURE_IMMUTABLE_LEVELS, &levels);

		GLint _min;
		if (!OpenGLTextureMinSampling(min, mip, levels > 1, _min))
		{
			BLAZE_LOG_ERROR("Invalid TextureFiltering enum value");
			return;
		}
		GLint _mag;
		if (!OpenGLTextureMagSampling(mag, _mag))
		{
			BLAZE_LOG_ERROR("Invalid TextureFiltering enum value");
			return;
		}

		glTextureParameteri(id, GL_TEXTURE_MIN_FILTER, _min);
		glTextureParameteri(id, GL_TEXTURE_MAG_FILTER, _mag);
	}

	void Texture2DArray_OpenGL::SetWrappingOptions(TextureWrapping xWrapping, TextureWrapping yWrapping)
	{
		GLint _xWrap;
		if (!OpenGLTextureWrapping(xWrapping, _xWrap))
		{
			BLAZE_LOG_ERROR("Invalid TextureWrapping enum value");
			return;
		}
		GLint _yWrap;
		if (!OpenGLTextureWrapping(yWrapping, _yWrap))
		{
			BLAZE_LOG_ERROR("Invalid TextureWrapping enum value");
			return;
		}

		glTextureParameteri(id, GL_TEXTURE_WRAP_S, _xWrap);
		glTextureParameteri(id, GL_TEXTURE_WRAP_T, _yWrap);
	}

	void Texture2DArray_OpenGL::SetSwizzlingOptions(TextureSwizzle rSwizzle, TextureSwizzle gSwizzle, TextureSwizzle bSwizzle, TextureSwizzle aSwizzle)
	{
		auto set = [&](GLenum channel, TextureSwizzle value)
			{
				switch (value)
				{
				case TextureSwizzle::R: glTextureParameteri(id, channel, GL_RED); break;
				case TextureSwizzle::G: glTextureParameteri(id, channel, GL_GREEN); break;
				case TextureSwizzle::B: glTextureParameteri(id, channel, GL_BLUE); break;
				case TextureSwizzle::A: glTextureParameteri(id, channel, GL_ALPHA); break;
				case TextureSwizzle::One: glTextureParameteri(id, channel, GL_ONE); break;
				case TextureSwizzle::Zero: glTextureParameteri(id, channel, GL_ZERO); break;
				}
			};

		set(GL_TEXTURE_SWIZZLE_R, rSwizzle);
		set(GL_TEXTURE_SWIZZLE_G, gSwizzle);
		set(GL_TEXTURE_SWIZZLE_B, bSwizzle);
		set(GL_TEXTURE_SWIZZLE_A, aSwizzle);
	}

	Bitmap Texture2DArray_OpenGL::GetPixels(uint layer) const
	{
		return GetPixels(Vec3u(0, 0, layer), size.xy());
	}

	Bitmap Texture2DArray_OpenGL::GetPixels(Vec3u offset, Vec2u size) const
	{
		Bitmap bm;
		GLint _internalFormat = 0;
		GLint _componentType = 0;
		GLint _bits = 0;

		glGetTextureLevelParameteriv(id, 0, GL_TEXTURE_INTERNAL_FORMAT, &_internalFormat);
		glGetTextureLevelParameteriv(id, 0, GL_TEXTURE_RED_TYPE, &_componentType);
		glGetTextureLevelParameteriv(id, 0, GL_TEXTURE_RED_SIZE, &_bits);

		TextureInternalPixelFormat internalFormat;
		BitmapColorFormat colorFormat;
		BitmapColorComponentType componentType;

		if (!BlazeInternalTexturePixelFormat(_internalFormat, internalFormat))
		{
			BLAZE_LOG_ERROR("Unknown OpenGL internal texture pixel format");
			return bm;
		}

		if (!BlazeColorFormat(internalFormat, colorFormat))
		{
			BLAZE_LOG_ERROR("Failed to convert internal texture pixel format to color format");
			return bm;
		}

		if (!BlazeComponentType(_componentType, _bits, componentType))
		{
			BLAZE_LOG_ERROR("Failed to convert OpenGL color component type and size to Blaze component type");
			return bm;
		}

		bm.Create(size, colorFormat, componentType, nullptr);

		GLint _format;
		if (!OpenGLColorFormat(colorFormat, _format))
		{
			BLAZE_LOG_ERROR("Invalid BitmapColorFormat enum value");
			bm.Clear();
			return bm;
		}

		GLint _type;
		if (!OpenGLComponentType(componentType, _type))
		{
			BLAZE_LOG_ERROR("Invalid BitmapComponentColorType enum value");
			bm.Clear();
			return bm;
		}

		glPixelStorei(GL_PACK_ALIGNMENT, 1);
		glPixelStorei(GL_PACK_ROW_LENGTH, 0);
		glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
		glPixelStorei(GL_PACK_SKIP_ROWS, 0);
		glGetTextureSubImage(id, 0, static_cast<GLint>(offset.x), static_cast<GLint>(offset.y), static_cast<GLint>(offset.z), static_cast<GLsizei>(size.x), static_cast<GLsizei>(size.y), 1, _format, _type, bm.GetStride() * size.y, bm.GetPixels());
		return bm;
	}

	Vec3u Texture2DArray_OpenGL::GetSize() const
	{
		return size;
	}

	Texture2DArray_OpenGL& Texture2DArray_OpenGL::operator=(Texture2DArray_OpenGL&& other) noexcept
	{
		if (id != 0)
			glDeleteTextures(1, &id);
		id = other.id;
		other.id = 0;
		size = other.size;
		return *this;
	}
}
