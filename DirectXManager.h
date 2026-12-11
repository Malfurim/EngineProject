#pragma once

// --- INCLUDES ---


// --- CONSTANTS ---


// --- MACROS & DEFINES ---
#define DXMANAGER DirectXManager::Instance()
#define DXDEVICE DirectXManager::Instance()->GetDevice()
#define DXDEVICECONTEXT DirectXManager::Instance()->GetDeviceContext()
#define REFRESHRATE DirectXManager::Instance()->GetRefreshRate()

// --- ENUMS & STRUCTS ---


// --- FORWARD DECLARATIONS ---
namespace DirectX
{
	inline namespace DX11
	{
		class EffectFactory;
		class IEffectFactory;
	}
}

struct IDXGISwapChain;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11RenderTargetView;
struct ID3D11Texture2D;
struct ID3D11DepthStencilState;
struct ID3D11DepthStencilView;
struct ID3D11RasterizerState;
struct ID3D11BlendState;

struct ViewportData
{
	float TopLeftX{ 0.0f };
	float TopLeftY{ 0.0f };
	float Width{ 0.0f };
	float Height{ 0.0f };
	float MinDepth{ 0.0f };
	float MaxDepth{ 1.0f };
};

class DirectXManager
{
// - INTERFACE -
public:
	// --- CONSTRUCTORS & DESTRUCTOR ---
	~DirectXManager();

	// --- CORE FUNCTIONS ---
	bool Initialize(int screenWidth, int screenHeight, bool vsync, void* hwnd, bool isFullscreen, float screenDepth, float screenNear);
	// void Update();
	// void Render();

	// --- VIRTUAL FUNCTIONS ---
	

	// --- CLASS API ---
	void BeginScene(float red, float green, float blue, float alpha);
	void EndScene();

	void ResetViewPort();

	void EnableZBuffer(bool enable);
	void EnableBlendState(bool enable);

	// --- GETTERS & SETTERS ---
	ID3D11Device* GetDevice() const { return m_device; }
	ID3D11DeviceContext* GetDeviceContext() const { return m_deviceContext; }
	void GetVideoCardInfo(char* cardName, int& memory);
	void SetBackBufferRenderTarget();
	double GetRefreshRate() const { return m_refreshRate; }
	DirectX::DX11::EffectFactory* GetEffectFactory() const { return m_effectFactory; }

	// --- STATIC CLASS API ---
	static DirectXManager* Instance();

protected:
	// --- CONSTRUCTORS ---


	// --- VIRTUAL FUNCTIONS ---


	// --- PROTECTED FUNCTIONS ---


private:
	// --- CONSTRUCTORS ---
	DirectXManager();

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
	bool m_vsync_enabled{ false };

	// --- PRIVATE COMPONENT DATA ---
	int m_videoCardMemory{ 0 };
	char m_videoCardDescription[128]{};
	IDXGISwapChain* m_swapChain{ nullptr };
	ID3D11Device* m_device{ nullptr };
	ID3D11DeviceContext* m_deviceContext{ nullptr };
	ID3D11RenderTargetView* m_renderTargetView{ nullptr };
	ID3D11Texture2D* m_depthStencilBuffer{ nullptr };
	ID3D11DepthStencilState* m_depthStencilState{ nullptr };
	ID3D11DepthStencilState* m_depthDisabledStencilState{ nullptr };
	ID3D11DepthStencilView* m_depthStencilView{ nullptr };
	ID3D11RasterizerState* m_rasterState{ nullptr };
	ID3D11BlendState* m_alphaEnabledBlendingState{ nullptr };
	ID3D11BlendState* m_alphaDisabledBlendingState{ nullptr };
	//DXMATRIX m_projectionMatrix;
	//DXMATRIX m_worldMatrix;
	//DXMATRIX m_orthoMatrix;
	ViewportData m_viewport{};

	double m_refreshRate = 0.0;

	DirectX::DX11::EffectFactory* m_effectFactory{ nullptr };

	// --- STATIC GLOBAL STATES ---
	static DirectXManager* ms_instance;
};

