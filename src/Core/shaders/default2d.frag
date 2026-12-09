#version 450 core

layout (location = 0) in vec2 fTexCoord;

layout (location = 0) out vec4 oColor;

layout(set = 0, binding = 1) uniform sampler2D uTexture;

layout(std140, set = 0, binding = 2) uniform FragParams2D {
	vec4 uColor;
	uint uUseTexture;
	uint uTextureFlipX;
	uint uTextureFlipY;
};

void main()
{
	if (uUseTexture != 0u)
	{
		vec2 tex_coords = vec2(
			(uTextureFlipX != 0u) ? (1.0f - fTexCoord.x) : fTexCoord.x,
			(uTextureFlipY != 0u) ? (1.0f - fTexCoord.y) : fTexCoord.y
		);
		oColor = texture(uTexture, tex_coords)*uColor;
	}
	else
		oColor = uColor;
}