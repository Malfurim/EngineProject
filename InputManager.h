#pragma once

// --- INCLUDES ---
#include <unordered_map>
#include <functional>
#include <string>
#include "EngineMath.h"

// --- CONSTANTS ---


// --- MACROS & DEFINES ---
#define INP					InputManager::Instance()
#define INPUTUPDATE()		InputManager::Instance()->Update()
#define ISKEYDOWN(k)        InputManager::Instance()->IsKeyDown(k)
#define ISKEYPRESSED(k)     InputManager::Instance()->IsKeyPressed(k)
#define ISKEYRELEASED(k)    InputManager::Instance()->IsKeyReleased(k)
#define ISMOUSEDOWN(b)      InputManager::Instance()->IsMouseButtonDown(b)
#define ISMOUSEPRESSED(b)   InputManager::Instance()->IsMouseButtonPressed(b)
#define ISMOUSERELEASED(b)	InputManager::Instance()->IsMouseButtonReleased(b)
#define MOUSEPOSITION		InputManager::Instance()->GetMousePosition()
#define MOUSEX				InputManager::Instance()->GetMouseX()
#define MOUSEY				InputManager::Instance()->GetMouseY()
#define MOUSEDELTAUI		InputManager::Instance()->GetMouseDeltaUI()
#define MOUSEDELTAWORLD		InputManager::Instance()->GetMouseDeltaWorld()

// --- ENUMS & STRUCTS ---
enum class MouseButton : unsigned int
{
	MOUSE_BUTTON_LEFT = 256,
	MOUSE_BUTTON_RIGHT = 257,
	MOUSE_BUTTON_MIDDLE = 258,
	MOUSE_BUTTON_X1 = 259,
	MOUSE_BUTTON_X2 = 260,
};

enum class InputState
{
	INPUT_STATE_GAMEPLAY,			// All controls allowed, basic gameplay
	INPUT_STATE_MENU,				// Controls limited for keyboard navigation through menus
	INPUT_STATE_TEXTEDITING,		// Controls disabled for text input until ENTER or ECS pressed
	INPUT_STATE_CUTSCENE,			// Controls disabled except controls for skipping and such
};

enum class InputEventType
{
	INPUT_EVENT_CLICK,
	INPUT_EVENT_RELEASE,
};

enum class Trigger
{
	TRIGGER_PRESS,
	TRIGGER_HOLD,
	TRIGGER_RELEASE,
};

struct KeyBind
{
	unsigned int key;
	Trigger trigger;
	InputState inputState;
	std::function<void()> action;
};

// --- FORWARD DECLARATIONS ---


class InputManager
{
// - INTERFACE -
public:
	// --- CONSTRUCTORS & DESTRUCTOR ---
	~InputManager();

	// --- CORE FUNCTIONS ---
	// bool Initialize();
	void Update();
	// void Render();

	// --- VIRTUAL FUNCTIONS ---


	// --- CLASS API ---
	void KeyDown(unsigned int key);
	void KeyUp(unsigned int key);

	void MouseButtonDown(MouseButton button);
	void MouseButtonUp(MouseButton button);

	void UpdateDisplayScale(float displayWidth, float displayHeight);

	void AddAction(const std::wstring& actionName, unsigned int key, Trigger trigger, InputState inputState, std::function<void()> action);
	void BindKey(const std::wstring& actionName, unsigned int key);

	// --- GETTERS & SETTERS ---
	Vec2 GetMousePosition() const { return { m_mousePosition.x * m_scaleX, m_mousePosition.y * m_scaleY }; }
	float GetMouseX() const { return m_mousePosition.x * m_scaleX; }
	float GetMouseY() const { return m_mousePosition.y * m_scaleY; }

	int GetInputCount() const { return m_inputsDown; }

	void SetMousePosition(Vec2 position) { m_mousePosition = position; }
	void SetMousePosition(int x, int y) { m_mousePosition = { (float)x, (float)y }; }

	Vec2 GetMouseDeltaUI() const { return { m_mouseDeltaUI.x * m_scaleX, m_mouseDeltaUI.y * m_scaleY }; }
	Vec2 GetMouseDeltaWorld() const { return { m_mouseDeltaWorld.x * m_scaleX, m_mouseDeltaWorld.y * m_scaleY }; }
	void ResetMouseDeltaUI() { m_mouseDeltaUI = { 0.0f, 0.0f }; }
	void ResetMouseDeltaWorld() { m_mouseDeltaWorld = { 0.0f, 0.0f }; }

	InputState GetInputState() { return m_inputState; }
	void SetInputState(InputState state) { m_inputState = state; }

	bool IsKeyDown(unsigned int key);
	bool IsKeyPressed(unsigned int key);
	bool IsKeyReleased(unsigned int key);
	bool IsInputDown(unsigned int key);

	bool IsMouseButtonDown(MouseButton button);
	bool IsMouseButtonPressed(MouseButton button);
	bool IsMouseButtonReleased(MouseButton button);

	bool IsStateGameplay() const { return m_inputState == InputState::INPUT_STATE_GAMEPLAY; }
	bool IsStateMenu() const { return m_inputState == InputState::INPUT_STATE_MENU; }
	bool IsStateTextEdit() const { return m_inputState == InputState::INPUT_STATE_TEXTEDITING; }

	// --- STATIC CLASS API ---
	static InputManager* Instance();

protected:
	// --- CONSTRUCTORS ---


	// --- VIRTUAL FUNCTIONS ---


	// --- PROTECTED FUNCTIONS ---


private:
	// --- CONSTRUCTORS ---
	InputManager();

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
	static constexpr unsigned int MAX_KEYS = 256;
	static constexpr unsigned int MAX_BUTTONS = 5;

	// --- PRIVATE STRUCTS & ENUMS ---


	// --- PRIVATE COMPONENT STATES ---
	int m_inputsDown{ 0 };

	bool m_keys[MAX_KEYS]{ false };
	bool m_prevKeys[MAX_KEYS]{ false };

	bool m_mouse[MAX_BUTTONS]{ false };
	bool m_prevMouse[MAX_BUTTONS]{ false };

	// --- PRIVATE COMPONENT DATA ---
	float m_scaleX{ 1.0f };
	float m_scaleY{ 1.0f };
	Vec2 m_mousePosition{ 0.0f, 0.0f };
	Vec2 m_mousePrevPosition{ 0.0f, 0.0f };
	Vec2 m_mouseDeltaUI{ 0.0f, 0.0f };
	Vec2 m_mouseDeltaWorld{ 0.0f, 0.0f };
	InputState m_inputState{ InputState::INPUT_STATE_GAMEPLAY };
	std::unordered_map<std::wstring, KeyBind> m_keyBinds;

	// --- STATIC GLOBAL STATES ---
	static InputManager* ms_instance;
};

