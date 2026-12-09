#version 450 core

struct DirectionalLight
{
	vec3 direction;
	vec3 color;
};

layout (location = 0) in vec2 fTexCoord;

layout (location = 0) out vec4 oColor;

layout(set = 0, binding = 1) uniform sampler2D uPosition;
layout(set = 0, binding = 2) uniform sampler2D uNormal;
layout(set = 0, binding = 3) uniform sampler2D uAlbedo;
layout(set = 0, binding = 4) uniform sampler2D uMetRogHeiAo;
layout(set = 0, binding = 5) uniform sampler2D uEmission;

layout(std140, set = 0, binding = 6) uniform LightParams {

	vec3 uViewPos;
	uint uUseDirectionalLight;
	DirectionalLight uDirectionalLight;
};

void main()
{
	vec2 tex_coord = fTexCoord;

	vec4 pos_tex = texture(uPosition, tex_coord);
	if (pos_tex.a < 0.5) discard;

	vec3 position = pos_tex.rgb;
	vec3 normal   = texture(uNormal, tex_coord).rgb;
	vec3 albedo   = texture(uAlbedo, tex_coord).rgb;

	vec3 color = albedo;

	if (uUseDirectionalLight == 0u)
	{
		oColor = vec4(color, 1.0f);
		return;
	}

	DirectionalLight light = uDirectionalLight;
	vec3 toViewDir  = normalize(uViewPos - position);
	vec3 toLightDir = normalize(-light.direction);

	vec3 ambient = color*light.color;

	float diff = max(dot(normal, toLightDir), 0.0f);
	vec3 diffuse = diff*color*light.color;

	oColor = vec4(ambient*0.2 + diffuse, 1.0f);
}