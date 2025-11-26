#pragma once
#include "Windows.h"
#include <iostream>
#include <chrono>
#include <string>


#pragma warning(disable: 4244)	// int to float
#pragma warning(disable: 4800)	// int to bool
#pragma warning(disable: 4838)  // narrowing conversion
#pragma warning(disable: 4996)  // POSIX names

#pragma warning(disable: 4309)	// int to bool

#pragma warning(disable: 4018)  // size_t 2 int
#define null NULL

#include "CMenuManager.h"
#include "CTimer.h"
#include "CCheat.h"
#include "GameVersion.h"

// game
#include "CPlayerPed.h"
#include "CMenuManager.h"
#include "CStats.h"
#include "CCamera.h"

#include "CMenuManager.h"
#include "CTimer.h"
#include "CStreaming.h"
#include "CPopulation.h"
#include "CWorld.h"
#include "CVehicle.h"
#include "CPager.h" // ? not used?
#include "CUserDisplay.h"
#include "CFileLoader.h"
#include "CSurfaceTable.h"
#include "CPed.h"
#include "CLines.h"
#include "CWeaponInfo.h"
#include "CDraw.h"
#include "CTheZones.h"
#include "CCollision.h"
#include "CModelInfo.h"
#include "CCutsceneMgr.h"
#include "CGarages.h"
#include "CPedType.h"
#include "CGame.h"
#include "CFileMgr.h"
#include "CReplay.h"
#include "CEntity.h"
#include "CTxdStore.h"
#include "RenderWare.h"
#include "RenderBuffer.h"


#include "ShapeHelper.h"
#include "Utils.hpp"
#include "PrintTex.hpp"
#include "SoundHelper.hpp"
#include "IniReader/Config.hpp"




// common.h
#define ARRAY_SIZE(array) (sizeof(array) / sizeof(array[0]))

#define Max(a,b) ((a) > (b) ? (a) : (b))
#define Min(a,b) ((a) < (b) ? (a) : (b))

// get mask for int & BIT(5)
#define BIT(num) (1<<(num))


#include "plugin.h"
using namespace plugin;

std::vector<HANDLE> g_threads;
Config* gpConfig = nullptr;





void DebugHandler()
{
	while (true)
	{
		Sleep(90);
		if ((GetAsyncKeyState(VK_F8) & 0x8000))
		{
		}
	}
}

DWORD CALLBACK DebugEntry(LPVOID)
{
	DebugHandler();
	return TRUE;
}

void StartThread()
{
	HANDLE threadHandle = CreateThread(NULL, 0, DebugEntry, NULL, 0, NULL);
	g_threads.push_back(threadHandle);
}

void StopAllThreads()
{
	for (HANDLE handle : g_threads)
	{
		TerminateThread(handle, 0);
		CloseHandle(handle);
	}
}


bool Check100Version()
{
	bool flag = IsGameVersion10en();
	if (!flag) { MboxSTD("This mod only 4 gta3 version 1.0!", "GTA3 Mod"); } // mbox
	return flag;
}







//--------CAPABILLITIES
auto CFont_PrintString = (void(__cdecl*)(float xstart, float ystart, uint16_t * s))0x500F50; // CFont::PrintString(x, y, text); print not corrctly
bool gbIsNeedMoveText = true;
void HK_CFont_PrintString(float x, float y, uint16_t* text) {
	if (gbIsNeedMoveText)
	{
		x -= SCREEN_COORD(147.0f); // 145.3f
		//x -= SCREEN_COORD_LEFT(147.0f); // 145.3f
		CFont_PrintString(x, y, text);
	}
	else { CFont_PrintString(x, y, text); }
}

// print mission name?

void InstallCompatibilityPatches()
{
	// DrawVehicleName
	CheckPatchByte(0x507598, 0xE8);
	CheckPatchByte(0x50763D, 0xE8);
	patch::RedirectCall(0x507598, HK_CFont_PrintString); // CHud::Draw
	patch::RedirectCall(0x50763D, HK_CFont_PrintString); // CHud::Draw

	// DrawZoneName [area]
	CheckPatchByte(0x5070FA, 0xE8);
	CheckPatchByte(0x50719F, 0xE8);
	patch::RedirectCall(0x5070FA, HK_CFont_PrintString); // CHud::Draw
	patch::RedirectCall(0x50719F, HK_CFont_PrintString); // CHud::Draw

	// WastedBustedText [not tested]
	CheckPatchByte(0x508F09, 0xE8);
	CheckPatchByte(0x508FA7, 0xE8);
	patch::RedirectCall(0x508F09, HK_CFont_PrintString); // CHud::Draw
	patch::RedirectCall(0x508FA7, HK_CFont_PrintString); // CHud::Draw

	// DrawMissionTitle
	CheckPatchByte(0x50A142, 0xE8);
	CheckPatchByte(0x50A1DC, 0xE8);
	patch::RedirectCall(0x50A142, HK_CFont_PrintString); // CHud::DrawAfterFade
	patch::RedirectCall(0x50A1DC, HK_CFont_PrintString); // CHud::DrawAfterFade
}







// max payne hud mod funcs
#define POS_SCENE_DBG_
#define POS_SCENE_DBG_ON_BUTTON
#define POS_SCENE_DBG_ON_BUTTON_BUTTON 'E'
#define DBG_FLOAT_VALS_
#define LEFT_MAX_PAYNE_
#define TIMER_LOERROR 1.3f // 1.0f
#define TIMER_HIERROR 3.0f // 1.0f

static RwTexDictionary* gptxd = nullptr;
#ifdef POS_SCENE_DBG
static RwTexDictionary* gpposdbgtxd = nullptr;
#endif
std::vector<RwTexture*> gvTexs;

