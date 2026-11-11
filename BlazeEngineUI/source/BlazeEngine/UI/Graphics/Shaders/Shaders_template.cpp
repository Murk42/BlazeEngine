#include "Shaders.h"

namespace Blaze::ShaderSources
{
	static const char genericUI_frag_str[] = { $bytes "OpenGL/genericUI.frag"$, '\0' };
	const StringView genericUI_frag = StringView(genericUI_frag_str);
	static const char genericUI_vert_str[] = { $bytes "OpenGL/genericUI.vert"$, '\0' };
	const StringView genericUI_vert = StringView(genericUI_vert_str);
}