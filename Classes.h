class SSystemGlobalEnvironment;
class ISystem;
class ITexture;
class IGameFramework;
class IGame;
class IFFont;
class ICryFont;
class IRenderer;

#define CBorderMenu 0xFF646464
#define CBoxMenu    0xFF000000
#define CTextMenu   ColorB(255,255,000)
#define RED         0xFFFF0000
#define GREEN       0xFF00FF00
#define ZeroColor RGB(uint32(000),uint32(000),uint32(000))
#define ARROWBYALEX 0xFF64FF64
#define WHITE       0xFFFFFFFF
#define POS(y) 13+20*y-4
int x, y;

#define _ifont SSystemGlobalEnvironment::Singleton()->GetCryFont()->GetFont(("warface"))

class HookD3D
{
public:
	typedef HRESULT(__stdcall* FnCDX11SwapChain)(IDXGISwapChain*, UINT, UINT);
	FnCDX11SwapChain CDX11SwapChainFn;

	void Alloc(IDXGISwapChain* pRenderer, uintptr_t _new)
	{
		if (m_Renderer && m_curr) {
			*m_Renderer = m_orig;
			delete[] m_curr;
		}
		m_Renderer = NULL, m_orig = NULL;

		if (!m_Renderer) m_Renderer = (uintptr_t**)pRenderer;
		if (!m_orig) m_orig = *m_Renderer;

		uintptr_t dwVMTSize = 0;
		for (; m_orig[dwVMTSize]; ++dwVMTSize) if (IsBadCodePtr((FARPROC)m_orig[dwVMTSize])) break;

		m_curr = new uintptr_t[dwVMTSize];
		memcpy(m_curr, m_orig, sizeof(uintptr_t) * dwVMTSize);

		*m_Renderer = m_curr;

		CDX11SwapChainFn = (FnCDX11SwapChain)(m_orig[8]);
		m_curr[8] = _new;
	}
private:
	uintptr_t** m_Renderer = NULL;
	uintptr_t* m_orig = NULL;
	uintptr_t* m_curr = NULL;
};

extern HookD3D* g_Hook;

class SSystemGlobalEnvironment
{
public:
	IRenderer* GetIRenderer()
	{
		return (IRenderer*)*(DWORD64*)((DWORD64)this + 0x48);
	}
	ICryFont* GetCryFont()
	{
		return (ICryFont*)*(DWORD64*)((DWORD64)this + 0x30);
	}
	IGame* GetIGame()
	{
		return (IGame*)*(DWORD64*)((DWORD64)this + 0xD0);
	}
	static SSystemGlobalEnvironment* Singleton()
	{
		return *(SSystemGlobalEnvironment**)0x1423A1B90;
	}
};
class IRenderer
{
public:
	char pad_0000[0x14CFF8]; //0x0000
	IDXGISwapChain* m_pSwapChain; //0x14CA80
};
class IGame
{
public:
	IGameFramework* GameLFramework()
	{
	    typedef IGameFramework* (__fastcall* GetFrame)(PVOID64);
		return CallFunction<GetFrame>(this, 0x78)(this);
	}
};
class IFFont
{
public:
	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual bool Load(const char* pXMLFile) = 0;
	virtual void Function4();
	virtual void Function5();
	virtual void Function6();
	virtual void DrawString(float x, float y, const char* pStr, const bool asciiMultiLine, const STextDrawContext& ctx) = 0;
	virtual void DrawStringW(float x, float y, float z, const wchar_t* pStr, const bool asciiMultiLine, const STextDrawContext& ctx) = 0;
	virtual void Function9();
	virtual Vec2 GetTextSize(const char* pStr, const bool asciiMultiLine, const STextDrawContext& ctx) = 0;
	virtual Vec2 GetTextSizeW(const wchar_t* pStr, const bool asciiMultiLine, const STextDrawContext& ctx) = 0;
	virtual int GetTextLength(const char* szwMsg, const bool bASCIIMultiLine) = 0;
	virtual int GetTextLengthW(const wchar_t* szwMsg, const bool bASCIIMultiLine) = 0;
};
class ICryFont
{
public:
	virtual ~ICryFont() {}
	virtual void Release() = 0;
	virtual IFFont* NewFont(char* pFontName) = 0;
	virtual IFFont* GetFont(const char* pFontName) const = 0;
	virtual void SetRendererProperties(IRenderer* pRenderer) = 0;
};
class IUIDraw
{
public:
	virtual void   Function0() = 0;
	virtual void   Function1() = 0;