#define LLLinkGetData(linkvar,type,entry) \
    ((type*)(((rw::uint8*)(linkvar))-offsetof(type,entry)))

// Have to be careful since the link might be deleted.
#define FORLIST(_link, _list) \
	for(rw::LLLink *_next = nil, *_link = (_list).link.next; \
	_next = (_link)->next, (_link) != (_list).end(); \
	(_link) = _next)


void LoadTex()
{
	if (gptxd) { RwTexDictionaryDestroy(gptxd); }
	gptxd = CFileLoader::LoadTexDictionary(GAME_PATH((char*)"MaxPayne1_Resources\\MaxPayne1_HUD_ByMaZaHaKa.txd")); // max, maxpayne, time, timefull
	//gptxd = CFileLoader::LoadTexDictionary(GAME_PATH((char*)"models\\MP1nu.txd")); // max, maxpayne, time, timefull
#ifdef POS_SCENE_DBG
	gpposdbgtxd = CFileLoader::LoadTexDictionary(GAME_PATH((char*)"models\\MP1_POSDBG.txd")); // scene
#endif
	//gptxd = CFileLoader::LoadTexDictionary(GAME_PATH((char*)"models\\despmemes.txd")); // dbg
	gvTexs = GetRwTexturesFromTxd(gptxd);
	//InitConsole();
	//std::cout << "size: " << gvTexs.size() << "\n";
}

#ifdef DBG_FLOAT_VALS
float dbgx1 = 1.0f;
float dbgy1 = 1.0f;

float dbgx2 = 1.0f;
float dbgy2 = 1.0f;
#endif

//Point PrintCenterPoint = Point(SCREEN_COORD_CENTER_X, SCREEN_COORD_CENTER_Y);
//Point PrintCenterPoint = Point(SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f);
//Point FrameSize = Point(SCREEN_WIDTH, SCREEN_HEIGHT);

// max bullet time vars
std::chrono::high_resolution_clock::time_point previousTime = std::chrono::high_resolution_clock::now();
float gfTimerBuffer1 = 0.0f; // hearbeat
float gfTimerBuffer2 = 0.0f; // regen bullettime


//#define TIMER_OFFSET 1.0f
float gfMaxTimerSecs = 15.0f;
float gfRemainingSecs = gfMaxTimerSecs; // 15.0f full timer 4 bullettime
bool bIsBulletTime = false;
bool bIsPressedBulletTimeHelperFlag = false;


// todo AusioUtils last filepath+isffx restart with new level on FrontendVolChange
bool gbLastIsSFX = false;
std::string gsLastAudioPath = "";

inline int GetGameVolumePercent(bool bSFX = false)
{ // FrontEndMenuManager MAX VOL 128
#define FRONTEND_AUDIO_MAX 127
	//InitConsole();
	//std::cout << "FrontEndMenuManager.m_nPrefsSfxVolume: " << FrontEndMenuManager.m_nPrefsSfxVolume << "\n";
	//std::cout << "FrontEndMenuManager.m_nPrefsMusicVolume: " << FrontEndMenuManager.m_nPrefsMusicVolume << "\n\n";
	//return 20;
	if (gpConfig && (!gpConfig->m_bUseSound)) { return 0; }
	int res = bSFX ? (FrontEndMenuManager.m_nPrefsSfxVolume * 100) / FRONTEND_AUDIO_MAX : (FrontEndMenuManager.m_nPrefsMusicVolume * 100) / FRONTEND_AUDIO_MAX;
	//std::cout << "bSFX:" << bSFX << " vol:" << res << "\n";
	return res;
#undef FRONTEND_AUDIO_MAX
}

void __stdcall HK_FrontendChangeSFX(uint8_t volume)
{
	// dont update vol because we in frontend and playing music. sfx not when FrontEndMenuManager.m_bMenuActive
	// we play in game sfx eith new volume. react vol only music in frontend
	//AudioUtils::SetPlaySyncPercentVolume(GetGameVolumePercent(true)); // config mute
}

void __stdcall HK_FrontendChangeMusic(uint8_t volume) 
{
	AudioUtils::SetPlaySyncPercentVolume(GetGameVolumePercent(false)); // config mute
}


inline void SetScaleMode(bool mode)
{
	if (mode)
	{
		CTimer::ms_fTimeScale = gpConfig ? gpConfig->m_fBulletTimeScale : 0.25f;
		AudioUtils::Play("MaxPayne1_Resources\\Audio\\Slomo_Start.ogg", GetGameVolumePercent(true));
	}
	else
	{
		CTimer::ms_fTimeScale = 1.0f;
		AudioUtils::Play("MaxPayne1_Resources\\Audio\\Slomo_End.ogg", GetGameVolumePercent(true));
	}
}


