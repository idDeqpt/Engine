#include <Engine/Graphics/GL/ShaderCompiler.hpp>

#include <Engine/Graphics/GL/Exception.hpp>

#include <vector>
#include <string>

#include <glslang/Public/ShaderLang.h>
#include <SPIRV/GlslangToSpv.h>


namespace eng::gfx::gl
{

namespace
{

EShLanguage convertShaderType(eng::gfx::gl::ShaderCompiler::ShaderType type)
{
	switch (type)
	{
		case eng::gfx::gl::ShaderCompiler::ShaderType::VERTEX:   return EShLangVertex;
		case eng::gfx::gl::ShaderCompiler::ShaderType::FRAGMENT: return EShLangFragment;
	}
}

const TBuiltInResource& getCustomResources()
{
	static const TBuiltInResource resources = [] {
		TBuiltInResource r{};
		r.maxLights = 32;
		r.maxClipPlanes = 6;
		r.maxTextureUnits = 32;
		r.maxTextureCoords = 32;
		r.maxVertexAttribs = 64;
		r.maxVertexUniformComponents = 4096;
		r.maxVaryingFloats = 64;
		r.maxVertexTextureImageUnits = 32;
		r.maxCombinedTextureImageUnits = 192;
		r.maxTextureImageUnits = 32;
		r.maxFragmentUniformComponents = 4096;
		r.maxDrawBuffers = 32;
		r.maxVertexUniformVectors = 128;
		r.maxVaryingVectors = 8;
		r.maxFragmentUniformVectors = 16;
		r.maxVertexOutputVectors = 16;
		r.maxFragmentInputVectors = 15;
		r.minProgramTexelOffset = -8;
		r.maxProgramTexelOffset = 7;
		r.maxClipDistances = 8;
		r.maxComputeWorkGroupCountX = 65535;
		r.maxComputeWorkGroupCountY = 65535;
		r.maxComputeWorkGroupCountZ = 65535;
		r.maxComputeWorkGroupSizeX = 1024;
		r.maxComputeWorkGroupSizeY = 1024;
		r.maxComputeWorkGroupSizeZ = 64;
		r.maxComputeUniformComponents = 1024;
		r.maxComputeTextureImageUnits = 16;
		r.maxComputeImageUniforms = 8;
		r.maxComputeAtomicCounters = 8;
		r.maxComputeAtomicCounterBuffers = 1;
		r.maxVaryingComponents = 60;
		r.maxVertexOutputComponents = 64;
		r.maxGeometryInputComponents = 64;
		r.maxGeometryOutputComponents = 128;
		r.maxFragmentInputComponents = 128;
		r.maxImageUnits = 192;
		r.maxCombinedImageUnitsAndFragmentOutputs = 8;
		r.maxCombinedShaderOutputResources = 16;
		r.maxFragmentImageUniforms = 8;
		r.maxCombinedImageUniforms = 192;
		r.maxGeometryTextureImageUnits = 16;
		r.maxGeometryOutputVertices = 256;
		r.maxGeometryTotalOutputComponents = 1024;
		r.maxGeometryUniformComponents = 1024;
		r.maxGeometryVaryingComponents = 64;
		r.maxTessControlInputComponents = 128;
		r.maxTessControlOutputComponents = 128;
		r.maxTessControlTextureImageUnits = 16;
		r.maxTessControlUniformComponents = 1024;
		r.maxTessControlTotalOutputComponents = 4096;
		r.maxTessEvaluationInputComponents = 128;
		r.maxTessEvaluationOutputComponents = 128;
		r.maxTessEvaluationTextureImageUnits = 16;
		r.maxTessEvaluationUniformComponents = 1024;
		r.maxTessPatchComponents = 120;
		r.maxPatchVertices = 32;
		r.maxTessGenLevel = 64;
		r.maxViewports = 16;
		r.maxFragmentAtomicCounters = 8;
		r.maxCombinedAtomicCounters = 8;
		r.maxAtomicCounterBindings = 1;
		r.maxFragmentAtomicCounterBuffers = 1;
		r.maxCombinedAtomicCounterBuffers = 1;
		r.maxAtomicCounterBufferSize = 16384;
		r.maxTransformFeedbackBuffers = 4;
		r.maxTransformFeedbackInterleavedComponents = 64;
		r.maxCullDistances = 8;
		r.maxCombinedClipAndCullDistances = 8;
		r.maxSamples = 4;

		r.limits.nonInductiveForLoops = true;
		r.limits.whileLoops = true;
		r.limits.doWhileLoops = true;
		r.limits.generalUniformIndexing = true;
		r.limits.generalAttributeMatrixVectorIndexing = true;
		r.limits.generalVaryingIndexing = true;
		r.limits.generalSamplerIndexing = true;
		r.limits.generalVariableIndexing = true;
		r.limits.generalConstantMatrixVectorIndexing = true;
		return r;
	}();
	return resources;
}

} //namespace


ShaderCompiler::ShaderCompiler()
{
	if (!s_instancies_count++)
		glslang::InitializeProcess();
}

ShaderCompiler::~ShaderCompiler()
{
	if (!--s_instancies_count)
		glslang::FinalizeProcess();
}


void ShaderCompiler::compileSpirV(ShaderType type, const char* glsl_450_buffer)
{
	clear();
	glslang::TShader shader(convertShaderType(type));
	shader.setStrings(&glsl_450_buffer, 1);

	shader.setEnvInput(glslang::EShSourceGlsl, convertShaderType(type), glslang::EShClientVulkan, 450);
	shader.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_0);
	shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_0);

	EShMessages messages = static_cast<EShMessages>(EShMsgSpvRules | EShMsgVulkanRules);
	if (!shader.parse(&getCustomResources(), 450, false, messages))
		throw ShaderCompilerError(shader.getInfoLog());

	glslang::TProgram program;
	program.addShader(&shader);

	if (!program.link(messages))
		throw ShaderCompilerError(program.getInfoLog());

	glslang::SpvOptions spvOptions;
	spvOptions.generateDebugInfo = false;
	spvOptions.stripDebugInfo    = false;
	spvOptions.disableOptimizer  = true;
	spvOptions.validate          = false;

	glslang::GlslangToSpv(*program.getIntermediate(convertShaderType(type)), m_spirv_source, &spvOptions);
}

} //namespace eng::gfx::gl