#pragma once
#include "BlazeEngine/Common/Bitmap.h"
#include "BlazeEngine/Graphics/Core/Texture2D.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLEnums.h"

namespace Blaze::Graphics::OpenGL
{
	class Texture1D
	{
	public:
		Texture1D();
		Texture1D(const Texture1D&) = delete;
		Texture1D(Texture1D&&) noexcept;
		~Texture1D();

		void Create(uint size, BitmapColorFormat colorFormat, BitmapColorComponentType colorComponent);
		void Create(uint size, TextureInternalPixelFormat internalFormat, uint textureLevelCount = 1);

		void SetPixels(uint offset, BitmapView bm);
		void SetPixels(uint offset, BitmapView bm, uint textureLevel);

		Bitmap GetPixels() const;
		Bitmap GetPixels(uint offset, uint size) const;

		void AutoGenerateMipmaps();

		void SetFilteringOptions(TextureFiltering min, TextureFiltering mag, TextureFiltering mip = TextureFiltering::Nearest);
		void SetWrappingOptions(TextureWrapping xWrapping);
		void SetSwizzlingOptions(TextureSwizzle rSwizzle, TextureSwizzle gSwizzle, TextureSwizzle bSwizzle, TextureSwizzle aSwizzle);

		uint GetSize() const { return size; }
		inline unsigned GetHandle() const { return id; }

		Texture1D& operator=(const Texture1D&) = delete;
		Texture1D& operator=(Texture1D&&) noexcept;
	private:
		unsigned id;
		uint size;
	};
}
