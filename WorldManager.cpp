#include "WorldManager.h"

// --- ADDITIONAL INCLUDES ---
#include "WorldObject.h"
#include "Camera.h"
#include "IControllable.h"
#include "Deleters.h"

// --- MACROS & DEFINES ---


// --- FORWARD DECLARATIONS ---


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC GLOBAL STATES & DATA								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
WorldManager* WorldManager::ms_instance = nullptr;

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CONSTRUCTORS & DESTRUCTOR								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
WorldManager::WorldManager()
{
	m_activeCamera = CreateCamera(DEFAULT_CAMERA);
	m_controlledObject = m_activeCamera;
}

WorldManager::~WorldManager()
{
	SAFE_DELETE_VECTOR(m_worldObjects);
	SAFE_DELETE_MAP(m_cameraMap);
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CORE FUNCTIONS											//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//bool WorldManager::Initialize()
//{
//	return true;
//}

void WorldManager::Update()
{
	for (auto* obj : m_worldObjects)
	{
		obj->Update();
	}
}

void WorldManager::Render()
{
	for (auto* obj : m_worldObjects)
	{
		obj->Render();
	}
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PUBLIC VIRTUAL FUNCTIONS								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CLASS API												//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
WorldObject* WorldManager::CreateObject(const WorldObjectDesc& desc)
{
	WorldObject* object = WorldObject::Create(desc.mesh, desc.material);
	if (object != nullptr)
	{
		object->SetPosition(desc.position);
		object->SetRotation(desc.rotation);
		object->SetScale(desc.scale);
		object->Visibility = desc.visibility;
		m_worldObjects.push_back(object);
	}
	return object;
}

bool WorldManager::DestroyObject(WorldObject* object)
{
	auto it = std::find(m_worldObjects.begin(), m_worldObjects.end(), object);
	if (it != m_worldObjects.end())
	{
		WorldObject* object = *it;
		m_worldObjects.erase(it);
		delete object;
		return true;
	}
	return false;
}

bool WorldManager::ContainsObject(WorldObject* object)
{
	for (auto* obj : m_worldObjects)
	{
		if (obj == object)
			return true;
	}
	return false;
}

Camera* WorldManager::CreateCamera(const std::wstring& name)
{
	if (ContainsCamera(name))
		return m_cameraMap[name];

	Camera* camera = new Camera();
	m_cameraMap[name] = camera;
	return camera;
}

Camera* WorldManager::CreateCamera(const std::wstring& name, const Vec3& position, const Vec3& rotation)
{
	if (ContainsCamera(name))
		return m_cameraMap[name];

	Camera* camera = new Camera(position, rotation);
	m_cameraMap[name] = camera;
	return camera;
}

bool WorldManager::DestroyCamera(const std::wstring& name)
{
	if (name == DEFAULT_CAMERA)
		return false;

	auto resource = m_cameraMap.find(name);
	if (resource != m_cameraMap.end())
	{
		if (m_activeCamera == resource->second)
		{
			m_activeCamera = m_cameraMap[DEFAULT_CAMERA];
		}
		delete resource->second;
		m_cameraMap.erase(name);
		return true;
	}
	return false;
}

bool WorldManager::ContainsCamera(const std::wstring& name)
{
	auto resource = m_cameraMap.find(name);
	if (resource != m_cameraMap.end())
	{
		return true;
	}
	return false;
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	GETTERS & SETTERS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
Camera* WorldManager::GetCamera(const std::wstring& name)
{
	auto resource = m_cameraMap.find(name);
	if (resource != m_cameraMap.end())
	{
		return resource->second;
	}
	return nullptr;
}

void WorldManager::SetActiveCamera(const std::wstring& name)
{
	if (name.empty())
	{
		m_activeCamera = m_cameraMap[DEFAULT_CAMERA];
		return;
	}

	auto resource = m_cameraMap.find(name);
	if (resource != m_cameraMap.end())
	{
		m_activeCamera = resource->second;
	}
	else
	{
		m_activeCamera = m_cameraMap[DEFAULT_CAMERA];
	}
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC CLASS API										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
WorldManager* WorldManager::Instance()
{
	if (ms_instance == nullptr)
		ms_instance = new WorldManager();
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