bool IsPlayerOnMission(bool onlyonactive_script = false) // active = buying home !!
{
	bool on_mission = false;
	if (onlyonactive_script) // only active
	{
		if (CTheScripts::IsPlayerOnAMission()) // mission
		{
			for (auto i = CTheScripts::pActiveScripts; i; i = i->m_pNext) // 
			{
				//if (i->m_bIsMission && i->m_bIsActive && !i->m_bIsExternal) { on_mission = true; break; }
				if (i->m_bIsMission && i->m_bIsActive) { on_mission = true; break; }
				//if (i->m_bIsMission) { return true; }
			}
		}
		//return on_mission;
	}
	else
	{
		// search on list our scripts?
		std::string snames[] = { /*"INTRO", "HEALTH",	"WANTED", "RC1", "RC2", "RC3", "RC4", "T4X4_1", "T4X4_2", "T4X4_3", "MAYHEM",
			"AMBULAN", "FIRETRU", "COPCAR", "TAXI",*/ "MEAT1", "MEAT2", "MEAT3", "MEAT4", "EIGHT", "LUIGI2", "LUIGI3", "LUIGI4",
			"LUIGI5", "JOEY1", "JOEY2", "JOEY3", "JOEY4", "JOEY5", "JOEY6", "TONI1", "TONI2", "TONI3", "TONI4", "TONI5", "FRANK1",
			"FRANK2", "FRANK21", "FRANK3", "FRANK4", "DIABLO1", "DIABLO2", "DIABLO3", "DIABLO4", "ASUKA1", "ASUKA2", "ASUKA3",
			"ASUKA4", "ASUKA5", "KENJI1", "KENJI2", "KENJI3", "KENJI4", "KENJI5", "RAY1", "RAY2", "RAY3",	"RAY4", "RAY5", "RAY6",
			"LOVE1", "LOVE2", "LOVE3", "YARD1", "YARD2", "YARD3", "YARD4", "LOVE4", "LOVE5", "LOVE6", "LOVE7", "ASUSB1", "ASUSB2",
			"ASUSB3", "HOOD1", "HOOD2", "HOOD3", "HOOD4", "HOOD5", "CAT1", };

		if (CTheScripts::IsPlayerOnAMission()) // mission
		{
			for (auto i = CTheScripts::pActiveScripts; i; i = i->m_pNext)
			{
				if (i->m_bIsMission/* && i->m_bIsActive*/) // ??? m_bIsActive false
				{
					for (const std::string& name : snames) { if (i->m_szName && std::strcmp(i->m_szName, ToLower(name).c_str()) == 0) { on_mission = true; break; } }
					if (on_mission) break;
				}
			}
		}
	}
	return on_mission;
}


bool
IsPlayerAsPassangerNow()
{
	CPlayerPed* pPlayer = FindPlayerPed();
	if (!pPlayer) { return false; }
	if (pPlayer->m_bInVehicle && pPlayer->m_pVehicle->m_pDriver != pPlayer) { return true; } // passanger?
	return false;
}

enum eWastedBustedState
{
	WBSTATE_PLAYING,
	WBSTATE_WASTED,
	WBSTATE_BUSTED,
	WBSTATE_FAILED_CRITICAL_MISSION,
};

bool
CheckWastedBustedPlayer() // return true if wasted/busted
{
	CPlayerInfo* pPlayerInfo = &CWorld::Players[CWorld::PlayerInFocus];
	if (!pPlayerInfo) { return false; }
	//CPlayerInfo::IsRestartingAfterDeath
	//CPlayerInfo::IsRestartingAfterArres
	return (pPlayerInfo->m_nPlayerState != eWastedBustedState::WBSTATE_PLAYING);
	//return ((pPlayerInfo->m_WBState == WBSTATE_WASTED) || (pPlayerInfo->m_WBState == WBSTATE_BUSTED));
}

bool
CheckWindowStateIsOpenedMaZaHaKa()
{
#define PSGLOBAL(var) (((psGlobalType *)(RsGlobal.ps))->var)
	//HWND window = ((psGlobalType *)(RsGlobal.ps))->window; // PSGLOBAL(window)
	HWND window = PSGLOBAL(window);
	HWND activeWindow = GetForegroundWindow();

	//bool IsMinimized = (IsIconic(window) != 0); // no used here
	bool IsActive = (window == activeWindow);
	return IsActive;
}

bool
IsPlayerPlaying(bool check_fading = true, bool check_cutscene_borders = true, bool check_passanger = true)
{ // CPlayerInfo::MakePlayerSafe(bool toggle)
	enum eGameState
	{
		GS_START_UP = 0,
		GS_INIT_LOGO_MPEG,
		GS_LOGO_MPEG,
		GS_INIT_INTRO_MPEG,
		GS_INTRO_MPEG,
		GS_INIT_ONCE,
		GS_INIT_FRONTEND,
		GS_FRONTEND,
		GS_INIT_PLAYING_GAME,
		GS_PLAYING_GAME,
	};

	CPlayerInfo* pPlayerInfo = &CWorld::Players[CWorld::PlayerInFocus];
	CPlayerPed* pPlayer = FindPlayerPed();
	uint32_t& gGameState = *(uint32_t*)0x8F5838; // re3 win.h crossplatforn.h
	if (!pPlayer || !pPlayerInfo) { return false; }

	if (CCutsceneMgr::ms_running) { return false; }
	if (gGameState != eGameState::GS_PLAYING_GAME) { return false; }
	// if (IsPlayerOnMission()) { return false; } // desp rando wanted
//#ifdef MAZAHAKA_FIX_BACKGROUND_APP_NO_HOLD_MOUSE 
	if (!CheckWindowStateIsOpenedMaZaHaKa()) { return false; }
	//#endif

		// pad? check
	if (FrontEndMenuManager.m_bMenuActive) { return false; }
	if (FrontEndMenuManager.m_bSaveMenuActive) { return false; }
	if (check_fading && TheCamera.m_bFading) { return false; }
	if (FrontEndMenuManager.m_bGameNotLoaded) { return false; }
	if (CheckWastedBustedPlayer()) { return false; }
	// FindPlayerVehicle() return true if player once sit in his car!!
	if (pPlayer->m_bInVehicle && (pPlayer->m_pVehicle->m_nVehicleClass == eVehicleType::VEHICLE_TRAIN)) { return false; } // pPlayer->m_pVehicle TRUE AFTER SIT IN CAR

	if (CGame::playingIntro) { return false; }
	if (check_cutscene_borders && TheCamera.m_bWideScreenOn) { return false; } // на катсценах чёрныё полоски
	//if (FrontEndMenuManager.m_nPrefsUseWideScreen) { return false; } // в настройках widescreen по default off FrontEndMenuManager.m_PrefsUseWideScreen CDraw::FindAspectRatio()

	//if(pPlayer->InVehicle() && pPlayer->m_pMyVehicle->pDriver != pPlayer) { return false; } // passanger?
	if (check_passanger && IsPlayerAsPassangerNow()) { return false; } // passanger?
	if (CReplay::Mode != eRaplayMode::MODE_RECORD) { return false; }
	//if (CReplay::IsPlayingBack()) { return false; }

	bool defaultgamesafeped =
		(true
			&& pPlayer->m_pWanted->m_nWantedFlags & (1 << (1)) // m_bIgnoredByEveryone
			&& pPlayer->m_nFlags.bBulletProof
			&& pPlayer->m_nFlags.bFireProof
			&& pPlayer->m_nFlags.bCollisionProof
			&& pPlayer->m_nFlags.bMeleeProof
			&& pPlayer->m_nFlags.bOnlyDamagedByPlayer
			&& pPlayer->m_nFlags.bExplosionProof
			&& !(pPlayer->m_bCanBeDamaged)
			);
	if (defaultgamesafeped) { return false; }
	// on true safe
	// m_pPed->bBulletProof = true;
	// m_pPed->bFireProof = true;
	// m_pPed->bCollisionProof = true;
	// m_pPed->bMeleeProof = true;
	// m_pPed->bOnlyDamagedByPlayer = true;
	// m_pPed->bExplosionProof = true;
	// m_pPed->m_bCanBeDamaged = false;
	return true;
}


