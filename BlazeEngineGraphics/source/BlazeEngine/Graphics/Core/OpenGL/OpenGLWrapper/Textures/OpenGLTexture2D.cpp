#include "pch.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2D.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLConversions.h"
#include <GL/glew.h>

namespace Blaze::Graphics::OpenGL
{
	namespace
	{
		void CalculateAlignmentAndStride(uint width, uintMem byteStride, uint pixelSize, uint& align, uint& pixelStride)
		{
			uintMem byteWidth = (uintMem)width * pixelSize;

			if (byteWidth == byteStride)
			{
				align = 1;
			}
			else
			{
				if (byteStride % 8 == 0)
				{
					align = 8;
				}
				if (byteStride % 4 == 0)
				{
					align = 4;
				}
				else if (byteStride % 2 == 0)
				{
					align = 2;
				}
				else
					align = 1;
			}

			pixelStride = (uint)byteStride / pixelSize;
		}
	}

	Texture2D_OpenGL::Texture2D_OpenGL()
		: id(0), size(0)
	{
		glGenTextures(1, &id);

		//It is important to bind the texture to set it up as a GL_TEXTURE_2D, otherwise glTextureStorage2D wont work
		glBindTexture(GL_TEXTURE_2D, id);

		Texture2D_OpenGL::SetFilteringOptions(TextureFiltering::Nearest, TextureFiltering::Nearest, TextureFiltering::Nearest);
		Texture2D_OpenGL::SetWrappingOptions(TextureWrapping::ClampToEdge, TextureWrapping::ClampToEdge);
	}
	Texture2D_OpenGL::Texture2D_OpenGL(Texture2D_OpenGL&& tex) noexcept
		: id(tex.id), size(tex.size)
	{
		tex.id = 0;
		tex.size = Vec2u();
	}

	Texture2D_OpenGL::Texture2D_OpenGL(uint id)
		: id(id), size(0, 0)
	{
		if (id == 0)
			return;

		GLint width, height;
		glGetTextureLevelParameteriv(id, 0, GL_TEXTURE_WIDTH, &width);
		glGetTextureLevelParameteriv(id, 0, GL_TEXTURE_HEIGHT, &height);

		size.x = static_cast<uint>(width);
		size.y = static_cast<uint>(height);
	}

	Texture2D_OpenGL::Texture2D_OpenGL(const Path& path)
		: Texture2D_OpenGL()
	{
		Load(path);
	}
	Texture2D_OpenGL::Texture2D_OpenGL(const Path& path, TextureInternalPixelFormat internalFormat)
		: Texture2D_OpenGL()
	{
		Load(path, internalFormat);
	}
	Texture2D_OpenGL::~Texture2D_OpenGL() noexcept
	{
		if (id != 0)
			glDeleteTextures(1, &id);
	}
	void Texture2D_OpenGL::Load(const Path& path)
	{
		Bitmap bm;
		bm.Load(path);
		Create(bm.GetSize(), bm.GetColorFormat(), bm.GetColorComponentType());
		SetPixels(Vec2u(0, 0), bm);
	}
	void Texture2D_OpenGL::Load(const Path& path, TextureInternalPixelFormat internalFormat)
	{
		Bitmap bm;
		bm.Load(std::move(path));
		Create(bm.GetSize(), internalFormat);
		SetPixels(Vec2u(0, 0), bm);
	}
	void Texture2D_OpenGL::Create(Vec2u size, BitmapColorFormat colorFormat, BitmapColorComponentType colorComponent)
	{
		TextureInternalPixelFormat internalFormat;
		if (!BlazeInternalTexturePixelFormat(colorFormat, colorComponent, internalFormat))
		{
			BLAZE_LOG_ERROR("Invalid TextureInternalPixelFormat enum value");
			return;
		}

		Create(size, internalFormat);
	}
	void Texture2D_OpenGL::Create(Vec2u size, TextureInternalPixelFormat internalFormat, uint textureLevelCount)
	{
		GLenum internalPixelFormat;
		if (!OpenGLInternalPixelFormat(internalFormat, internalPixelFormat))
		{
			BLAZE_LOG_ERROR("Invalid TextureInternalPixelFormat enum value");
			return;
		}

		this->size = size;

		glTextureStorage2D(id, textureLevelCount, internalPixelFormat, size.x, size.y);
	}
	void Texture2D_OpenGL::SetPixels(Vec2u dstOffset, Texture2D& src, Vec2u srcOffset, Vec2u srcSize)
	{
		auto srcDerived = dynamic_cast<Texture2D_OpenGL*>(&src);

		if (srcDerived == nullptr)
			return;

		glCopyImageSubData(
			srcDerived->id,
			GL_TEXTURE_2D,
			0,
			static_cast<GLint>(srcOffset.x),
			static_cast<GLint>(srcOffset.y),
			0,
			id,
			GL_TEXTURE_2D,
			0,
			static_cast<GLint>(dstOffset.x),
			static_cast<GLint>(dstOffset.y),
			0,
			static_cast<GLsizei>(srcSize.x),
			static_cast<GLsizei>(srcSize.y),
			1
		);
	}
	void Texture2D_OpenGL::SetPixels(Vec2u offset, BitmapView bm)
	{
		SetPixels(offset, bm, 0);
	}
	void Texture2D_OpenGL::SetPixels(Vec2u offset, BitmapView bm, uint textureLevel)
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
		glTextureSubImage2D(id, textureLevel, offset.x, offset.y, bm.GetSize().x, bm.GetSize().y, format, type, bm.GetPixels());
	}
	Bitmap Texture2D_OpenGL::GetPixels() const
	{
		return GetPixels(Vec2u(0, 0), size);
	}
	Bitmap Texture2D_OpenGL::GetPixels(Vec2u offset, Vec2u size) const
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
		bm.Create(size, colorFormat, componentType, nullptr);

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
		glGetTextureSubImage(id, 0, static_cast<GLint>(offset.x), static_cast<GLint>(offset.y), 0, static_cast<GLsizei>(size.x), static_cast<GLsizei>(size.y), 1, _format, _type, bm.GetStride() * size.y, bm.GetPixels());
		return bm;
	}
	void Texture2D_OpenGL::AutoGenerateMipmaps()
	{
		glGenerateTextureMipmap(id);
	}
	void Texture2D_OpenGL::SetFilteringOptions(TextureFiltering min, TextureFiltering mag, TextureFiltering mip)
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
	void Texture2D_OpenGL::SetWrappingOptions(TextureWrapping xWrapping, TextureWrapping yWrapping)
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
	void Texture2D_OpenGL::SetSwizzlingOptions(TextureSwizzle rSwizzle, TextureSwizzle gSwizzle, TextureSwizzle bSwizzle, TextureSwizzle aSwizzle)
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
	Texture2D_OpenGL& Texture2D_OpenGL::operator=(Texture2D_OpenGL&& other) noexcept
	{
		if (id != 0)
			glDeleteTextures(1, &id);
		id = other.id;
		other.id = 0;
		size = other.size;
		return *this;
	}
}