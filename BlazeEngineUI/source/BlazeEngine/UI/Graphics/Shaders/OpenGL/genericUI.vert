#version 450 core

layout (location = 0) in vec4 fillColor;
layout (location = 1) in vec4 borderColor;
layout (location = 2) in ivec2 pos;
layout (location = 3) in uvec2 size;
layout (location = 4) in uvec2 uv1;
layout (location = 5) in uvec2 uv2;
layout (location = 6) in float rotation;
layout (location = 7) in uint cornerRadius;
layout (location = 8) in float colorBlendFactor;
layout (location = 9) in float alphaBlendFactor;
layout (location = 10) in uint borderThickness;
layout (location = 11) in float depth;
layout (location = 12) in uint textureIndex;
layout (location = 13) in ivec2 clipMin;
layout (location = 14) in ivec2 clipMax;
	    
layout(location = 0) uniform mat4 projection;
layout(location = 1) uniform sampler2D tex[8];

flat out vec4 frag_fillColor;
flat out vec4 frag_borderColor;
flat out float frag_cornerRadius;
flat out float frag_colorBlendFactor;
flat out float frag_alphaBlendFactor;
flat out float frag_borderThickness;
flat out uint frag_textureIndex;
flat out vec2 frag_size;
out vec2 frag_localPos;
out vec2 frag_uv;

vec2 rotate2D(vec2 position, float angle) {
    float s = sin(angle);
    float c = cos(angle);
    return vec2(
        position.x * c - position.y * s,
        position.x * s + position.y * c
    );
}

vec2 getTextureSize()
{
	switch(textureIndex)
	{
	case 0: return textureSize(tex[0], 0);
	case 1: return textureSize(tex[1], 0);
	case 2: return textureSize(tex[2], 0);
	case 3: return textureSize(tex[3], 0);
	case 4: return textureSize(tex[4], 0);
	case 5: return textureSize(tex[5], 0);
	case 6: return textureSize(tex[6], 0);
	case 7: return textureSize(tex[7], 0);
	}
}
void main() 
{
	ivec2 vertexOffset = ivec2(gl_VertexID / 2, gl_VertexID % 2);

	// Clip the quad to the clip rect. Both are axis aligned in the primitive's rotated frame so this is exact.
	// clamp() isn't used because its result is undefined when min > max. An empty clip results in a zero area quad
	vec2 clipLow = max(vec2(0.0), vec2(clipMin));
	vec2 clipHigh = max(clipLow, min(vec2(size), vec2(clipMax)));
	vec2 vertexLocalPos = mix(clipLow, clipHigh, vec2(vertexOffset));

	// Fraction of the unclipped quad covered at this vertex, used for the UVs
	vec2 t = vertexLocalPos / max(vec2(size), vec2(1.0));

	frag_fillColor = fillColor;
	frag_borderColor = borderColor;
	frag_cornerRadius = float(cornerRadius);
	frag_colorBlendFactor = colorBlendFactor;
	frag_alphaBlendFactor = alphaBlendFactor;
	frag_borderThickness = float(borderThickness);
	frag_textureIndex = textureIndex;
	frag_size = size;
	frag_localPos = vertexLocalPos;
	frag_uv = (vec2(uv1) + vec2(t.x, 1.0 - t.y) * (vec2(uv2) - vec2(uv1))) / getTextureSize();

	float rotationRadians = rotation * 3.1415f * 2.0f;
	vec2 vertexScreenPos = vec2(pos) + rotate2D(vertexLocalPos, rotationRadians );

	gl_Position = projection * vec4(vertexScreenPos, depth, 1.0f);
}