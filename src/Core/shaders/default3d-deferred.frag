#version 450 core

layout (location = 0) in vec3 fFragPos;
layout (location = 1) in vec2 fTexCoord;
layout (location = 2) in mat3 fTBN;

layout (location = 0) out vec4 oPosition;
layout (location = 1) out vec4 oNormal;
layout (location = 2) out vec4 oAlbedo;
layout (location = 3) out vec4 oMetRogHeiAo;
layout (location = 4) out vec4 oEmission;

layout(set = 0, binding = 1) uniform sampler2D uAlbedoTex;
layout(set = 0, binding = 2) uniform sampler2D uNormalTex;
layout(set = 0, binding = 3) uniform sampler2D uMetallicTex;
layout(set = 0, binding = 4) uniform sampler2D uRoughnessTex;
layout(set = 0, binding = 5) uniform sampler2D uHeightTex;
layout(set = 0, binding = 6) uniform sampler2D uAoTex;
layout(set = 0, binding = 7) uniform sampler2D uEmissionTex;

layout(std140, set = 0, binding = 8) uniform MaterialParams {
    uint uUseNormal;
    uint uUseMetallic;
    uint uUseRoughness;
    uint uUseHeight;
    uint uUseAo;
    uint uUseEmission;
};

void main()
{
	oPosition = vec4(fFragPos, 1.0f);

	vec3 normal = (uUseNormal != 0u)
		? (fTBN*(texture(uNormalTex, fTexCoord).rgb*2.0f - 1.0f))
		: fTBN[2];
	oNormal = vec4(normalize(normal), 1.0f);

	oAlbedo = vec4(texture(uAlbedoTex, fTexCoord).rgb, 1.0f);

	oMetRogHeiAo = vec4(
		(uUseMetallic  != 0u) ? texture(uMetallicTex,  fTexCoord).r : 0.0,
		(uUseRoughness != 0u) ? texture(uRoughnessTex, fTexCoord).r : 0.5,
		(uUseHeight    != 0u) ? texture(uHeightTex,    fTexCoord).r : 0.0,
		(uUseAo        != 0u) ? texture(uAoTex,        fTexCoord).r : 1.0
	);

	oEmission = (uUseEmission != 0u)
		? vec4(texture(uEmissionTex, fTexCoord).rgb, 1.0)
		: vec4(vec3(0.0), 1.0);
}