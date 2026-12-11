#version 450 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in vec3 aTangent;
layout (location = 4) in mat4 aInstanceTransform;

layout (location = 0) out vec3 fFragPos;
layout (location = 1) out vec2 fTexCoord;
layout (location = 2) out mat3 fTBN;

layout(std140, set = 0, binding = 0) uniform VertParams3D {
	mat4 uProjection;
	mat4 uView;
	mat4 uModel;
};

void main()
{
	mat4 result_model = uModel*transpose(aInstanceTransform);
	fFragPos  = vec3(result_model*vec4(aPosition, 1.0f));
	fTexCoord = aTexCoord;

	mat3 normal_matrix = transpose(inverse(mat3(result_model)));
	vec3 N  = normalize(normal_matrix*aNormal);
	vec3 T = normalize(mat3(result_model)*aTangent);
	T = normalize(T - dot(T, N)*N);
	vec3 B = cross(N, T);

	fTBN = mat3(T, B, N);

	gl_Position = uProjection*uView*vec4(fFragPos, 1.0f);
}