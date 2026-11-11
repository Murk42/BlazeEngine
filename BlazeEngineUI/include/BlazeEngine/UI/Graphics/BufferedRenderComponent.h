#pragma once

namespace Blaze::UI
{
	class BLAZE_API IBufferedRenderCompnent
	{
	public:
		virtual void UpdateRenderData(WriteStream& stream) = 0;
	};
}