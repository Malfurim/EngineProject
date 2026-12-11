#pragma once

// --- INCLUDES ---
#include <vector>
#include <unordered_set>
#include "EngineMath.h"

// --- CONSTANTS ---


// --- MACROS & DEFINES ---
#define RENDERER Renderer::Instance()
#define RENDEROBJECT(t) Renderer::Instance()->RenderObject(t)
#define RENDEROBJECTDATA(m, t, s, w) Renderer::Instance()->RenderObject(m, t, s, w)
#define SETVIEWRENDER(t) Renderer::Instance()->SetViewMatrix(t)
#define SETPROJECTIONRENDER(t) Renderer::Instance()->SetProjectionMatrix(t)

// --- FORWARD DECLARATIONS ---
class WorldObject;
class Mesh;
class Texture;
class Shader;

// --- ENUMS & STRUCTS ---
struct RenderData
{
	Mesh* mesh{ nullptr };
	Texture* texture{ nullptr };
	Shader* shader{ nullptr };
	Mat4x4 worldMatrix{};
};

class Renderer
{
// - INTERFACE -
public:
	// --- CONSTRUCTORS & DESTRUCTOR ---
	Renderer();
	~Renderer();

	// --- CORE FUNCTIONS ---
	// bool Initialize();
	// void Update();
	void Render();

	// --- PUBLIC VIRTUAL FUNCTIONS ---


	// --- CLASS API ---
	void RenderObject(const RenderData& object);
	void RenderObject(Mesh* mesh, Texture* texture, Shader* shader, const Mat4x4& worldMatrix);

	// --- GETTERS & SETTERS ---
	void SetViewMatrix(const Mat4x4& viewMatrix) { m_viewMatrix = viewMatrix; }
	void SetProjectionMatrix(const Mat4x4& projectionMatrix) { m_projectionMatrix = projectionMatrix; }

	// --- STATIC CLASS API ---
	static Renderer* Instance();

protected:
	// --- CONSTRUCTORS ---


	// --- PROTECTED VIRTUAL FUNCTIONS ---


	// --- PROTECTED FUNCTIONS ---


private:
	// --- CONSTRUCTORS ---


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


	// --- PRIVATE COMPONENT DATA ---
	std::vector<RenderData> m_renderQueue;
	std::unordered_set<Mesh*> m_meshSet;
	std::unordered_set<Texture*> m_textureSet;
	std::unordered_set<Shader*> m_shaderSet;
	Mat4x4 m_viewMatrix;
	Mat4x4 m_projectionMatrix;

	// --- STATIC GLOBAL STATES ---
	static Renderer* ms_instance;
};