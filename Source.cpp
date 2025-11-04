#include <Windows.h>
#include <d3d11.h>

#include "Var.h"
#include "SDK.h"
#include "Classes.h"

const wchar_t* AimbotType[2] = { L"Vector", L"Fast" };
const wchar_t* AimbotPriority[2] = { L"360", L"Прицел" };
const wchar_t* AimbotBone[2] = { L"Голова", L"Тело" };
const wchar_t* TpPoint[3] = { L"1", L"2", L"3" };

bool Show;

HookD3D* g_Hook = new HookD3D();

HRESULT __stdcall Present_Hooked(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
	IUIDraw* Draw = SSystemGlobalEnvironment::Singleton()->GetIGame()->GameLFramework()->m_pUIDraw;
	if (!Draw) return 0;

	if ((GetAsyncKeyState(VK_HOME) & 1) || (GetAsyncKeyState(VK_END) & 1) || (GetAsyncKeyState(VK_INSERT) & 1)) Show = !Show;
	if (Show) {
		Draw->PreRender();
		Draw->DrawQuadSimple(30, y + 10, 496, 20, CBoxMenu);//шапка
		Draw->DrawBorder(30, 10, 496, 20, 1, CBorderMenu);//обваодка шапки
		Draw->DrawString(265, y + 11, 16.5f, ColorB(255, 255, 000), TextFlags::TEXT_CENTERED_X, ("Ivan Korepanov"));//Текс на шапке 
		Draw->DrawQuadSimple(30, y + 31, 149, 166, CBoxMenu);//бокс под баттоны
		Draw->DrawBorder(30, 31, 149, 166, 1, CBorderMenu);// обводка бокса под баттоны
		Draw->Button(34, 34, cVar.Fun_Weapon, L"Оружие");
		Draw->Button(34, 56, cVar.Fun_Esp, L"Есп");
		Draw->Button(34, 78, cVar.Fun_Aim, L"Аим");
		Draw->Button(34, 100, cVar.Fun_Other, L"Прочее");
		Draw->Button(34, 122, cVar.Fun_TP, L"Телепорт");
		Draw->Button(34, 144, cVar.Fun_Info, L"Информация");
		Draw->Button(34, 166, cVar.Fun_Config, L"Тестовые функции");
		if (cVar.Fun_Weapon) {
			Draw->CheckBox(171, POS(1), cVar.Recoil, (L"Анти-Отдача"));
			Draw->CheckBox(171, POS(2), cVar.Spread, (L"Анти-Разброс"));
			Draw->CheckBox(171, POS(3), cVar.Shutter, (L"Анти-Затвор"));
			Draw->CheckBox(171, POS(4), cVar.UnlimitedAmmo, (L"Бесконечные Патроны | АнтиПерегрев [ F6 - Old ]"));
			Draw->CheckBox(171, POS(5), cVar.FastKnife, (L"Быстрый Нож"));
			Draw->CheckBox(171, POS(6), cVar.Silencer, (L"Глушитель"));
			Draw->CheckBox(171, POS(7), cVar.RapidFire, (L"Скорострел Бластеров"));
			Draw->CheckBox(171, POS(8), cVar.RapidFireTurret, (L"Скорострел на Турели [ T ]"));
		}
		if (cVar.Fun_Esp) {
			Draw->CheckBox(171, POS(1), cVar.Siluetes, (L"Силуеты Врагов"));
			Draw->CheckBox(171, POS(2), cVar.SiluetesWeapon, (L"Силуеты Оружия"));
			Draw->CheckBox(171, POS(3), cVar.SiluetesCase, (L"Силуеты Кейсов"));
		}
		if (cVar.Fun_Aim) {
			Draw->CheckBox(171, POS(1), cVar.AimEnable, (L"Включить АимБот"));
			if (cVar.AimEnable)
			{
				Draw->Scroll(171, POS(2), cVar.TypeAim, AimbotType, 1, (L"Тип Аима"));
				Draw->Scroll(171, POS(3), cVar.Priority, AimbotPriority, 1, (L"Приоритет"));
				Draw->Scroll(171, POS(4), cVar.AimBone, AimbotBone, 1, (L"Часть тела"));
				Draw->CheckBox(171, POS(5), cVar.WallShot, (L"Прострел Стен [ F5 ]"));
				Draw->CheckBox(171, POS(6), cVar.AutoShot, (L"RapidShot"));
				Draw->CheckBox(171, POS(7), cVar.AimEnableObj, (L"Включить АимБот на Объекты"));
				if (cVar.AimEnableObj)
				{
					Draw->CheckBox(171, POS(8), cVar.SpiderAim, (L"Аим на Пауков"));
					Draw->CheckBox(171, POS(9), cVar.SpiderBossAim, (L"Аим на Паука Босса"));
					Draw->CheckBox(171, POS(10), cVar.CapsuleAim, (L"Аим на Капсулы"));
					Draw->CheckBox(171, POS(11), cVar.MinesAim, (L"Аим на Мины"));
					Draw->CheckBox(171, POS(12), cVar.UrsulaAim, (L"Аим на Урсулу"));
					Draw->CheckBox(171, POS(13), cVar.RocketAim, (L"Аим на Ракеты"));
					Draw->CheckBox(171, POS(14), cVar.LaserBWAim, (L"Аим на Лазеры Блеквуд"));
					Draw->CheckBox(171, POS(15), cVar.SterjniBWAim, (L"Аим на Стержни Блеквуд"));
					Draw->CheckBox(171, POS(16), cVar.ReaktorBWAim, (L"Аим на Реактор Блеквуд"));
				}
			}
		}
		if (cVar.Fun_Other)
		{
			Draw->CheckBox(171, POS(1), cVar.AfkEnable, (L"Анти-Афк"));
			Draw->CheckBox(171, POS(2), cVar.KickEnable, (L"Кик с пве"));
			Draw->CheckBox(171, POS(3), cVar.ClimbOneEnable, (L"Подсад в одного"));
		}
		if (cVar.Fun_TP) {
			Draw->CheckBox(171, POS(1), cVar.TeleportEnable, (L"Включить Телепорт Восход"));
			if (cVar.TeleportEnable)
			{
				Draw->Scroll(171, POS(2), cVar.TeleportPoint, TpPoint, 2, (L"Выбирете точку для телепорта моста"));
			}
		}
		if (cVar.Fun_Info) {
			Draw->TextBox(171, POS(1), (L"Последнее обновление 05.08.20"));
			Draw->TextBox(171, POS(2), (L"Ivan Korepanov"));
		}
		Draw->PostRender();
	}
	return g_Hook->CDX11SwapChainFn(pSwapChain, SyncInterval, Flags);
}

int DllMain(void* HinstDll, int fdwReason, void* lpvReserved)
{
	switch (fdwReason)
	{
	case DLL_PROCESS_ATTACH:
		Beep(0x100, 600);
		g_Hook->Alloc(SSystemGlobalEnvironment::Singleton()->GetIRenderer()->m_pSwapChain, (uintptr_t)Present_Hooked);
	}
	return TRUE;
}