#include "InputHandler.h"

// --- ADDITIONAL INCLUDES ---


// --- MACROS & DEFINES ---


// --- FORWARD DECLARATIONS ---


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC GLOBAL STATES & DATA								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
InputHandler* InputHandler::ms_instance = nullptr;

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CONSTRUCTORS & DESTRUCTOR								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
InputHandler::InputHandler()
{
}

InputHandler::~InputHandler()
{
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CORE FUNCTIONS											//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//bool InputHandler::Initialize()
//{
//	return true;
//}

void InputHandler::Update()
{
	if (INP->GetInputCount() == 0)
		return;

	for (auto& action : m_keyBinds)
	{
		if (INP->GetInputState() != action.second.inputState)
			continue;

		switch (action.second.trigger)
		{
		case KeyTrigger::KEY_TRIGGER_PRESS:
			if (action.second.trigger == KeyTrigger::KEY_TRIGGER_PRESS && ISKEYPRESSED(action.second.key))
				action.second.action();
			continue;

		case KeyTrigger::KEY_TRIGGER_HOLD:
			if (action.second.trigger == KeyTrigger::KEY_TRIGGER_HOLD && ISKEYDOWN(action.second.key))
				action.second.action();
			continue;

		case KeyTrigger::KEY_TRIGGER_RELEASE:
			if (action.second.trigger == KeyTrigger::KEY_TRIGGER_RELEASE && ISKEYRELEASED(action.second.key))
				action.second.action();
			continue;
		}
	}
}

//void InputHandler::Render()
//{
//}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PUBLIC VIRTUAL FUNCTIONS								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CLASS API												//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	GETTERS & SETTERS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
void InputHandler::AddAction(const std::wstring& actionName, unsigned int key, KeyTrigger trigger, std::function<void()> action, InputState inputState)
{
	if (actionName.empty())
		return;

	auto resource = m_keyBinds.find(actionName);
	if (resource != m_keyBinds.end())
	{
		return;
	}

	m_keyBinds[actionName] = { key, trigger, action, inputState };
}

void InputHandler::BindKey(const std::wstring& actionName, unsigned int key)
{
	if (actionName.empty())
		return;

	auto resource = m_keyBinds.find(actionName);
	if (resource == m_keyBinds.end())
	{
		return;
	}

	m_keyBinds[actionName] = { key, m_keyBinds[actionName].trigger, m_keyBinds[actionName].action, m_keyBinds[actionName].inputState };
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC CLASS API										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
InputHandler* InputHandler::Instance()
{
	if (ms_instance == nullptr)
		ms_instance = new InputHandler();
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