	virtual void   PreRender() = 0;
	virtual void   PostRender() = 0;
	virtual uint32 GetColorARGB(uint8 ucAlpha, uint8 ucRed, uint8 ucGreen, uint8 ucBlue) = 0;
	virtual int    CreateTexture(const char* strName, bool dontRelease = true) = 0;
	virtual bool   DeleteTexture(int iTextureID) = 0;
	virtual void   GetTextureSize(int iTextureID, float& rfSizeX, float& rfSizeY) = 0;
	virtual void   DrawTriangle(float fX0, float fY0, float fX1, float fY1, float fX2, float fY2, uint32 uiColor) = 0;
	virtual void   DrawLine(float fX1, float fY1, float fX2, float fY2, uint32 uiDiffuse) = 0;
	virtual void   DrawQuadSimple(float fX, float fY, float fSizeX, float fSizeY, uint32 uiDiffuse, int iTextureID = 0) = 0;
	virtual void   DrawQuad(float fX, float fY, float fSizeX, float fSizeY, uint32 uiDiffuse = 0, uint32 uiDiffuseTL = 0, uint32 uiDiffuseTR = 0, uint32 uiDiffuseDL = 0, uint32 uiDiffuseDR = 0, int iTextureID = -1, float fUTexCoordsTL = 0.0, float fVTexCoordsTL = 0.0, float fUTexCoordsTR = 1.0, float fVTexCoordsTR = 0.0, float fUTexCoordsDL = 0.0, float fVTexCoordsDL = 1.0, float fUTexCoordsDR = 1.0, float fVTexCoordsDR = 1.0, bool bUse169 = true) = 0;
	virtual void   DrawImage(int iTextureID, float fX, float fY, float fSizeX, float fSizeY, float fAngleInDegrees, float fRed, float fGreen, float fBlue, float fAlpha, float fS0 = 0.0, float fT0 = 0.0, float fS1 = 1.0, float fT1 = 1.0) = 0;
	virtual void   DrawImageCentered(int iTextureID, float fX, float fY, float fSizeX, float fSizeY, float fAngleInDegrees, float fRed, float fGreen, float fBlue, float fAlpha) = 0;
	virtual void   DrawTextSimple(IFFont* pFont, float fX, float fY, float fSizeX, float fSizeY, const char* strText, ColorF color, EUIDRAWHORIZONTAL eUIDrawHorizontal, EUIDRAWVERTICAL eUIDrawVertical) = 0;
	virtual void   DrawText(IFFont* pFont, float fX, float fY, float fSizeX, float fSizeY, const char* strText, float fAlpha, float fRed, float fGreen, float fBlue, EUIDRAWHORIZONTAL eUIDrawHorizontalDocking, EUIDRAWVERTICAL eUIDrawVerticalDocking, EUIDRAWHORIZONTAL eUIDrawHorizontal, EUIDRAWVERTICAL eUIDrawVertical) = 0;
	virtual void   DrawWrappedText(IFFont* pFont, float fX, float fY, float fMaxWidth, float fSizeX, float fSizeY, const char* strText, float fAlpha, float fRed, float fGreen, float fBlue, EUIDRAWHORIZONTAL eUIDrawHorizontalDocking, EUIDRAWVERTICAL eUIDrawVerticalDocking, EUIDRAWHORIZONTAL eUIDrawHorizontal, EUIDRAWVERTICAL eUIDrawVertical) = 0;
	virtual void   GetTextDim(IFFont* pFont, float* fWidth, float* fHeight, float fSizeX, float fSizeY, const char* strText) = 0;
	virtual void   GetWrappedTextDim(IFFont* pFont, float* fWidth, float* fHeight, float fMaxWidth, float fSizeX, float fSizeY, const char* strText) = 0;
	void DrawBorder(f32 fx, f32 fy, f32 fw, f32 fh, f32 f_size, uint32 color)
	{
		DrawQuadSimple(fx, fy, f_size, fh, color);
		DrawQuadSimple(fx, fy + fh, fw, f_size, color);
		DrawQuadSimple(fx, fy, fw, f_size, color);
		DrawQuadSimple(fx + fw, fy, f_size, fh + f_size, color);
	}
	Vec2 GetTextSize(float font_size, ColorB colors, const wchar_t* format)
	{
		if (_ifont != nullptr)
		{
			STextDrawContext ctx;
			ctx.m_sizeIn800x600 = false;
			ctx.m_size.x = font_size;
			ctx.m_size.y = font_size;
			ctx.m_colorOverride = colors;
			ctx.m_widthScale = 1.0f;
			return _ifont->GetTextSizeW(format, true, ctx);
		}
	}
	Vec2 GetTextSize(float font_size, ColorB colors, const char* format)
	{
		if (_ifont != nullptr)
		{
			STextDrawContext ctx;
			ctx.m_sizeIn800x600 = false;
			ctx.m_size.x = font_size;
			ctx.m_size.y = font_size;
			ctx.m_colorOverride = colors;
			ctx.m_widthScale = 1.0f;
			return _ifont->GetTextSize(format, true, ctx);
		}
	}
	void DrawStringW(float x, float y, float font_size, ColorB colors, int flags, const wchar_t* format)
	{
		if (_ifont != nullptr)
		{
			STextDrawContext ctx;
			ctx.m_sizeIn800x600 = false;
			ctx.m_size.x = font_size;
			ctx.m_size.y = font_size;
			ctx.m_colorOverride = colors;
			ctx.m_widthScale = 1.0;

			if (flags & (TEXT_RIGHT | TEXT_CENTERED))
			{
				Vec2 vDim = _ifont->GetTextSizeW(format, true, ctx);
				if (flags & TEXT_RIGHT) x -= vDim.x;
				else if (flags & TEXT_CENTERED_X) x -= 0.5f * vDim.x;
				if (flags & TEXT_CENTERED_Y) y -= 0.5f * vDim.y;
			}
			_ifont->DrawStringW(x, y, 1.0f, format, true, ctx);
		}
	}
	void DrawString(float x, float y, float font_size, ColorB colors, int flags, const char* format)
	{
		if (_ifont != nullptr)
		{
			STextDrawContext ctx;
			ctx.m_sizeIn800x600 = false;
			ctx.m_size.x = font_size;
			ctx.m_size.y = font_size;
			ctx.m_colorOverride = colors;
			ctx.m_widthScale = 1.0f;

			if (flags & (TEXT_RIGHT | TEXT_CENTERED))
			{
				Vec2 vDim = _ifont->GetTextSize(format, true, ctx);
				if (flags & TEXT_RIGHT) x -= vDim.x;
				else if (flags & TEXT_CENTERED_X) x -= 0.5f * vDim.x;
				if (flags & TEXT_CENTERED_Y) y -= 0.5f * vDim.y;
			}
			_ifont->DrawString(x, y, format, true, ctx);
		}
	}
	void DrawCircle(float x, float y, float r, uint32 uiDiffuse, float resolution = 65.f) {
		FLOAT X;
		FLOAT Y;
		FLOAT PointX;
		FLOAT PointY;
		for (int i = 0; i <= resolution; ++i) {
			X = x + r * (FLOAT)cos(2 * 3.14159265358979323846264 * i / resolution);
			Y = y - r * (FLOAT)sin(2 * 3.14159265358979323846264 * i / resolution);
			if (i > 0) DrawLine(X, Y, PointX, PointY, uiDiffuse);
			PointX = X;
			PointY = Y;
		}
	}
	BOOL IsInBox(int x, int y, int w, int h)
	{
		POINT MousePosition;
		GetCursorPos(&MousePosition);
		ScreenToClient(GetForegroundWindow(), &MousePosition);
		return(MousePosition.x >= x && MousePosition.x <= x + w && MousePosition.y >= y && MousePosition.y <= y + h);
	}
	VOID Button(FLOAT x, FLOAT y, INT& FValue, const wchar_t* Text)
	{
		int w = 120, height = 20;
		this->DrawBorder(x + 1, y + 4, w + 20, height, 1, CBorderMenu);
		if (IsInBox(x + 1, y + 4, w + 20, height) && (GetAsyncKeyState(VK_LBUTTON) & 1))
		{
			if (FValue == 1) FValue = 0;
			else cVar.Fun_Weapon = cVar.Fun_Other = cVar.Fun_Esp = cVar.Fun_Aim = cVar.Fun_TP = cVar.Fun_Info = cVar.Fun_Config = 0;
			FValue = !FValue;
			this->DrawQuadSimple(x + 1, y + 4, w + 20, height, CBoxMenu);
		}
		if (FValue)
		{
			this->DrawBorder(x + 1, y + 4, w + 20, height, 1, GREEN);
			this->DrawQuadSimple(x + 2, y + 5, 1, 18, GREEN);
			this->DrawQuadSimple(x + 3, y + 6, 1, 16, GREEN);
			this->DrawQuadSimple(x + 4, y + 7, 1, 14, GREEN);
			this->DrawQuadSimple(x + 5, y + 8, 1, 12, GREEN);
			this->DrawQuadSimple(x + 6, y + 9, 1, 10, GREEN);
			this->DrawQuadSimple(x + 7, y + 10, 1, 8, GREEN);
			this->DrawQuadSimple(x + 8, y + 11, 1, 6, GREEN);
			this->DrawQuadSimple(x + 9, y + 12, 1, 4, GREEN);
			this->DrawQuadSimple(x + 10, y + 13, 1, 2, GREEN);

			this->DrawQuadSimple(x + 142 - 2, y + 5, 1, 18, GREEN);
			this->DrawQuadSimple(x + 142 - 3, y + 6, 1, 16, GREEN);
			this->DrawQuadSimple(x + 142 - 4, y + 7, 1, 14, GREEN);
			this->DrawQuadSimple(x + 142 - 5, y + 8, 1, 12, GREEN);
			this->DrawQuadSimple(x + 142 - 6, y + 9, 1, 10, GREEN);
			this->DrawQuadSimple(x + 142 - 7, y + 10, 1, 8, GREEN);
			this->DrawQuadSimple(x + 142 - 8, y + 11, 1, 6, GREEN);
			this->DrawQuadSimple(x + 142 - 9, y + 12, 1, 4, GREEN);
			this->DrawQuadSimple(x + 142 - 10, y + 13, 1, 2, GREEN);
		}
		this->DrawQuadSimple(x + 1, y + 4, w + 20, height, ZeroColor);
		this->DrawStringW(x + 70, y + 5, 16.5f, CTextMenu, TextFlags::TEXT_CENTERED_X, Text);
	}
	VOID CheckBox(FLOAT x, FLOAT y, INT& Var, const wchar_t* text) {
		this->DrawQuadSimple(x + 10, y + 2, 345, 19, CBoxMenu);// бокс основного чекбокса
		this->DrawBorder(x + 10, y + 2, 345, 19, 1, CBorderMenu);// обводка основного чекбокса
		this->DrawQuadSimple(x + 12, y + 7, 3, 9, RED);
		this->DrawQuadSimple(x + 13, y + 5, 1, 13, RED);
		this->DrawQuadSimple(x + 14, y + 7, 1, 9, RED);
		this->DrawQuadSimple(x + 349, y + 7, 1, 9, RED);
		this->DrawQuadSimple(x + 350, y + 5, 1, 13, RED);
		this->DrawQuadSimple(x + 351, y + 7, 1, 9, RED);
		if (IsInBox(x + 10, y + 2, 345, 19))
		{
			this->DrawQuadSimple(x + 10, y + 2, 345, 19, CBoxMenu);
			this->DrawBorder(x + 10, y + 2, 345, 19, 1, WHITE);// обводка основного чекбокса
		}
		if (IsInBox(x + 10, y + 2, 345, 19) && (GetAsyncKeyState(VK_LBUTTON) & 1))//
		{
			Var = !Var;
		}
		if (Var) {
			this->DrawQuadSimple(x + 12, y + 7, 1, 9, GREEN);
			this->DrawQuadSimple(x + 13, y + 5, 1, 13, GREEN);
			this->DrawQuadSimple(x + 14, y + 7, 1, 9, GREEN);
			this->DrawQuadSimple(x + 349, y + 7, 1, 9, GREEN);
			this->DrawQuadSimple(x + 350, y + 5, 1, 13, GREEN);
			this->DrawQuadSimple(x + 351, y + 7, 1, 9, GREEN);
		}
		if (!Var) {
			this->DrawQuadSimple(x + 12, y + 7, 1, 9, RED);
			this->DrawQuadSimple(x + 13, y + 5, 1, 13, RED);
			this->DrawQuadSimple(x + 14, y + 7, 1, 9, RED);
			this->DrawQuadSimple(x + 349, y + 7, 1, 9, RED);
			this->DrawQuadSimple(x + 350, y + 5, 1, 13, RED);
			this->DrawQuadSimple(x + 351, y + 7, 1, 9, RED);
		}
		this->DrawStringW(x + 178, y + 3, 16.5f, CTextMenu, TextFlags::TEXT_CENTERED_X, text);
	}
	VOID Scroll(FLOAT x, FLOAT y, INT& Var, const wchar_t** typ, int max, const wchar_t* text) {
		this->DrawQuadSimple(x + 10, y + 2, 345, 19, CBoxMenu);// бокс основного чекбокса
		this->DrawBorder(x + 10, y + 2, 345, 19, 1, CBorderMenu);// обводка основного чекбокса
		this->DrawQuadSimple(x + 12, y + 7, 1, 9, RED);
		this->DrawQuadSimple(x + 13, y + 5, 1, 13, RED);
		this->DrawQuadSimple(x + 14, y + 7, 1, 9, RED);
		this->DrawQuadSimple(x + 349, y + 7, 1, 9, RED);
		this->DrawQuadSimple(x + 350, y + 5, 1, 13, RED);
		this->DrawQuadSimple(x + 351, y + 7, 1, 9, RED);
		if (IsInBox(x + 10, y + 2, 345, 19))
		{
			this->DrawQuadSimple(x + 10, y + 2, 345, 19, CBoxMenu);
			this->DrawBorder(x + 10, y + 2, 345, 19, 1, WHITE);// обводка основного чекбокса
			this->DrawQuadSimple(x + 360, y + 2, 50, 19, CBoxMenu);
			this->DrawBorder(x + 360, y + 2, 50, 19, 1, WHITE);
		}
		if (IsInBox(x + 10, y + 2, 177, 19))//
		{
			this->DrawQuadSimple(x + 12, y + 7, 3, 9, GREEN);
			this->DrawQuadSimple(x + 13, y + 5, 1, 13, GREEN);
			this->DrawQuadSimple(x + 14, y + 7, 1, 9, GREEN);
			this->DrawQuadSimple(x + 349, y + 7, 1, 9, RED);
			this->DrawQuadSimple(x + 350, y + 5, 1, 13, RED);
			this->DrawQuadSimple(x + 351, y + 7, 1, 9, RED);
			if (GetAsyncKeyState(VK_LBUTTON) & 1) {
				if (Var != 0)
				{
					Var--;
				}
			}
		}
		if (IsInBox(x + 187, y + 2, 177, 19))//
		{
			this->DrawQuadSimple(x + 12, y + 7, 1, 9, RED);
			this->DrawQuadSimple(x + 13, y + 5, 1, 13, RED);
			this->DrawQuadSimple(x + 14, y + 7, 1, 9, RED);
			this->DrawQuadSimple(x + 349, y + 7, 1, 9, GREEN);
			this->DrawQuadSimple(x + 350, y + 5, 1, 13, GREEN);
			this->DrawQuadSimple(x + 351, y + 7, 1, 9, GREEN);
			if (GetAsyncKeyState(VK_LBUTTON) & 1) {
				if (Var >= 0 && Var < max)
				{
					Var++;
				}
			}
		}
		this->DrawQuadSimple(x + 360, y + 2, 100, 19, CBoxMenu);
		this->DrawBorder(x + 360, y + 2, 100, 19, 1, CBorderMenu);
		this->DrawStringW(x + 410, y + 3, 16.5f, CTextMenu, TextFlags::TEXT_CENTERED_X, typ[Var]);
		this->DrawStringW(x + 187, y + 3, 16.5f, CTextMenu, TextFlags::TEXT_CENTERED_X, text);
		this->DrawStringW(x + 23, y + 3, 16.5f, CTextMenu, TextFlags::TEXT_CENTERED_X, L"-");
		this->DrawStringW(x + 340, y + 3, 16.5f, CTextMenu, TextFlags::TEXT_CENTERED_X, L"+");
	}
	VOID TextBox(FLOAT x, FLOAT y, const wchar_t* Text)
	{
		this->DrawQuadSimple(x + 10, y + 2, 345, 19, CBoxMenu);// бокс основного чекбокса
		this->DrawBorder(x + 10, y + 2, 345, 19, 1, CBorderMenu);// обводка основного чекбокса
		this->DrawStringW(x + 187, y + 3, 16.5f, CTextMenu, TextFlags::TEXT_CENTERED_X, Text);
	}
private:
	typedef std::map<int, ITexture*> TTexturesMap;
	TTexturesMap m_texturesMap;
	IRenderer* m_pRenderer;
};
class IGameFramework
{
public:
	char pad_0x0000[0x530];
	IUIDraw* m_pUIDraw;
};