// old ver
//bool IsPlayer()
//{ // CPlayerInfo::MakePlayerSafe(bool toggle)
//	CPlayerPed* pPlayer = FindPlayerPed();
//	if (!pPlayer) { return false; }
//	//if (CCutsceneMgr::ms_running) { return false; }
//	//if (IsPlayerOnMission()) { return false; } // desp rando wanted
//	if (FrontEndMenuManager.m_bMenuActive) { return false; }
//	if (TheCamera.m_bFading) { return false; }
//	if (FrontEndMenuManager.m_bGameNotLoaded) { return false; }
//	if (CReplay::Mode != eRaplayMode::MODE_RECORD) { return false; }
//	bool defaultgamesafeped = (true
//		&& pPlayer->m_pWanted->m_nWantedFlags & (1 << (1)) // m_bIgnoredByEveryone
//		&& pPlayer->m_nFlags.bBulletProof
//		&& pPlayer->m_nFlags.bFireProof
//		&& pPlayer->m_nFlags.bCollisionProof
//		&& pPlayer->m_nFlags.bMeleeProof
//		&& pPlayer->m_nFlags.bOnlyDamagedByPlayer
//		&& pPlayer->m_nFlags.bExplosionProof
//		&& !(pPlayer->m_bCanBeDamaged)
//		);
//	if (defaultgamesafeped) { return false; }
//	// on true safe
//	//m_pPed->bBulletProof = true;
//	//m_pPed->bFireProof = true;
//	//m_pPed->bCollisionProof = true;
//	//m_pPed->bMeleeProof = true;
//	//m_pPed->bOnlyDamagedByPlayer = true;
//	//m_pPed->bExplosionProof = true;
//	//m_pPed->m_bCanBeDamaged = false;
//	return true;
//}

