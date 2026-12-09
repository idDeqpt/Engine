#include <Engine/Graphics/3D/Mesh.hpp>

#include <Engine/Core/Node3D.hpp>
#include <Engine/Graphics/GL/Api.hpp>
#include <Engine/Graphics/GL/ArrayBuffer.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Graphics/RenderStates.hpp>
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/Graphics/Color.hpp>
#include <Engine/Graphics/PrimitiveType.hpp>
#include <Engine/Math/Vec.hpp>
#include <Engine/Math/Mat.hpp>

#include <memory>
#include <string>
#include <unordered_map>


namespace eng::gfx
{

namespace
{

struct VertexKey {
	unsigned int positionIndex;
	unsigned int textureCoordIndex;
	unsigned int normalIndex;

	friend bool operator==(const VertexKey& lhs, const VertexKey& rhs) noexcept {
		return (lhs.positionIndex     == rhs.positionIndex     &&
				lhs.textureCoordIndex == rhs.textureCoordIndex &&
				lhs.normalIndex       == rhs.normalIndex);
	}
};

struct VertexKeyHash
{
	size_t operator()(const VertexKey &key) const noexcept
	{
		std::size_t h1 = std::hash<unsigned int>{}(key.positionIndex);
		std::size_t h2 = std::hash<unsigned int>{}(key.textureCoordIndex);
		std::size_t h3 = std::hash<unsigned int>{}(key.normalIndex);
		return h1 ^ (h2 << 1) ^ (h3 >> 1);
	}
};

} //namespace


Mesh::Mesh():
	core::Node3D(),
	m_inited(false),
	m_has_tex_coords(false),
	m_array_buffer(gl::Api::getInstance()->createArrayBuffer())
{}


bool Mesh::loadData(MeshData data)
{
	if (!(data.unique_posisions && data.posisions_indexes && data.unique_posisions_count && data.vertices_indexes_count)) return m_inited = false;

	unsigned int  final_vertices_count = data.vertices_indexes_count;
	unsigned int  last_vertex          = 0;
	Mesh::Vertex* final_vertices       = new Mesh::Vertex[final_vertices_count];
	unsigned int* final_indexes        = new unsigned int[final_vertices_count];
	std::unordered_map<VertexKey, unsigned int, VertexKeyHash> unique_vertices;

	bool has_tex_coords = data.unique_tex_coords;
	bool has_normals    = data.unique_normals;
	bool has_tangents   = data.unique_tangents;

	for (unsigned int i = 0; i < final_vertices_count; i++)
	{
		unsigned int pos_id = data.posisions_indexes[i];
		unsigned int tex_id = has_tex_coords ? data.tex_coords_indexes[i] : 0;
		unsigned int nor_id = has_normals    ? data.normals_indexes[i]    : 0;
		unsigned int tan_id = has_tangents   ? data.tangents_indexes[i]   : 0;

		VertexKey key {pos_id, tex_id, nor_id};

		unsigned int vertex_index;
		auto iter = unique_vertices.find(key);
		if (iter != unique_vertices.end())
			vertex_index = iter->second;
		else
		{
			Mesh::Vertex vertex;
			vertex.position  = data.unique_posisions[pos_id];
			vertex.tex_coord = has_tex_coords ? data.unique_tex_coords[tex_id] : mth::Vec2(1, 1);
			vertex.normal    = has_normals    ? data.unique_normals[nor_id]    : mth::Vec3(0, 1, 0);
			vertex.tangent   = has_tangents   ? data.unique_tangents[nor_id]   : mth::Vec3(1, 0, 0);

			vertex_index                 = last_vertex++;
			final_vertices[vertex_index] = vertex;
			unique_vertices[key]         = vertex_index;
		}
		final_indexes[i] = vertex_index;
	}

	m_array_buffer->loadData(final_vertices, sizeof(Mesh::Vertex)*last_vertex, gl::ArrayBuffer::Usage::STATIC_DRAW);
	m_array_buffer->configureAttrib(0, 3, false, sizeof(Mesh::Vertex), offsetof(Mesh::Vertex, position));
	m_array_buffer->configureAttrib(1, 2, false, sizeof(Mesh::Vertex), offsetof(Mesh::Vertex, tex_coord));
	m_array_buffer->configureAttrib(2, 3, false, sizeof(Mesh::Vertex), offsetof(Mesh::Vertex, normal));
	m_array_buffer->configureAttrib(3, 3, false, sizeof(Mesh::Vertex), offsetof(Mesh::Vertex, tangent));

	m_array_buffer->configureInstanceAttrib(4, 1, 4, false, sizeof(mth::Mat4), 0);
	m_array_buffer->configureInstanceAttrib(5, 1, 4, false, sizeof(mth::Mat4), sizeof(mth::Mat4)/4);
	m_array_buffer->configureInstanceAttrib(6, 1, 4, false, sizeof(mth::Mat4), sizeof(mth::Mat4)/2);
	m_array_buffer->configureInstanceAttrib(7, 1, 4, false, sizeof(mth::Mat4), (sizeof(mth::Mat4)/4)*3);

	m_array_buffer->loadIndexes(final_indexes, final_vertices_count, gl::ArrayBuffer::Usage::STATIC_DRAW);

	delete[] final_vertices;
	delete[] final_indexes;

	m_has_tex_coords = has_tex_coords;
	return m_inited  = true;
}

void Mesh::loadInstances(mth::Mat4* transforms, unsigned int transforms_count)
{
	m_array_buffer->loadInstances(transforms, transforms_count);
}


void Mesh::setMaterial(const Material& new_material)
{
	m_material = new_material;
}


void Mesh::draw(RenderTarget* target, const RenderStates& states)
{
	if (!m_inited) return;

	states.shader->use();
	states.shader->setUniform("uVertParams3D.uModel", getGlobalTransform().getMatrix());

	gl::Api::getInstance()->setActiveTexture(0);
		m_material.albedo->bind();
		states.shader->setUniform("uAlbedoTex", static_cast<int>(0));

	gl::Api::getInstance()->setActiveTexture(1);
	bool use_normal_map = m_material.normal;
	states.shader->setUniform("uMaterialParams.uUseNormal", static_cast<unsigned int>(use_normal_map));
	if (use_normal_map)
	{
		m_material.normal->bind();
		states.shader->setUniform("uNormalTex", static_cast<int>(1));
	}

	gl::Api::getInstance()->setActiveTexture(2);
	bool use_metallic_map = m_material.metallic;
	states.shader->setUniform("uMaterialParams.uUseMetallic", static_cast<unsigned int>(use_metallic_map));
	if (use_metallic_map)
	{
		m_material.metallic->bind();
		states.shader->setUniform("uMetallicTex", static_cast<int>(2));
	}

	gl::Api::getInstance()->setActiveTexture(3);
	bool use_roughness_map = m_material.roughness;
	states.shader->setUniform("uMaterialParams.uUseRoughness", static_cast<unsigned int>(use_roughness_map));
	if (use_roughness_map)
	{
		m_material.roughness->bind();
		states.shader->setUniform("uRoughnessTex", static_cast<int>(3));
	}

	gl::Api::getInstance()->setActiveTexture(4);
	bool use_height_map = m_material.height;
	states.shader->setUniform("uMaterialParams.uUseHeight", static_cast<unsigned int>(use_height_map));
	if (use_height_map)
	{
		m_material.height->bind();
		states.shader->setUniform("uHeightTex", static_cast<int>(4));
	}

	gl::Api::getInstance()->setActiveTexture(5);
	bool use_ao_map = m_material.ao;
	states.shader->setUniform("uMaterialParams.uUseAo", static_cast<unsigned int>(use_ao_map));
	if (use_ao_map)
	{
		m_material.ao->bind();
		states.shader->setUniform("uAoTex", static_cast<int>(5));
	}

	gl::Api::getInstance()->setActiveTexture(6);
	bool use_emission_map = m_material.emission;
	states.shader->setUniform("uMaterialParams.uUseEmission", static_cast<unsigned int>(use_emission_map));
	if (use_emission_map)
	{
		m_material.emission->bind();
		states.shader->setUniform("uEmissionTex", static_cast<int>(6));
	}

	m_array_buffer->draw(PrimitiveType::TRIANGLES, 0, 0);
}

} //namespace eng::gfx