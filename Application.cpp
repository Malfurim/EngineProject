#include "Application.h"

// --- ADDITIONAL INCLUDES ---
#include <DirectXMath.h>
#include "Settings.h"
#include "Window.h"
#include "DirectXManager.h"
#include "ResourceManager.h"
#include "TimerManager.h"
#include "InputManager.h"
#include "Camera.h"
#include "UserInterface.h"
#include "DebugWindow.h"

#include "UIPanel.h"
#include "UIImage.h"
#include "UIText.h"
#include "UIButton.h"
#include "UIWindow.h"

#include "WorldManager.h"
#include "WorldObject.h"
#include "Renderer.h"

#include "Deleters.h"
#include "Utils.h"

#include <iomanip>

// --- MACROS & DEFINES ---
#define STR(str) std::to_wstring(str)
#define STRC(str) std::to_wstring(str).c_str()

// --- FORWARD DECLARATIONS ---
using namespace DirectX;

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC GLOBAL STATES & DATA								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
Application* Application::m_instance = nullptr;

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CONSTRUCTORS & DESTRUCTOR								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
Application::Application()
{
}

Application::~Application()
{
	m_renderMatrix = {};
}

Application::Application(const Application& app)
{
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CORE FUNCTIONS											//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
bool Application::Initialize()
{
	CAMERA->SetPosition(CAMERA_START_POSITION_X, CAMERA_START_POSITION_Y, CAMERA_START_POSITION_Z);
	CAMERA->SetRotation(CAMERA_START_ROTATION_X, CAMERA_START_ROTATION_Y, CAMERA_START_ROTATION_Z);
	CAMERA->SetMoveSpeed(10.0f);
	CAMERA->SetRotationSpeed(20.0f);

	float fieldOfView = 3.141592654f / 4.0f;
	float screenAspect = (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT;
	m_renderMatrix = {
		XMMatrixIdentity(),																				// World Matrix
		XMMatrixPerspectiveFovLH(fieldOfView, screenAspect, SCREEN_NEAR, SCREEN_DEPTH),					// Projection Matrix
		XMMatrixOrthographicLH((float)SCREEN_WIDTH, (float)SCREEN_HEIGHT, SCREEN_NEAR, SCREEN_DEPTH)	// Ortho Matrix
	};

	RESOURCE->LoadUIShaders();
	RESOURCE->LoadWorldShaders();

	WorldObject::SetProjectionMatrix(m_renderMatrix.projectionMatrix);
	SETPROJECTIONRENDER(m_renderMatrix.projectionMatrix);
	//m_testObject = WorldObject::Create(MESH(L"cubeNew"), MATERIAL(L"test"));
	WorldObjectDesc desc;
	desc.mesh = MESH(L"cubeNew");
	desc.material = MATERIAL(L"test");
	WORLD->CreateObject(desc);
	desc.position = { 1.0f, 0.0f, 0.0f };
	WORLD->CreateObject(desc);
	desc.position = { 2.0f, 0.0f, 0.0f };
	WORLD->CreateObject(desc);
	desc.position = { 1.0f, 1.0f, 0.0f };
	WORLD->CreateObject(desc);

	desc.position = { 0.0f, 2.0f, 2.0f };
	m_testObject = WORLD->CreateObject(desc);

	UIWindow* w1 = new UIWindow({ 1192, 8 }, { 400, 225 }, L"Main Test Panel", true, WindowCloseButton::CLOSEBUTTON_NONE, WINDOWSTYLE(L"default"), WindowDrag::DRAG_FULL);
	UIADD(w1);

	w1 = nullptr;

	UIADD2(DEBUG, WindowType::WINDOW_FORCEDFRONT);
	DEBUG->SetGridSize(3, 1);

	RegisterDefaultActions();

	return true;
}

void Application::Run()
{
	MSG msg;
	ZeroMemory(&msg, sizeof(MSG));

	ShowWindow(WINDOWHWND, SW_SHOW);
	SetForegroundWindow(WINDOWHWND);
	SetFocus(WINDOWHWND);

	double updateUIDelta = 0.0;
	double update3DDelta = 0.0;
	double renderDelta = 0.0;
	double secondDelta = 0.0;
	int fps = 0;
	int ups = 0;
	int upsUI = 0;
	int ups3D = 0;

	// Update loop
	while (msg.message != WM_QUIT)
	{
		INPUTUPDATE();
		CALCDELTATIME();

		updateUIDelta += DELTA;
		update3DDelta += DELTA;
		renderDelta += DELTA;
		secondDelta += DELTA;

		while (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		if (msg.message != WM_QUIT)
		{
			// To quit application (in future replaced by menu button ingame)
			if (ISKEYPRESSED(VK_ESCAPE))
				PostQuitMessage(0);

			UpdateInput();
			ups++;

			if (updateUIDelta >= (REFRESHRATE / 4.0))
			{
				UpdateUI();
				INP->ResetMouseDeltaUI();
				TIMER->ResetTimeUI();
				upsUI++;
				updateUIDelta -= (REFRESHRATE / 4.0);
			}

			if (update3DDelta >= REFRESHRATE)
			{
				Update3D();
				INP->ResetMouseDeltaWorld();
				TIMER->ResetTimeWorld();
				ups3D++;
				update3DDelta -= REFRESHRATE;
			}

			if (renderDelta >= REFRESHRATE)
			{
				Render();
				fps++;
				renderDelta -= REFRESHRATE;
			}

			if (secondDelta >= 1.0)
			{
				m_fps = fps;
				m_ups = ups;

				DEBUG->SetText(1, 0, L"");
				DEBUG->AddText(1, 0, L"--- Debug ---");
				DEBUG->AddText(1, 0, L"\nFPS: " + STR(m_fps));
				DEBUG->AddText(1, 0, L"\nUI: " + STR(upsUI));
				DEBUG->AddText(1, 0, L"\n3D: " + STR(ups3D));
				DEBUG->AddText(1, 0, L"\nUPS: " + STR(m_ups));

				fps = 0;
				ups = 0;
				upsUI = 0;
				ups3D = 0;
				secondDelta -= 1.0;
			}

			
		}
	}
}

void Application::Shutdown()
{
	if (m_instance)
	{
		delete m_instance;
		m_instance = nullptr;
	}

	//delete ENTITY;
	delete INP;
	delete TIMER;
	delete WORLD;
	delete UI;
	delete RESOURCE;
	delete DXMANAGER;
	delete WINDOW;
}

void Application::UpdateInput()
{
	if (ISMOUSEPRESSED(MouseButton::MOUSE_BUTTON_LEFT))
	{
		UI->MouseEvent(MouseButton::MOUSE_BUTTON_LEFT, InputEventType::INPUT_EVENT_CLICK);
	}

	if (ISMOUSERELEASED(MouseButton::MOUSE_BUTTON_LEFT))
	{
		UI->MouseEvent(MouseButton::MOUSE_BUTTON_LEFT, InputEventType::INPUT_EVENT_RELEASE);
	}

	if (ISMOUSEPRESSED(MouseButton::MOUSE_BUTTON_RIGHT))
	{
		UI->MouseEvent(MouseButton::MOUSE_BUTTON_RIGHT, InputEventType::INPUT_EVENT_CLICK);
	}

	if (ISMOUSERELEASED(MouseButton::MOUSE_BUTTON_RIGHT))
	{
		UI->MouseEvent(MouseButton::MOUSE_BUTTON_RIGHT, InputEventType::INPUT_EVENT_RELEASE);
	}

	RESOURCEUPDATE;
}

void Application::UpdateUI()
{
	std::wstring text = L"delta: " + ToWStringWithPrecision(DELTA, 8) + L"s\n" +
		L"Mouse: X " + ToWStringWithPrecision(MOUSEPOSITION.x, 0) + L", Y " + ToWStringWithPrecision(MOUSEPOSITION.y, 0) + L"\n" +
		L"Camera Position:\n" +
		L"X " + ToWStringWithPrecision(CAMERA->GetPosition().x, 3) + L", Y " + ToWStringWithPrecision(CAMERA->GetPosition().y, 3) + L", Z " + ToWStringWithPrecision(CAMERA->GetPosition().z, 3) + L"\n" +
		L"Camera Rotation:\n" +
		L"X " + ToWStringWithPrecision(CAMERA->GetRotation().x, 3) + L", Y " + ToWStringWithPrecision(CAMERA->GetRotation().y, 3) + L", Z " + ToWStringWithPrecision(CAMERA->GetRotation().z, 3) + L"\n" +
		L"InputState: " + std::to_wstring(static_cast<unsigned int>(INP->GetInputState())).c_str();

	DEBUG->SetText(0, 0, text);

	UI->Update();

	std::wstring resourceText = L"--- STATIC RESOURCES ---\n";
	for (auto& resource : RESOURCE->GetStaticTextureMap())
	{
		resourceText += L"Tex - " + resource.first + L"\n";
	}
	for (auto& resource : RESOURCE->GetStaticMeshMap())
	{
		resourceText += L"Mesh - " + resource.first + L"\n";
	}
	for (auto& resource : RESOURCE->GetStaticAnimatedMeshMap())
	{
		resourceText += L"AMesh - " + resource.first + L"\n";
	}
	for (auto& resource : RESOURCE->GetStaticMaterialMap())
	{
		resourceText += L"Mat - " + resource.first + L"\n";
	}
	resourceText += L"\n--- DYNAMIC RESOURCES ---\n";
	for (auto& resource : RESOURCE->GetDynamicTextureMap())
	{
		resourceText += L"Tex - " + resource.first + L" (Ref: " + std::to_wstring(resource.second.referenceCount) +
			L", Time: " + ToWStringWithPrecision(resource.second.timeSinceUnused, 1) + L"s)\n";
	}
	for (auto& resource : RESOURCE->GetDynamicMeshMap())
	{
		resourceText += L"Mesh - " + resource.first + L" (Ref: " + std::to_wstring(resource.second.referenceCount) +
			L", Time: " + ToWStringWithPrecision(resource.second.timeSinceUnused, 1) + L"s)\n";
	}
	for (auto& resource : RESOURCE->GetDynamicAnimatedMeshMap())
	{
		resourceText += L"AMesh - " + resource.first + L" (Ref: " + std::to_wstring(resource.second.referenceCount) +
			L", Time: " + ToWStringWithPrecision(resource.second.timeSinceUnused, 1) + L"s)\n";
	}
	for (auto& resource : RESOURCE->GetDynamicMaterialMap())
	{
		resourceText += L"Mat - " + resource.first + L" (Ref: " + std::to_wstring(resource.second.referenceCount) +
			L", Time: " + ToWStringWithPrecision(resource.second.timeSinceUnused, 1) + L"s)\n";
	}
	resourceText += L"\n--- UNUSED RESOURCES ---\n";
	for (auto& resource : RESOURCE->GetUnusedTexturesVector())
	{
		resourceText += L"Tex - " + resource + L"\n";
	}
	for (auto& resource : RESOURCE->GetUnusedMeshVector())
	{
		resourceText += L"Mesh - " + resource + L"\n";
	}
	for (auto& resource : RESOURCE->GetUnusedAnimatedMeshVector())
	{
		resourceText += L"AMesh - " + resource + L"\n";
	}
	for (auto& resource : RESOURCE->GetUnusedMaterialVector())
	{
		resourceText += L"Mat - " + resource + L"\n";
	}
	resourceText += L"\n--- LOADED FONTS ---\n";
	for (auto& font : RESOURCE->GetFontMap())
	{
		resourceText += L"- " + font.first + L"\n";
	}
	resourceText += L"\n--- LOADED SHADERS ---\n";
	for (auto& font : RESOURCE->GetShaderMap())
	{
		resourceText += L"- " + font.first + L"\n";
	}
	DEBUG->SetText(2, 0, resourceText);
}

void Application::Update3D()
{
	static float speed = 2.5f;
	static float rotSpeed = 45.0f;
	static float direction = 1;
	Vec3 pos = m_testObject->GetPosition();
	Vec3 rot = m_testObject->GetRotation();
	if (pos.x > 5.0f)
		direction = -1;
	else if (pos.x < -5.0f)
		direction = 1;
	
	m_testObject->SetPosition(pos.x + (DELTAWORLD * speed * direction), pos.y, pos.z);
	m_testObject->SetRotation(rot.x + (DELTAWORLD * rotSpeed), rot.y + (DELTAWORLD * (rotSpeed * 0.5f)), rot.z);

	WORLDUPDATE;
	CAMERA->Update();
	WorldObject::SetViewMatrix(CAMERA->GetViewMatrix());
	SETVIEWRENDER(CAMERA->GetViewMatrix());
}

void Application::Render()
{
	DXMANAGER->BeginScene(0.6875f, 0.765625f, 0.8671875f, 1.0f);

	/*
	DXMATRIX viewMatrix = m_camera->GetViewMatrix();
	DXMATRIX worldMatrix;
	DXMATRIX projectionMatrix;
	DXMATRIX orthoMatrix;
	DXMATRIX translateMatrix;

	worldMatrix = m_renderMatrix.worldMatrix;
	projectionMatrix = m_renderMatrix.projectionMatrix;
	orthoMatrix = m_renderMatrix.orthoMatrix;
	*/
	/*
	for (int i = 0; i < 256; i++)
	{
		translateMatrix = DXMATRIXTranslation((i % 16), 0, ((i / 16) % 16));
		worldMatrix = DXMATRIXMultiply(DXMATRIXIdentity(), translateMatrix);
		ENTITY->GetEntity(0)->Render(DXDEVICECONTEXT, worldMatrix, viewMatrix, projectionMatrix);
	}
	*/

	WORLDRENDER;
	RENDERER->Render();

	DXMANAGER->EnableZBuffer(false);
	DXMANAGER->EnableBlendState(true);
	/*
	translateMatrix = XMMatrixTranslation(0, 0, 1);
	viewMatrix = XMMatrixMultiply(XMMatrixIdentity(), XMMatrixTranslation(0.0f, 0.0f, 1.0f));
	worldMatrix = XMMatrixIdentity();
	*/

	UI->Render();
	

	DXMANAGER->EnableBlendState(false);
	DXMANAGER->EnableZBuffer(true);



	DXMANAGER->EndScene();
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	VIRTUAL FUNCTIONS										//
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
Application* Application::Instance()
{
	if (m_instance == nullptr)
		m_instance = new Application();
	return m_instance;
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	VIRTUAL FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PROTECTED FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PRIVATE FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
void Application::RegisterDefaultActions()
{
	INP->AddAction(L"MoveForward", 'W', Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->MoveForward(DELTA);
		});

	INP->AddAction(L"MoveBackward", 'S', Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->MoveBackward(DELTA);
		});

	INP->AddAction(L"MoveLeft", 'A', Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->MoveLeft(DELTA);
		});

	INP->AddAction(L"MoveRight", 'D', Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->MoveRight(DELTA);
		});

	INP->AddAction(L"MoveUp", VK_SPACE, Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->MoveUp(DELTA);
		});

	INP->AddAction(L"MoveDown", 'C', Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->MoveDown(DELTA);
		});

	INP->AddAction(L"Rotate", (unsigned int)MouseButton::MOUSE_BUTTON_RIGHT, Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			if ((MOUSEDELTAWORLD.x != 0.0f || MOUSEDELTAWORLD.y != 0.0f) && !UI->IsWindowHover())
			{
				target->Rotate(1.0f, { MOUSEDELTAWORLD.y * MOUSE_SENSITIVITY_Y, MOUSEDELTAWORLD.x * MOUSE_SENSITIVITY_X, 0.0f });
				INP->ResetMouseDeltaWorld();
			}
		});

	INP->AddAction(L"RotateUp", 'I', Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->Rotate(DELTA, { -4.0f, 0.0f, 0.0f });
		});

	INP->AddAction(L"RotateDown", 'K', Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->Rotate(DELTA, { 4.0f, 0.0f, 0.0f });
		});

	INP->AddAction(L"RotateLeft", 'J', Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->Rotate(DELTA, { 0.0f, -4.0f, 0.0f });
		});

	INP->AddAction(L"RotateRight", 'L', Trigger::TRIGGER_HOLD, InputState::INPUT_STATE_GAMEPLAY, []() {
		if (IControllable* target = WORLD->GetControlledObject())
			target->Rotate(DELTA, { 0.0f, 4.0f, 0.0f });
		});

	INP->AddAction(L"DebugWindow", VK_F3, Trigger::TRIGGER_PRESS, InputState::INPUT_STATE_GAMEPLAY, []() {
		DEBUG->Visibility = !DEBUG->Visibility;
		});
}