bool gbSwitchMenuFlag = false;
float oldplayerhp = -1.0f;
// todo death music
// todo hook fronted volume change
// todo not play if game window no active
void OnDrawMPHUD()
{
	CPlayerPed* pPlayer = FindPlayerPed();
	if (!pPlayer) { return; }
	//if (FrontEndMenuManager.m_bMenuActive) { AusioUtils::StopCurrentStream(); return; } // not calling OnDrawMPHUD on menu 
	if (gbSwitchMenuFlag) { gbSwitchMenuFlag = false; AudioUtils::StopCurrentStream(); }
	if (!gptxd || (gvTexs.size() == 0)) { return; }
	if (CReplay::Mode != eRaplayMode::MODE_RECORD) { return; }
	if (oldplayerhp < 0.0f) { oldplayerhp = pPlayer->m_fHealth; } // init

	//--calc fps [maybe CTimer?]
	std::chrono::high_resolution_clock::time_point currentTime = std::chrono::high_resolution_clock::now();
	std::chrono::duration<float> deltaTime = std::chrono::duration_cast<std::chrono::duration<float>>(currentTime - previousTime);
	previousTime = currentTime;


	Point PrintCenterPoint = Point(SCREEN_COORD_CENTER_X, SCREEN_COORD_CENTER_Y);
	Point FrameSize = Point(SCREEN_WIDTH, SCREEN_HEIGHT);

#ifdef DBG_FLOAT_VALS
	bool sl = false;
	if ((GetAsyncKeyState(VK_SHIFT) & 0x8000) && (GetAsyncKeyState('X') & 0x8000)) { dbgx1 += (GetAsyncKeyState(VK_CONTROL) & 0x8000) ? 1.0f : 0.1f; sl = true; }
	else if ((GetAsyncKeyState('X') & 0x8000)) { dbgx1 -= (GetAsyncKeyState(VK_CONTROL) & 0x8000) ? 1.0f : 0.1f; sl = true; }

	if ((GetAsyncKeyState(VK_SHIFT) & 0x8000) && (GetAsyncKeyState('Y') & 0x8000)) { dbgy1 += (GetAsyncKeyState(VK_CONTROL) & 0x8000) ? 1.0f : 0.1f; sl = true; }
	else if ((GetAsyncKeyState('Y') & 0x8000)) { dbgy1 -= (GetAsyncKeyState(VK_CONTROL) & 0x8000) ? 1.0f : 0.1f; sl = true; }


	if ((GetAsyncKeyState(VK_SHIFT) & 0x8000) && (GetAsyncKeyState('Z') & 0x8000)) { dbgx2 += (GetAsyncKeyState(VK_CONTROL) & 0x8000) ? 1.0f : 0.1f; sl = true; }
	else if ((GetAsyncKeyState('Z') & 0x8000)) { dbgx2 -= (GetAsyncKeyState(VK_CONTROL) & 0x8000) ? 1.0f : 0.1f; sl = true; }

	if ((GetAsyncKeyState(VK_SHIFT) & 0x8000) && (GetAsyncKeyState('C') & 0x8000)) { dbgy2 += (GetAsyncKeyState(VK_CONTROL) & 0x8000) ? 1.0f : 0.1f; sl = true; }
	else if ((GetAsyncKeyState('C') & 0x8000)) { dbgy2 -= (GetAsyncKeyState(VK_CONTROL) & 0x8000) ? 1.0f : 0.1f; sl = true; }
	if (sl) { Sleep(90); }

	InitConsole();
	std::cout << "x1: " << dbgx1 << " y1: " << dbgy1 << "\n";
	std::cout << "x2: " << dbgx2 << " y2: " << dbgy2 << "\n";
	std::cout << "\n";
#endif

	//InitConsole();
	//std::cout << "OnDrawMPHUD()" << "\n";
	//std::cout << "x: " << PrintCenterPoint.x << " y: " << PrintCenterPoint.y << "\n";

	//if ((GetAsyncKeyState('R') & 0x8000)) { PrintRotatedTex(GetRandomTex(gvTexs), PrintCenterPoint, 0.0f, 1.0f, 1.0f, &FrameSize); }
	//if ((GetAsyncKeyState('R') & 0x8000)) { PrintRotatedTex(gvTexs[0], PrintCenterPoint, 0.0f, 1.3f, 1.2f); }

	// SCREEN_COORD_RIGHT  x
	// SCREEN_COORD_BOTTOM y
#ifdef POS_SCENE_DBG
	Point POS_SCENE_DBGPrintCenterPoint = Point(SCREEN_COORD_CENTER_X, SCREEN_COORD_CENTER_Y);
	//if (gpposdbgtxd) { PrintRotatedTex(GetRwTexturesFromTxd(gpposdbgtxd)[0], POS_SCENE_DBGPrintCenterPoint, 0.0f, 1.0f, 1.0f); }
#ifdef POS_SCENE_DBG_ON_BUTTON
	if (gpposdbgtxd && ((GetAsyncKeyState(POS_SCENE_DBG_ON_BUTTON_BUTTON) & 0x8000))) { PrintRotatedTexYval(GetRwTexturesFromTxd(gpposdbgtxd)[0], POS_SCENE_DBGPrintCenterPoint, 0.0f, 1.0f, 1.0f, nullptr, 1.0f); }
#else
	if (gpposdbgtxd) { PrintRotatedTexYval(GetRwTexturesFromTxd(gpposdbgtxd)[0], POS_SCENE_DBGPrintCenterPoint, 0.0f, 1.0f, 1.0f, nullptr, 1.0f); }
#endif
#endif

	// debug
	//if ((GetAsyncKeyState(VK_SHIFT) & 0x8000) && (GetAsyncKeyState('R') & 0x8000)) { gfRemainingSecs = 0.0f; }
	//else if ((GetAsyncKeyState('R') & 0x8000)) { gfRemainingSecs = gfMaxTimerSecs; }
	//if (GetAsyncKeyState('R') & 0x8000) { pPlayer->m_fHealth = 75.0f; gfRemainingSecs = gfMaxTimerSecs; }
	//InitConsole();
	//std::cout << "rep: " << (int)CReplay::Mode << "\n";
	//std::cout << "IsPlayer: " << IsPlayer() << "\n";

	// switch mode INI?
	bool IniKey1Pressed = (gpConfig && (gpConfig->m_iVKeyHandler1 != -1) && (GetAsyncKeyState(gpConfig->m_iVKeyHandler1) & 0x8000));
	bool IniKey2Pressed = (gpConfig && (gpConfig->m_iVKeyHandler2 != -1) && (GetAsyncKeyState(gpConfig->m_iVKeyHandler2) & 0x8000));

	bool shiftPressed = (GetAsyncKeyState(VK_SHIFT) & 0x8000); // run bind
	bool rButtonPressed = (GetAsyncKeyState(VK_RBUTTON) & 0x8000); // aim bind
	//bool IsCanStartBullet = !bIsBulletTime;
	//if (((shiftPressed && rButtonPressed && !bIsBulletTime) || ((shiftPressed || rButtonPressed) && bIsBulletTime)) && !bIsPressedBulletTimeHelperFlag)
	//if ((shiftPressed || rButtonPressed) && !bIsPressedBulletTimeHelperFlag)
	//if (rButtonPressed && !bIsPressedBulletTimeHelperFlag)
	bool PressingRule1 = (IniKey1Pressed || IniKey2Pressed);
	bool PressingRule2 = ((!gpConfig) && rButtonPressed);
	if ((PressingRule1 || PressingRule2) && !bIsPressedBulletTimeHelperFlag) // ini settings or VK_RBUTTON
	{
		bIsPressedBulletTimeHelperFlag = true;
		if (!(!bIsBulletTime && (gfRemainingSecs <= 0.0f)))
		{
			bIsBulletTime = !bIsBulletTime;
			if (!bIsBulletTime) { gfTimerBuffer1 = 0.0f; } // мы выключили bullettime и ещё есть время в часах
			else { gfTimerBuffer1 = 1.0f; } // мы включили bullettime и я ускорил время ожидания первого биения
			SetScaleMode(bIsBulletTime);
		}
		//if (!bIsBulletTime && gfRemainingSecs > 0.0f) { bIsBulletTime = true; SetScaleMode(bIsBulletTime); }
		//else if (bIsBulletTime) { SetScaleMode(bIsBulletTime); }
	}
	//else if (!(shiftPressed || rButtonPressed)) { bIsPressedBulletTimeHelperFlag = false; }
	else if (!(PressingRule1 || PressingRule2)) { bIsPressedBulletTimeHelperFlag = false; }


	// update bullettime timer
	//if (!DKSleep(deltaTime.count(), 3, gfTimerBuffer1)) { return; }
	// переменые глобальные
	//float gfMaxTimerSecs = 15.0f;
	//float gfTotalSecs = gfMaxTimerSecs;
	// if total перевалил то выключить 	bIsBulletTime = false; SetScaleMode(bIsBulletTime);
	if (bIsBulletTime) {
		gfRemainingSecs -= deltaTime.count();
		if (gfRemainingSecs <= 0.0f) {
			bIsBulletTime = false;
			gfRemainingSecs = 0.0f;
			gfTimerBuffer1 = 0.0f;
			SetScaleMode(bIsBulletTime);
		}
	}
	else { // regen timer
		bool IsPlayerCanPlay = IsPlayerPlaying();
		if (IsPlayerCanPlay && (gfRemainingSecs < gfMaxTimerSecs)) // player can play and need regen
		{
			if (DKSleep(deltaTime.count(), 0.1f, gfTimerBuffer2)) // true когда закончилось
			{
				gfRemainingSecs += 0.05f;
			}
		}
		else if (IsPlayerCanPlay) { gfRemainingSecs = gfMaxTimerSecs; }
	}

	// play heart audio
	//if (!AusioUtils::IsSomthingPlaying())
	//{
	//	if (!DKSleep(deltaTime.count(), 3, gfTimerBuffer1)) { return; } // задержка прокрута
	//}
	if (bIsBulletTime/* && (!AusioUtils::IsSomthingPlaying())*/)
	{
		if (DKSleep(deltaTime.count(), 3.0f, gfTimerBuffer1)) // true когда закончилось
		{
			AudioUtils::Play("MaxPayne1_Resources\\Audio\\slomo_heartbeat.ogg", GetGameVolumePercent(true));
		}
	}

	// if player damaged add time [DSEP]
	if (oldplayerhp > pPlayer->m_fHealth)
	{ // мы получили урон
		if ((gfRemainingSecs < gfMaxTimerSecs)) // нужно ли добавить время
		{
			gfRemainingSecs += 1.0f;
			if ((gfRemainingSecs > gfMaxTimerSecs)) { gfRemainingSecs = gfMaxTimerSecs; }
		}
		if (pPlayer->m_fHealth <= 0.0f) { AudioUtils::Play("MaxPayne1_Resources\\Audio\\max_death.ogg", GetGameVolumePercent(true)); }
	}
	oldplayerhp = pPlayer->m_fHealth;


	//https://github.com/DK22Pac/plugin-sdk/blob/master/examples/Speedometer/Main.cpp
#ifdef LEFT_MAX_PAYNE
	// todo right
	//Point MaximPos = Point(SCREEN_COORD_LEFT(68.0f), SCREEN_COORD_TOP(113.0f));
	//Point TimerPos = Point(SCREEN_COORD_LEFT(145.3f), SCREEN_COORD_TOP(69.4f));
#else

	//desp
	//Point MaximPos = Point(SCREEN_COORD_RIGHT(108.8f), SCREEN_COORD_TOP(150.1f));
	//Point TimerPos = Point(SCREEN_COORD_RIGHT(184.1f), SCREEN_COORD_TOP(110.5f));

	// my bugly
	//Point MaximPos = Point(SCREEN_COORD_RIGHT(109.0f), SCREEN_COORD_TOP(-67.5f));
	//Point TimerPos = Point(SCREEN_COORD_RIGHT(184.5f), SCREEN_COORD_TOP(-31.5f));

	Point MaximPos = Point(SCREEN_COORD_RIGHT(109.0f), SCREEN_COORD_TOP(150.1f));
	Point TimerPos = Point(SCREEN_COORD_RIGHT(184.5f), SCREEN_COORD_TOP(110.5f));
#endif

	float fpain = 100.0f - pPlayer->m_fHealth; // FULL100 - CURRHP = DRAWHP(pain)
	float fbullettime_time = gfRemainingSecs; // default full time 15sec

	bool IsPlayerCanPlay = IsPlayerPlaying(false, false);

	if (IsPlayerCanPlay)
	{
		// draw empty default tex
		PrintRotatedTexYval(GetRwTextureByName(gptxd, "max"), MaximPos, 0.0f, 2.1f, 1.7f, nullptr, 1.0f, gpConfig ? gpConfig->m_fMaxBGTransparent : 0.5f);
		PrintRotatedTexYval(GetRwTextureByName(gptxd, "time"), TimerPos, 0.0f, 2.9f, 1.9f, nullptr, 1.0f, gpConfig ? gpConfig->m_fTimerBGTransparent : 1.0f);

		// draw values
		float pain_val = fpain / 100.0f; // 100max 0-1 1 is full
		//float fbullettime_time_val = (fbullettime_time + TIMER_ERROR) / (gfMaxTimerSecs + TIMER_ERROR); // 15max 0-1 1 is full
		float fbullettime_time_val = (fbullettime_time + TIMER_LOERROR) / (gfMaxTimerSecs + TIMER_HIERROR); // 15max 0-1 1 is full
		PrintRotatedTexYval(GetRwTextureByName(gptxd, "maxpayne"), MaximPos, 0.0f, 2.1f, 1.7f, nullptr, pain_val, gpConfig ? gpConfig->m_fMaxTransparent : 1.0f);
		if (bIsBulletTime) { PrintRotatedTexYval(GetRwTextureByName(gptxd, "timefull"), TimerPos, 0.0f, 2.9f, 1.9f, nullptr, fbullettime_time_val, gpConfig ? gpConfig->m_fTimerTransparent : 0.9f); }
		else { PrintRotatedTexYval(GetRwTextureByName(gptxd, "timefullnorun"), TimerPos, 0.0f, 2.9f, 1.9f, nullptr, fbullettime_time_val, gpConfig ? gpConfig->m_fTimerTransparent : 0.9f); }
	}
}



