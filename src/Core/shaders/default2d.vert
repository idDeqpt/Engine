#version 450 core

layout (location = 0) in vec2 aPosition;
layout (location = 1) in vec2 aTexCoord;

layout(location = 0) out vec2 fTexCoord;

layout(std140, set = 0, binding = 0) uniform VertParams2D {
    mat3 uProjection;
    mat3 uView;
    mat3 uModel;
    uint uLayer;
};

void main()
{
	fTexCoord = aTexCoord;

	vec3 model_pos = uModel*vec3(aPosition, 1.0f);
	vec3 view_pos  = uView*model_pos;
	vec3 clip_pos  = uProjection*view_pos;
	float depth = (float(uLayer)/255.0f)*2.0f - 1.0f;

	gl_Position = vec4(clip_pos.xy, depth*clip_pos.z, clip_pos.z);
}