#pragma once

// --- INCLUDES ---
#include "GraphicBase.h"

// --- CONSTANTS ---


// --- MACROS & DEFINES ---


// --- ENUMS & STRUCTS ---


// --- FORWARD DECLARATIONS ---


class UIElement : public GraphicBase
{
	friend class UIPanel;
	friend class UIButton;
// - INTERFACE -
public:
	// --- CONSTRUCTORS & DESTRUCTOR ---
	~UIElement() override;

	// --- CORE FUNCTIONS ---
	// bool Initialize();
	virtual void Update();
	virtual void Render();

	// --- PUBLIC VIRTUAL FUNCTIONS ---
	

	// --- CLASS API ---


	// --- GETTERS & SETTERS ---
	Vec2 GetPosition() const { return m_localPosition; }
	float GetPositionLeft() const { return m_localPosition.x; }
	float GetPositionTop() const { return m_localPosition.y; }
	float GetAbsoluteLeft() const { return m_absolutePosition.x; }
	float GetAbsoluteTop() const { return m_absolutePosition.y; }
	Vec4 GetBackgroundBorderColor() const { return m_backgroundBorderColor; }
	float GetBorderSize() const { return m_borderSize; }
	void SetPosition(Vec2 position);
	void SetPosition(float x, float y);
	void SetBackgroundBorderColor(Vec4 color);
	virtual void SetBorderSize(float size);

	Vec2 GetSize() const { return m_size; }
	float GetWidth() const { return m_size.width; }
	float GetHeight() const { return m_size.height; }
	virtual void SetSize(Vec2 size) { m_size = size; Invalidate(UpdateFlag::UPDATE_GEOMETRY); }
	virtual void SetSize(float width, float height) { m_size = { width, height }; Invalidate(UpdateFlag::UPDATE_GEOMETRY); }

	void SetZIndex(int index);
	int GetZIndex() const { return m_zIndex; }

	const UIElement* GetParent() const { return m_parent; }

	// --- STATIC CLASS API ---


protected:
	// --- CONSTRUCTORS ---
	UIElement();
	UIElement(Vec2 position, Vec2 size);
	UIElement(Vec2 position, Vec2 size, Vec4 backgroundColor);

	// --- PROTECTED VIRTUAL FUNCTIONS ---
	bool IsMouseOver() const override;
	virtual void CalculateGeometry();
	virtual void UpdateAbsolutePosition();

	// --- PROTECTED FUNCTIONS ---
	void SetRect(float posX, float posY, float sizeX, float sizeY);
	void SetRect(Vec2 position, Vec2 size);
	void SetParent(UIElement* element);
	void EnsureVertexMemory(unsigned int vertexSize, unsigned int vertexCount, unsigned int indexCount, unsigned int reserveCount);
	void CheckBackgroundType();

private:
	// --- CONSTRUCTORS ---


	// --- PRIVATE FUNCTIONS ---
	virtual void SortChildren() {}

// - PROPERTIES -
public:
	// --- PUBLIC COMPONENT STATES ---


	// --- PUBLIC COMPONENT DATA ---


protected:
	// --- INTERNAL CONSTANTS ---


	// --- INTERNAL STRUCTS & ENUMS ---


	// --- INTERNAL COMPONENT STATES ---


	// --- INTERNAL COMPONENT DATA ---
	Vec2 m_absolutePosition{ 0.0f, 0.0f };
	Vec2 m_localPosition{ 0.0f, 0.0f };
	Vec2 m_size{ 0.0f, 0.0f };
	int m_zIndex{ 0 };

	Vec4 m_backgroundBorderColor{ 0.0f, 0.0f, 0.0f, 0.0f };
	float m_borderSize{ 0.0f };

	static Mat4x4 ms_worldMatrix;
	static Mat4x4 ms_viewMatrix;
	static Mat4x4 ms_orthoMatrix;

private:
	// --- PRIVATE CONSTANTS ---


	// --- PRIVATE STRUCTS & ENUMS ---


	// --- PRIVATE COMPONENT STATES ---


	// --- PRIVATE COMPONENT DATA ---
	UIElement* m_parent{ nullptr };

	// --- STATIC GLOBAL STATES ---

};

