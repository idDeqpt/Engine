#version 330 core

in vec2 fTexCoord;

out vec4 oColor;

uniform bool uUseTexture;
uniform bool uTextureFlipX;
uniform bool uTextureFlipY;
uniform sampler2D uTexture;
uniform vec4 uColor;

void main()
{
	if (uUseTexture)
	{
		vec2 tex_coords = vec2(
			uTextureFlipX ? (1.0f - fTexCoord.x) : fTexCoord.x,
			uTextureFlipY ? (1.0f - fTexCoord.y) : fTexCoord.y
		);
		oColor = texture(uTexture, tex_coords)*uColor;
	}
	else
		oColor = uColor;
}