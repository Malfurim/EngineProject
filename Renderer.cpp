#include "Renderer.h"

// --- ADDITIONAL INCLUDES ---
#include <DirectXMath.h>
#include <algorithm>
#include <d3d11.h>
#include "WorldObject.h"
#include "DirectXManager.h"
#include "VertexStructs.h"
#include "Mesh.h"
#include "Texture.h"
#include "Shader.h"

// --- MACROS & DEFINES ---


// --- FORWARD DECLARATIONS ---


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC GLOBAL STATES & DATA								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
Renderer* Renderer::ms_instance = nullptr;

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CONSTRUCTORS & DESTRUCTOR								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
Renderer::Renderer()
{
}

Renderer::~Renderer()
{
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CORE FUNCTIONS											//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//bool Renderer::Initialize()
//{
//	return true;
//}

//void Renderer::Update()
//{
//
//}

void Renderer::Render()
{
	if (m_renderQueue.empty())
		return;

	size_t textureCount = m_textureSet.size();
	size_t meshCount = m_meshSet.size();

	bool sortByMeshFirst = (textureCount > (meshCount * 2));

	if (sortByMeshFirst)
	{
		// Shader -> Mesh -> Texture
		std::sort(m_renderQueue.begin(), m_renderQueue.end(), [](const RenderData& a, const RenderData& b){
			if (a.shader != b.shader) return a.shader < b.shader;
			if (a.mesh != b.mesh) return a.mesh < b.mesh;
			return a.texture < b.texture;
			});
	}
	else
	{
		// Shader -> Texture -> Mesh
		std::sort(m_renderQueue.begin(), m_renderQueue.end(), [](const RenderData& a, const RenderData& b) {
			if (a.shader != b.shader) return a.shader < b.shader;
			if (a.texture != b.texture) return a.texture < b.texture;
			return a.mesh < b.mesh;
			});
	}

	Mesh* currentMesh = nullptr;
	Texture* currentTexture = nullptr;

	for (const auto& object : m_renderQueue)
	{
		if (object.mesh == nullptr || object.texture == nullptr || object.shader == nullptr)
			continue;

		if (object.mesh != currentMesh)
		{
			unsigned int stride = sizeof(SPDNTVertex);
			unsigned int offset = 0;

			ID3D11Buffer* vertexBuffer = object.mesh->GetMeshVertexBuffer();

			DXDEVICECONTEXT->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
			DXDEVICECONTEXT->IASetIndexBuffer(object.mesh->GetMeshIndexBuffer(), DXGI_FORMAT_R32_UINT, 0);
			DXDEVICECONTEXT->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
			currentMesh = object.mesh;
		}

		if (object.texture != currentTexture)
		{
			object.shader->SetShaderParameters(object.texture->GetShaderResource());
			currentTexture = object.texture;
		}

		object.shader->SetShaderParameters(object.worldMatrix, m_viewMatrix, m_projectionMatrix);
		object.shader->SetShaderParameters({ 1.0f, -0.3f, 0.2f }, { 1.0f, 1.0f, 1.0f, 1.0f });
		object.shader->Render(object.mesh->GetIndexCount());
	}

	m_renderQueue.clear();
	m_meshSet.clear();
	m_textureSet.clear();
	m_shaderSet.clear();
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PUBLIC VIRTUAL FUNCTIONS								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CLASS API												//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
void Renderer::RenderObject(const RenderData& object)
{
	m_renderQueue.push_back(object);
	m_meshSet.insert(object.mesh);
	m_textureSet.insert(object.texture);
	m_shaderSet.insert(object.shader);
}

void Renderer::RenderObject(Mesh* mesh, Texture* texture, Shader* shader, const Mat4x4& worldMatrix)
{
	m_renderQueue.emplace_back(RenderData{ mesh, texture, shader, worldMatrix });
	m_meshSet.insert(mesh);
	m_textureSet.insert(texture);
	m_shaderSet.insert(shader);
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	GETTERS & SETTERS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC CLASS API										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
Renderer* Renderer::Instance()
{
	if (ms_instance == nullptr)
		ms_instance = new Renderer();
	return ms_instance;
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PROTECTED VIRTUAL FUNCTIONS								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PROTECTED FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PRIVATE FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

