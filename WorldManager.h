#pragma once

// --- INCLUDES ---
#include <vector>
#include <unordered_map>
#include <string>
#include "EngineMath.h"

// --- CONSTANTS ---
const std::wstring DEFAULT_CAMERA = L"default";

// --- MACROS & DEFINES ---
#define WORLD WorldManager::Instance()
#define WORLDUPDATE WorldManager::Instance()->Update()
#define WORLDRENDER WorldManager::Instance()->Render()
#define CAMERA WorldManager::Instance()->GetActiveCamera()

// --- FORWARD DECLARATIONS ---
class WorldObject;
class Mesh;
class Material;
class Camera;
class IControllable;

// --- ENUMS & STRUCTS ---
struct WorldObjectDesc
{
	Mesh* mesh{ nullptr };
	Material* material{ nullptr };
	Vec3 position{ 0.0f, 0.0f, 0.0f };
	Vec3 rotation{ 0.0f, 0.0f, 0.0f };
	Vec3 scale{ 1.0f, 1.0f, 1.0f };
	bool visibility{ true };
};

class WorldManager
{
// - INTERFACE -
public:
	// --- CONSTRUCTORS & DESTRUCTOR ---
	~WorldManager();

	// --- CORE FUNCTIONS ---
	// bool Initialize();
	void Update();
	void Render();

	// --- PUBLIC VIRTUAL FUNCTIONS ---


	// --- CLASS API ---
	WorldObject* CreateObject(const WorldObjectDesc& desc);
	bool DestroyObject(WorldObject* object);
	bool ContainsObject(WorldObject* object);
	Camera* CreateCamera(const std::wstring& name);
	Camera* CreateCamera(const std::wstring& name, const Vec3& position, const Vec3& rotation);
	bool DestroyCamera(const std::wstring& name);
	bool ContainsCamera(const std::wstring& name);

	// --- GETTERS & SETTERS ---
	Camera* GetActiveCamera() const { return m_activeCamera; }
	Camera* GetCamera(const std::wstring& name);
	void SetActiveCamera(const std::wstring& name);

	IControllable* GetControlledObject() const { return m_controlledObject; }
	void SetControlledObject(IControllable* object) { m_controlledObject = object; }

	// --- STATIC CLASS API ---
	static WorldManager* Instance();

protected:
	// --- CONSTRUCTORS ---


	// --- PROTECTED VIRTUAL FUNCTIONS ---


	// --- PROTECTED FUNCTIONS ---


private:
	// --- CONSTRUCTORS ---
	WorldManager();

	// --- PRIVATE FUNCTIONS ---
	

// - PROPERTIES -
public:
	// --- PUBLIC COMPONENT STATES ---


	// --- PUBLIC COMPONENT DATA ---


protected:
	// --- INTERNAL CONSTANTS ---


	// --- INTERNAL STRUCTS & ENUMS ---


	// --- INTERNAL COMPONENT STATES ---


	// --- INTERNAL COMPONENT DATA ---


private:
	// --- PRIVATE CONSTANTS ---


	// --- PRIVATE STRUCTS & ENUMS ---


	// --- PRIVATE COMPONENT STATES ---
	Camera* m_activeCamera{ nullptr };
	IControllable* m_controlledObject{ nullptr };

	// --- PRIVATE COMPONENT DATA ---
	std::vector<WorldObject*> m_worldObjects;
	std::unordered_map<std::wstring, Camera*> m_cameraMap;

	// --- STATIC GLOBAL STATES ---
	static WorldManager* ms_instance;
};