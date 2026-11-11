#include "pch.h"
#include <BlazeEngine/UI/Text/TextStyle.h>

namespace Blaze::UI
{
    TextStyle TextStyle::Scale(float scale) const
    {
        TextStyle out = *this;
        out.fontHeight = static_cast<uint32>(fontHeight * scale);
        out.baselineOffset *= scale;
        return out;
    }
}