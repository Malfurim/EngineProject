#include "WorldObject.h"

// --- ADDITIONAL INCLUDES ---
#ifdef _DEBUG
#include <Windows.h>
#endif

#include <d3d11.h>
#include <DirectXMath.h>
#include "Mesh.h"
#include "Material.h"
#include "Texture.h"
#include "Shader.h"
#include "ResourceManager.h"
#include "DirectXManager.h"
#include "Renderer.h"

// --- MACROS & DEFINES ---


// --- FORWARD DECLARATIONS ---


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC GLOBAL STATES & DATA								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
Mat4x4 WorldObject::ms_viewMatrix = DirectX::XMMatrixIdentity();
Mat4x4 WorldObject::ms_projectionMatrix = DirectX::XMMatrixIdentity();

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CONSTRUCTORS & DESTRUCTOR								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
WorldObject::WorldObject(Mesh* mesh, Material* material)
{
	m_worldMatrix = DirectX::XMMatrixIdentity();
	m_mesh = mesh;
	m_material = material;
}

WorldObject::~WorldObject()
{
	MATERIALRELEASE(m_material->GetName());
	MESHRELEASE(m_mesh->GetName());
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CORE FUNCTIONS											//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//bool WorldObject::Initialize()
//{
//	return true;
//}

void WorldObject::Update()
{
	if (IsInvalidated(UpdateFlag::UPDATE_POSITION))
	{
		float oneDegree = 0.0174532925f;
		float pitch = m_rotation.x * oneDegree;
		float yaw = m_rotation.y * oneDegree;
		float roll = m_rotation.z * oneDegree;
		Vec3 pivotPoint = m_mesh->GetPivotPoint();
		Mat4x4 offset = DirectX::XMMatrixTranslation(-pivotPoint.x, -pivotPoint.y, -pivotPoint.z);
		Mat4x4 offsetBack = DirectX::XMMatrixTranslation(pivotPoint.x, pivotPoint.y, pivotPoint.z);

		Mat4x4 scale = DirectX::XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);
		Mat4x4 rotation = DirectX::XMMatrixRotationRollPitchYaw(pitch, yaw, roll);
		Mat4x4 position = DirectX::XMMatrixTranslation(m_position.x, m_position.y, m_position.z);

		Mat4x4 worldMatrix = DirectX::XMMatrixMultiply(scale, offset);
		worldMatrix = DirectX::XMMatrixMultiply(worldMatrix, rotation);
		worldMatrix = DirectX::XMMatrixMultiply(worldMatrix, offsetBack);
		worldMatrix = DirectX::XMMatrixMultiply(worldMatrix, position);
		m_worldMatrix = worldMatrix;
		Validate(UpdateFlag::UPDATE_POSITION);
	}
}

void WorldObject::Render()
{
	if (!Visibility)
		return;

	RENDEROBJECTDATA(m_mesh, m_material->GetTexture(), m_material->GetShader(), m_worldMatrix);

	/*
	unsigned int stride = sizeof(SPDNTVertex);
	unsigned int offset = 0;

	ID3D11Buffer* vertexBuffer = m_mesh->GetMeshVertexBuffer();

	DXDEVICECONTEXT->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
	DXDEVICECONTEXT->IASetIndexBuffer(m_mesh->GetMeshIndexBuffer(), DXGI_FORMAT_R32_UINT, 0);
	DXDEVICECONTEXT->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	m_material->GetShader()->SetShaderParameters(m_material->GetTexture()->GetShaderResource());
	m_material->GetShader()->SetShaderParameters(m_worldMatrix, ms_viewMatrix, ms_projectionMatrix);
	m_material->GetShader()->SetShaderParameters({ 1.0f, -0.3f, 0.2f }, { 1.0f, 1.0f, 1.0f, 1.0f });
	m_material->GetShader()->Render(m_mesh->GetIndexCount());
	
	vertexBuffer = nullptr;
	*/
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PUBLIC VIRTUAL FUNCTIONS								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CLASS API												//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	GETTERS & SETTERS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC CLASS API										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
WorldObject* WorldObject::Create(Mesh* mesh, Material* material)
{
	if (mesh == nullptr || material == nullptr)
	{
		#ifdef _DEBUG
		MessageBox(NULL, L"Cannot create new WorldObject: Mesh or Material is nullptr", L"ERROR", MB_OK);
		#endif
		return nullptr;
	}

	return new WorldObject(mesh, material);
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PROTECTED VIRTUAL FUNCTIONS								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
bool WorldObject::IsMouseOver() const
{
	return false;
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PROTECTED FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PRIVATE FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

