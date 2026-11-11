#version 450 core

flat in vec4 frag_fillColor;
flat in vec4 frag_borderColor;
flat in float frag_cornerRadius;
flat in float frag_colorBlendFactor;
flat in float frag_alphaBlendFactor;
flat in float frag_borderThickness;
flat in uint frag_textureIndex;
flat in vec2 frag_size;
in vec2 frag_localPos;
in vec2 frag_uv;

//layout(location = 1) uniform sampler2DArray textureArray;
layout(location = 1) uniform sampler2D tex[8];

out vec4 out_color;

/*
	Returns a signed distance field. 0 being on the border, positive outside the box, and negative inside.
	The `bounds` parameter represents the half-width and half-hight of the box
*/
float sdfRoundedBox(vec2 point, vec2 bounds, float radius)
{
    vec2 d = abs(point) - bounds + radius;
    return min(max(d.x, d.y), 0.0) + length(max(d, 0.0)) - radius;
}

vec4 sampleTexture()
{
	switch(frag_textureIndex)
	{
	case 0: return texture(tex[0], frag_uv);
	case 1: return texture(tex[1], frag_uv);
	case 2: return texture(tex[2], frag_uv);
	case 3: return texture(tex[3], frag_uv);
	case 4: return texture(tex[4], frag_uv);
	case 5: return texture(tex[5], frag_uv);
	case 6: return texture(tex[6], frag_uv);
	case 7: return texture(tex[7], frag_uv);
	}
}

void main()
{
	vec2 halfSize = frag_size / 2.0f;
	float dist = sdfRoundedBox(frag_localPos - halfSize, halfSize, frag_cornerRadius);
	float borderThickness = (frag_borderThickness > 0.0 && frag_borderThickness < 1.0) ? 1.0 : frag_borderThickness;
	float outerFactor = clamp(dist + 0.5, 0.0, 1.0);

	vec4 color;

	if (borderThickness == 0.0) 
    {
        color = mix(vec4(frag_fillColor.rgb, 1.0), vec4(frag_fillColor.rgb, 0.0), outerFactor);
    } 
    else 
    {
        // Vectorized blending to eliminate divergent branching
        // Equivalent to StepLerp(dist, -bw - 1.5, -bw, ...)
        float innerFactor = clamp((dist + borderThickness + 1.5) / 1.5, 0.0, 1.0);
        
        vec4 colorInner = mix(vec4(frag_fillColor.rgb, 1.0), vec4(frag_borderColor.rgb, 1.0), innerFactor);
        vec4 colorOuter = mix(vec4(frag_borderColor.rgb, 1.0), vec4(frag_borderColor.rgb, 0.0), outerFactor);
        
        // Use step() to pick between inner and outer without an if/else branch
        float isOuter = step(-borderThickness * 0.5, dist);
        color = mix(colorInner, colorOuter, isOuter);
    }

	if (frag_colorBlendFactor != 1.0f || frag_alphaBlendFactor != 1.0f)
	{
        //vec4 texColor = texture(textureArray, vec3(frag_uv, frag_textureIndex));
        vec4 texColor = sampleTexture();
    
        // Blend the RGB values as normal
        vec3 finalRgb = mix(texColor.rgb, color.rgb, frag_colorBlendFactor);
    
        // Blend the alpha of the texture with the solid fill alpha (e.g. 1.0)
        float finalAlpha = mix(texColor.a, frag_fillColor.a, frag_alphaBlendFactor);
    
        // MULTIPLY by color.a (the SDF mask) to preserve the rounded corners!
        color = vec4(finalRgb, finalAlpha * color.a);		
	}
    else 
        color.a *= frag_fillColor.a;

	out_color = color;
}