#pragma once

// --- INCLUDES ---
#include <unordered_map>
#include "Texture.h"
#include "FontHeight.h"

// --- CONSTANTS ---


// --- MACROS & DEFINES ---


// --- ENUMS & STRUCTS ---
struct CharacterData
{
	float left, right;
	float top, bottom;
	int size;
};

// --- FORWARD DECLARATIONS ---
struct ID3D11ShaderResourceView;

class Font
{
// - INTERFACE -
public:
	// --- CONSTRUCTORS & DESTRUCTOR ---
	Font();
	~Font();
	// --- CORE FUNCTIONS ---
	
	bool Initialize(const std::wstring& filePath, Texture* textureData);
	// void Update();
	// void Render();
	
	// --- VIRTUAL FUNCTIONS ---


	// --- CLASS API ---
	bool LoadCharacterData(const std::wstring& filePath);

	// --- GETTERS & SETTERS ---
	std::wstring GetName() const { return m_name; }
	ID3D11ShaderResourceView* GetTexture() const { return m_texture->GetShaderResource(); }
	CharacterData GetCharacter(wchar_t character);
	const FontHeight& GetFontHeight() const { return m_fontHeight; }

	// --- STATIC CLASS API ---


protected:
	// --- CONSTRUCTORS ---


	// --- VIRTUAL FUNCTIONS ---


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
	std::wstring m_name{};
	std::wstring m_path{};
	std::unordered_map<wchar_t, CharacterData> m_characters;
	Texture* m_texture{ nullptr };
	FontHeight m_fontHeight;
	int m_spaceSize{ 0 };

	// --- STATIC GLOBAL STATES ---

};
