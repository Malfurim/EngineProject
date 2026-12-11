#pragma once

// --- INCLUDES ---
#include <unordered_map>
#include <functional>
#include <string>
#include "InputManager.h"

// --- CONSTANTS ---


// --- MACROS & DEFINES ---
#define KEYBINDS				InputHandler::Instance()
#define KEYBINDSUPDATE			InputHandler::Instance()->Update()

// --- ENUMS & STRUCTS ---
enum class KeyTrigger
{
	KEYTRIGGER_PRESS,
	KEYTRIGGER_HOLD,
	KEYTRIGGER_RELEASE,
};

struct KeyBind
{
	unsigned int key;
	KeyTrigger trigger;
	std::function<void()> action;
	InputState inputState;
};

// --- FORWARD DECLARATIONS ---


class InputHandler
{
// - INTERFACE -
public:
	// --- CONSTRUCTORS & DESTRUCTOR ---
	InputHandler();
	~InputHandler();

	// --- CORE FUNCTIONS ---
	// bool Initialize();
	void Update();
	// void Render();

	// --- PUBLIC VIRTUAL FUNCTIONS ---


	// --- CLASS API ---
	void AddAction(const std::wstring& actionName, unsigned int key, KeyTrigger trigger, std::function<void()> action, InputState inputState);
	void BindKey(const std::wstring& actionName, unsigned int key);

	// --- GETTERS & SETTERS ---


	// --- STATIC CLASS API ---
	static InputHandler* Instance();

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
	std::unordered_map<std::wstring, KeyBind> m_keyBinds;

	// --- STATIC GLOBAL STATES ---
	static InputHandler* ms_instance;
};