//================================RADAR========================//
// Values for screen space
#define RADAR_LEFT (40.0f)
#define RADAR_BOTTOM (47.0f)
/*
	broken since forever, someone tried to fix size for 640x512(PAL)
		http://aap.rockstarvision.com/pics/gta3/ps2screens/gta3_interface.jpg
	but failed:
		http://aap.rockstarvision.com/pics/gta3/artwork/gta3_artwork_16.jpg
	most likely the guy used something like this:
		int y = 82 * (640.0/512.0)/(640.0/480.0);
		int x = y * (640.0/512.0);
*/
#define RADAR_WIDTH (94.0f)
#define RADAR_HEIGHT (76.0f)
CRGBA RADARDISC_COLOR(0, 0, 0, 255);

enum eSprites
{
	HUD_FIST,
	HUD_BAT,
	HUD_PISTOL,
	HUD_UZI,
	HUD_SHOTGUN,
	HUD_AK47,
	HUD_M16,
	HUD_SNIPER,
	HUD_ROCKET,
	HUD_FLAME,
	HUD_MOLOTOV,
	HUD_GRENADE,
	HUD_DETONATOR,
	HUD_RADARDISC = 15,
	HUD_PAGER = 16,
	HUD_SITESNIPER = 20,
	HUD_SITEM16,
	HUD_SITEROCKET,
	NUM_HUD_SPRITES,
};

