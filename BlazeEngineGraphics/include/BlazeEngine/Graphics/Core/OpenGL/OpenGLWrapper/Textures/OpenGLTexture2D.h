#pragma once
#include "BlazeEngine/Common/Bitmap.h"
#include "BlazeEngine/Graphics/Core/Texture2D.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLEnums.h"

namespace Blaze::Graphics::OpenGL
{
	class Texture2D_OpenGL : public Texture2D
	{
	public:
		Texture2D_OpenGL();
		Texture2D_OpenGL(const Texture2D_OpenGL&) = delete;
		Texture2D_OpenGL(Texture2D_OpenGL&&) noexcept;
		explicit Texture2D_OpenGL(uint id);
		explicit Texture2D_OpenGL(const Path& path);
		Texture2D_OpenGL(const Path& path, TextureInternalPixelFormat internalFormat);
		~Texture2D_OpenGL() noexcept override;

		void Load(const Path& path) override;
		void Load(const Path& path, TextureInternalPixelFormat internalFormat);

		void Create(Vec2u size, BitmapColorFormat colorFormat, BitmapColorComponentType colorComponent) override;
		void Create(Vec2u size, TextureInternalPixelFormat internalFormat, uint textureLevelCount = 1);

		void SetPixels(Vec2u dstOffset, Texture2D& src, Vec2u srcOffset, Vec2u srcSize) override;

		void SetPixels(Vec2u offset, BitmapView bm) override;
		void SetPixels(Vec2u offset, BitmapView bm, uint textureLevel);

		Bitmap GetPixels() const override;
		Bitmap GetPixels(Vec2u offset, Vec2u size) const override;

		void AutoGenerateMipmaps();

		void SetFilteringOptions(TextureFiltering min, TextureFiltering mag, TextureFiltering mip = TextureFiltering::Nearest) override;
		void SetWrappingOptions(TextureWrapping xWrapping, TextureWrapping yWrapping) override;
		void SetSwizzlingOptions(TextureSwizzle rSwizzle, TextureSwizzle gSwizzle, TextureSwizzle bSwizzle, TextureSwizzle aSwizzle) override;

		Vec2u GetSize() const override { return size; }
		inline unsigned GetHandle() const { return id; }

		Texture2D_OpenGL& operator=(const Texture2D_OpenGL&) = delete;
		Texture2D_OpenGL& operator=(Texture2D_OpenGL&&) noexcept;
	private:
		unsigned id;
		Vec2u size;
	};
}