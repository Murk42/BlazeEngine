#pragma once
#include "BlazeEngine/Common/Bitmap.h"
#include "BlazeEngine/Graphics/Core/Texture2DArray.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLEnums.h"

namespace Blaze::Graphics::OpenGL
{
	class Texture2DArray_OpenGL : public Texture2DArray
	{
	public:
		Texture2DArray_OpenGL();
		Texture2DArray_OpenGL(const Texture2DArray_OpenGL&) = delete;
		Texture2DArray_OpenGL(Texture2DArray_OpenGL&&) noexcept;
		~Texture2DArray_OpenGL() noexcept override;

		void Create(Vec3u size, BitmapColorFormat colorFormat, BitmapColorComponentType colorComponent) override;
		void Create(Vec3u size, TextureInternalPixelFormat internalFormat, uint textureLevelCount = 1);

		void SetPixels(Vec3u dstOffset, const Texture2D& src, Vec2u srcOffset, Vec2u srcSize) override;
		void SetPixels(Vec3u dstOffset, const Texture2DArray& src, Vec3u srcOffset, Vec3u srcSize) override;

		void SetPixels(Vec3u offset, BitmapView bm) override;
		void SetPixels(Vec3u offset, BitmapView bm, uint textureLevel);

		void AutoGenerateMipmaps();

		void SetFilteringOptions(TextureFiltering min, TextureFiltering mag, TextureFiltering mip = TextureFiltering::Nearest);
		void SetWrappingOptions(TextureWrapping xWrapping, TextureWrapping yWrapping);
		void SetSwizzlingOptions(TextureSwizzle rSwizzle, TextureSwizzle gSwizzle, TextureSwizzle bSwizzle, TextureSwizzle aSwizzle);

		Bitmap GetPixels(uint layer) const override;
		Bitmap GetPixels(Vec3u offset, Vec2u size) const override;

		Vec3u GetSize() const;

		inline unsigned GetHandle() const { return id; }

		Texture2DArray_OpenGL& operator=(const Texture2DArray_OpenGL&) = delete;
		Texture2DArray_OpenGL& operator=(Texture2DArray_OpenGL&&) noexcept;
	private:
		unsigned id;
		Vec3u size;
	};
}