void CRect_Translate(CRect* rect, float x, float y)
{
	if (!rect) { return; }
	rect->left += x;
	rect->right += x;
	rect->bottom += y;
	rect->top += y;
}

void CRect_Grow(CRect* rect, float r)
{
	if (!rect) { return; }
	rect->left -= r;
	rect->right += r;
	rect->top -= r;
	rect->bottom += r;
}

void CRect_Grow(CRect* rect, float l, float r)
{
	if (!rect) { return; }
	rect->left -= l;
	rect->top -= l;
	rect->right += r;
	rect->bottom += r;
}

void CRect_Grow(CRect* rect, float l, float r, float t, float b)
{
	if (!rect) { return; }
	rect->left -= l;
	rect->top -= t;
	rect->right += r;
	rect->bottom += b;
}

//void __stdcall HK_DrawRadDisc()
//{
//	//CRect rect(SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_COORD_RIGHT(SCREEN_SCALE_X(RADAR_WIDTH)), SCREEN_COORD_BOTTOM(SCREEN_SCALE_Y(RADAR_HEIGHT)));
//	CRect rect(0.0f, SCREEN_HEIGHT, SCREEN_COORD_LEFT(SCREEN_SCALE_X(RADAR_WIDTH)), SCREEN_COORD_BOTTOM(SCREEN_SCALE_Y(RADAR_HEIGHT)));
//	CRect_Translate(&rect, (RADAR_LEFT),  -(RADAR_BOTTOM + RADAR_HEIGHT));
//
//	//CRect rect(SCREEN_COORD_RIGHT(RADAR_WIDTH), SCREEN_COORD_BOTTOM(RADAR_HEIGHT), 0.0f, 0.0f);
//	//rect.Translate(SCREEN_SCALE_X_FIX(RADAR_LEFT), SCREEN_SCALE_FROM_BOTTOM(RADAR_BOTTOM + RADAR_HEIGHT));
//
//	//CRect_Translate(&rect, (RADAR_LEFT), (RADAR_BOTTOM + RADAR_HEIGHT));
//	//CRect_Translate(&rect, SCREEN_WIDTH - SCREEN_COORD_RIGHT(RADAR_LEFT) - SCREEN_COORD_RIGHT(RADAR_WIDTH), SCREEN_COORD_BOTTOM(RADAR_BOTTOM + RADAR_HEIGHT));
//
//	//CRect_Grow(&rect, SCREEN_COORD_RIGHT(4.0f), SCREEN_COORD_RIGHT(4.0f), SCREEN_COORD_BOTTOM(4.0f), SCREEN_COORD_BOTTOM(4.0f));
//	//CRect_Grow(&rect, 4.0f);
//	//rect = CRect(1920, 1080, 0, 0);
//	CSprite2d* Sprites = (CSprite2d*)0x95CB9C;
//	Sprites[HUD_RADARDISC].Draw(rect, RADARDISC_COLOR);
//}

#define X_OFFSET ((1558.5f * SCREEN_WIDTH) / 1920) // получен 1558 при 1920*1080

