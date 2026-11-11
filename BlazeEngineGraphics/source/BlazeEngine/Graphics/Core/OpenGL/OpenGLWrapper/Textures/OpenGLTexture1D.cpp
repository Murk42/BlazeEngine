#include "pch.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture1D.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLConversions.h"
#include <GL/glew.h>

namespace Blaze::Graphics::OpenGL
{
	Texture1D::Texture1D()
		: id(0), size(0)
	{
		glGenTextures(1, &id);

		//It is important to bind the texture to set it up as a GL_TEXTURE_1D, otherwise glTextureStorage2D wont work
		glBindTexture(GL_TEXTURE_1D, id);
	}
	Texture1D::Texture1D(Texture1D&& tex) noexcept
		: id(tex.id), size(tex.size)	
	{
		tex.id = 0;
	}
	Texture1D::~Texture1D()
	{
		if (id != 0)
			glDeleteTextures(1, &id);
	}

	void Texture1D::Create(uint size, BitmapColorFormat colorFormat, BitmapColorComponentType colorComponent)
	{
		TextureInternalPixelFormat internalFormat;
		if (!BlazeInternalTexturePixelFormat(colorFormat, colorComponent, internalFormat))
		{
			BLAZE_LOG_ERROR("Invalid TextureInternalPixelFormat enum value");
			return;
		}

		Create(size, internalFormat);
	}

	void Texture1D::Create(uint size, TextureInternalPixelFormat internalFormat, uint textureLevelCount)
	{
		GLenum internalPixelFormat;
		if (!OpenGLInternalPixelFormat(internalFormat, internalPixelFormat))
		{
			BLAZE_LOG_ERROR("Invalid TextureInternalPixelFormat enum value");
			return;
		}

		this->size = size;
		glTextureStorage1D(id, textureLevelCount, internalPixelFormat, size);
	}
	void Texture1D::SetPixels(uint offset, BitmapView bm)
	{
		SetPixels(offset, bm, 0);
	}
	void Texture1D::SetPixels(uint offset, BitmapView bm, uint textureLevel)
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
		glTextureSubImage1D(id, static_cast<GLint>(textureLevel), static_cast<GLint>(offset), static_cast<GLsizei>(bm.GetSize().x), format, type, bm.GetPixels());
	}
	Bitmap Texture1D::GetPixels() const
	{
		return GetPixels(0, size);
	}
	Bitmap Texture1D::GetPixels(uint offset, uint size) const
	{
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
			return { };
		}

		if (!BlazeColorFormat(internalFormat, colorFormat))
		{
			BLAZE_LOG_ERROR("Failed to convert internal texture pixel format to color format");
			return { };
		}

		if (!BlazeComponentType(_componentType, _bits, componentType))
		{
			BLAZE_LOG_ERROR("Failed to convert OpenGL color component type and size to Blaze component type");
			return { };
		}

		Bitmap bm;
		bm.Create(Vec2u(size, 1), colorFormat, componentType, nullptr);

		GLint _format;
		if (!OpenGLColorFormat(colorFormat, _format))
		{
			BLAZE_LOG_ERROR("Invalid BitmapColorFormat enum value");
			return { };
		}

		GLint _type;
		if (!OpenGLComponentType(componentType, _type))
		{
			BLAZE_LOG_ERROR("Invalid BitmapComponentColorType enum value");
			return { };
		}

		glPixelStorei(GL_PACK_ALIGNMENT, 1);
		glPixelStorei(GL_PACK_ROW_LENGTH, 0);
		glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
		glPixelStorei(GL_PACK_SKIP_ROWS, 0);
		glGetTextureSubImage(id, 0, static_cast<GLint>(offset), 0, 0, static_cast<GLsizei>(size), 1, 1, _format, _type, static_cast<GLsizei>(bm.GetPixelSize() * static_cast<uintMem>(size)), bm.GetPixels());
		return bm;
	}

	void Texture1D::AutoGenerateMipmaps()
	{
		glGenerateTextureMipmap(id);
	}
	void Texture1D::SetFilteringOptions(TextureFiltering min, TextureFiltering mag, TextureFiltering mip)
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

	void Texture1D::SetWrappingOptions(TextureWrapping xWrapping)
	{
		GLint _xWrap;
		if (!OpenGLTextureWrapping(xWrapping, _xWrap))
		{
			BLAZE_LOG_ERROR("Invalid TextureWrapping enum value");
			return;
		}

		glTextureParameteri(id, GL_TEXTURE_WRAP_S, _xWrap);
	}

	void Texture1D::SetSwizzlingOptions(TextureSwizzle rSwizzle, TextureSwizzle gSwizzle, TextureSwizzle bSwizzle, TextureSwizzle aSwizzle)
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


	Texture1D& Texture1D::operator=(Texture1D&& tex) noexcept
	{
		if (id != 0)
			glDeleteTextures(1, &id);
		id = tex.id;
		tex.id = 0;
		size = tex.size;
		return *this;
	}
}