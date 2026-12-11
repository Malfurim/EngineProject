#include "InputManager.h"

// --- ADDITIONAL INCLUDES ---
#include "Settings.h"

// --- MACROS & DEFINES ---


// --- FORWARD DECLARATIONS ---


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC GLOBAL STATES & DATA								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
InputManager* InputManager::ms_instance = nullptr;

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CONSTRUCTORS & DESTRUCTOR								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
InputManager::InputManager()
{
	for (unsigned int i = 0; i < MAX_KEYS; i++)
	{
		m_keys[i] = false;
		m_prevKeys[i] = false;
	}

	for (unsigned int i = 0; i < MAX_BUTTONS; i++)
	{
		m_mouse[i] = false;
		m_prevMouse[i] = false;
	}
}

InputManager::~InputManager()
{
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CORE FUNCTIONS											//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//bool InputManager::Initialize()
//{
//	return true;
//}

void InputManager::Update()
{
	for (unsigned int i = 0; i < MAX_KEYS; i++)
		m_prevKeys[i] = m_keys[i];
	for (unsigned int i = 0; i < MAX_BUTTONS; i++)
		m_prevMouse[i] = m_mouse[i];

	Vec2 mouseDelta = m_mousePosition - m_mousePrevPosition;
	m_mousePrevPosition = m_mousePosition;
	m_mouseDeltaUI = { m_mouseDeltaUI.x + mouseDelta.x, m_mouseDeltaUI.y + mouseDelta.y };
	m_mouseDeltaWorld = { m_mouseDeltaWorld.x + mouseDelta.x, m_mouseDeltaWorld.y + mouseDelta.y };

	for (auto& action : m_keyBinds)
	{
		if (m_inputState != action.second.inputState)
			continue;

		if (action.second.trigger == Trigger::TRIGGER_HOLD && IsInputDown(action.second.key))
			action.second.action();
	}
}

//void InputManager::Render()
//{
//}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	VIRTUAL FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CLASS API												//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
void InputManager::KeyDown(unsigned int key)
{
	if (key < MAX_KEYS && !m_keys[key])
	{
		m_keys[key] = true;
		for (auto& action : m_keyBinds)
		{
			if (m_inputState != action.second.inputState)
				continue;
			if (action.second.trigger == Trigger::TRIGGER_PRESS && action.second.key == key)
				action.second.action();
			continue;
		}
	}
}

void InputManager::KeyUp(unsigned int key)
{
	if (key < MAX_KEYS)
	{
		m_keys[key] = false;
		for (auto& action : m_keyBinds)
		{
			if (m_inputState != action.second.inputState)
				continue;
			if (action.second.trigger == Trigger::TRIGGER_RELEASE && action.second.key == key)
				action.second.action();
			continue;
		}
	}
}

void InputManager::MouseButtonDown(MouseButton button)
{
	unsigned int index = (unsigned int)button - MAX_KEYS;
	if (index < MAX_BUTTONS && !m_mouse[index])
	{
		m_mouse[index] = true;
		for (auto& action : m_keyBinds)
		{
			if (m_inputState != action.second.inputState)
				continue;
			if (action.second.trigger == Trigger::TRIGGER_PRESS && action.second.key == (index + MAX_KEYS))
				action.second.action();
			continue;
		}
	}
}

void InputManager::MouseButtonUp(MouseButton button)
{
	unsigned int index = (unsigned int)button - MAX_KEYS;
	if (index < MAX_BUTTONS)
	{
		m_mouse[index] = false;
		for (auto& action : m_keyBinds)
		{
			if (m_inputState != action.second.inputState)
				continue;
			if (action.second.trigger == Trigger::TRIGGER_RELEASE && action.second.key == (index + MAX_KEYS))
				action.second.action();
			continue;
		}
	}
}

void InputManager::UpdateDisplayScale(float displayWidth, float displayHeight)
{
	m_scaleX = SCREEN_WIDTH / displayWidth;
	m_scaleY = SCREEN_HEIGHT / displayHeight;
}

void InputManager::AddAction(const std::wstring& actionName, unsigned int key, Trigger trigger, InputState inputState, std::function<void()> action)
{
	if (actionName.empty())
		return;

	auto resource = m_keyBinds.find(actionName);
	if (resource != m_keyBinds.end())
	{
		return;
	}

	m_keyBinds[actionName] = { key, trigger, inputState, action };
}

void InputManager::BindKey(const std::wstring& actionName, unsigned int key)
{
	if (actionName.empty())
		return;

	auto resource = m_keyBinds.find(actionName);
	if (resource == m_keyBinds.end())
	{
		return;
	}

	m_keyBinds[actionName] = { key, m_keyBinds[actionName].trigger, m_keyBinds[actionName].inputState, m_keyBinds[actionName].action };
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	GETTERS & SETTERS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
bool InputManager::IsKeyDown(unsigned int key)
{
	if (key >= MAX_KEYS)
		return false;
	return m_keys[key];
}

bool InputManager::IsKeyPressed(unsigned int key)
{
	if (key >= MAX_KEYS)
		return false;
	return m_keys[key] && !m_prevKeys[key];
}

bool InputManager::IsKeyReleased(unsigned int key)
{
	if (key >= MAX_KEYS)
		return false;
	return !m_keys[key] && m_prevKeys[key];
}

bool InputManager::IsInputDown(unsigned int key)
{
	if (key < MAX_KEYS)
		return m_keys[key];
	unsigned int mouseIndex = key - MAX_KEYS;
	if (mouseIndex < MAX_BUTTONS)
		return m_mouse[mouseIndex];
	return false;
}

bool InputManager::IsMouseButtonDown(MouseButton button)
{
	unsigned int index = (unsigned int)button - MAX_KEYS;
	if (index >= MAX_BUTTONS)
		return false;
	return m_mouse[index];
}

bool InputManager::IsMouseButtonPressed(MouseButton button)
{
	unsigned int index = (unsigned int)button - MAX_KEYS;
	if (index >= MAX_BUTTONS)
		return false;
	return m_mouse[index] && !m_prevMouse[index];
}

bool InputManager::IsMouseButtonReleased(MouseButton button)
{
	unsigned int index = (unsigned int)button - MAX_KEYS;
	if (index >= MAX_BUTTONS)
		return false;
	return !m_mouse[index] && m_prevMouse[index];
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC CLASS API										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
InputManager* InputManager::Instance()
{
	if (ms_instance == nullptr)
		ms_instance = new InputManager();
	return ms_instance;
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