void __fastcall HK_CSprite2d_Draw(void* ecx, void* edx, CRect* rect, CRGBA* col)
{
	//float rdlen = rect->right - rect->left;
	//rect->left = (SCREEN_WIDTH - rect->left) - rdlen;
	//rect->right = (SCREEN_WIDTH - rect->right) + rdlen;

	/*rect->left = SCREEN_WIDTH - rect->left;
	rect->right = SCREEN_WIDTH - rect->right;
	float swap_buff = rect->left;
	rect->left = rect->right;
	rect->right = swap_buff;*/
	rect->left += X_OFFSET;
	rect->right += X_OFFSET;

	((void(__thiscall*)(CSprite2d* _this, CRect* rect, CRGBA* col))0x51EDF0)((CSprite2d*)ecx, rect, col); // CSprite2d::Draw
}

void __cdecl HK_CRadar_TransformRadarPointToScreenSpace(CVector2D* out, CVector2D* in)
{
	//in->x = in->y = 0;
	//in->x -= 40;
	((void(__cdecl*)(CVector2D* out, CVector2D* in))0x4A5040)(out, in); // CRadar::TransformRadarPointToScreenSpace
	out->x += X_OFFSET;
	//out->x += 1558.5f; // 1920
	//out->x = (SCREEN_WIDTH - RADAR_LEFT - RADAR_WIDTH);
	//out->x = SCREEN_COORD_RIGHT(out->x);
}

void PatchRadarPos()
{

	//plugin::patch::Nop(0x508392, 0x508499 - 0x508392); // CHud::Draw raddisc
	//plugin::patch::RedirectCall(0x508392, HK_DrawRadDisc);
	plugin::patch::RedirectCall(0x508494, HK_CSprite2d_Draw);

	//CRadar::TransformRadarPointToScreenSpace
	plugin::patch::RedirectCall(0x4A436D, HK_CRadar_TransformRadarPointToScreenSpace); // PLAYER
	plugin::patch::RedirectCall(0x4A444A, HK_CRadar_TransformRadarPointToScreenSpace); // N
	plugin::patch::RedirectCall(0x4A45B4, HK_CRadar_TransformRadarPointToScreenSpace); // SAVEHOUSE
	plugin::patch::RedirectCall(0x4A4785, HK_CRadar_TransformRadarPointToScreenSpace); // PESTIK
	plugin::patch::RedirectCall(0x4A49C7, HK_CRadar_TransformRadarPointToScreenSpace);
	plugin::patch::RedirectCall(0x4A4B91, HK_CRadar_TransformRadarPointToScreenSpace); // метки миссии
	plugin::patch::RedirectCall(0x4A6928, HK_CRadar_TransformRadarPointToScreenSpace); // позиция
	plugin::patch::RedirectCall(0x4A6A8F, HK_CRadar_TransformRadarPointToScreenSpace); // странный треугольник
	plugin::patch::RedirectCall(0x4A6B12, HK_CRadar_TransformRadarPointToScreenSpace);

}



void OnInject()
{
	if (!Check100Version()) { EXIT_F(); return; } // return ??
	gpConfig = new Config("MaxPayneHUD.ini");
	if (!gpConfig->IniParse()) { std::cout << "!Ini parsed! Error!!" << "\n"; return; }
	AudioUtils::SetAudioGameHandlersPatch();
	AudioUtils::SetOnFrontendChangeSFXCB(HK_FrontendChangeSFX);
	AudioUtils::SetOnFrontendChangeMusicCB(HK_FrontendChangeMusic);
	//else { gpConfig->DebugValues(); } // tmp
	//InitConsole();
	//StartThread();
#ifdef LEFT_MAX_PAYNE
	InstallCompatibilityPatches();
#else
	PatchRadarPos();
#endif
	//DisableHud();
}

void OnStart() // once
{
	LoadTex();
}

void OnEachStartNewGame()
{

}

void OnEachReStartGame() // not hooked!
{

}


void drawHudEvent()
{
	OnDrawMPHUD();
}


bool bIsInitedAudio = false;
void drawMenuEvent()
{
	if (!bIsInitedAudio)
	{
		//AusioUtils::Init_SoundSystem("MaxPayne1_Resources\\Audio");
		//AusioUtils::Init_SoundSystem(); // not need. AusioUtils::Play auto check init
		bIsInitedAudio = true;
	}
	if (!gbSwitchMenuFlag) { AudioUtils::StopCurrentStream(); if (gpConfig && gpConfig->m_bPlayMainThemeInMenu) { AudioUtils::Play("MaxPayne1_Resources\\Audio\\max_theme.ogg", GetGameVolumePercent(false)); } }
	gbSwitchMenuFlag = true;
}


void shutdownRwEvent()
{
	//StopAllThreads();
	//FreeBass(); // lock game TODO
}



bool initRwEventFIX = false;
class gta3_MaxPayneHUD {
public:
	gta3_MaxPayneHUD() {
		// Добавьте здесь код инициализации плагина
		OnInject();

		Events::initGameEvent += [] { // инит, первый лоад сейва или каждый new game
			if (!initRwEventFIX)  // adapter to initRwEvent
			{
				initRwEventFIX = true;
				//---1st init
				//StartEntryThread();
				OnStart();
			}

		};

		Events::menuDrawingEvent += [] { drawMenuEvent(); };
		Events::drawHudEvent += [] { drawHudEvent(); }; // онли 1.0
		//drawHudEventBefore += [] { drawHudEvent(); };
		//Events::shutdownRwEvent += [] {};
	}
	~gta3_MaxPayneHUD() { shutdownRwEvent(); }

} _gta3_MaxPayneHUD;