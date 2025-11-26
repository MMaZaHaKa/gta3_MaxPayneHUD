#pragma once
#include "Windows.h"
#include <iostream>
#include <random>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>
#include <set> 

//#include "TXD/ShapeHelper.h"

// game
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
#include "CTheZones.h"
#include "CDraw.h"
#include "CCollision.h"
#include "CModelInfo.h"
#include "CGarages.h"
#include "CPedType.h"
#include "CFileMgr.h"
#include "CEntity.h"
#include "CTxdStore.h"
#include "RenderWare.h"
#include "RenderBuffer.h"
//#include "GTA3_ADDITIONAL.hpp"


//--scripts
#include "CTheScripts.h"
#include "CRunningScript.h"
#include <extensions\ScriptCommands.h>
#include <extensions\scripting\ScriptCommandNames.h> // !!!!!!!!!!!!!!
#include "eScriptCommands.h"


#include "ePedModel.h"
#include "eVehicleModel.h"


#include "plugin.h"
using namespace plugin;


#define RAND_MT19937
//#define RAND_SRAND


#define DEFAULT_ASPECT_RATIO (4.0f/3.0f)
#define DEFAULT_VIEWWINDOW (0.7f)

//#define SCREEN_ASPECT_RATIO (CDraw::())
//#define SCREEN_VIEWWINDOW (tan(DEGTORAD(CDraw::GetScaledFOV() * 0.5f)))

#define SCREEN_SCALE_AR(a) ((a) * DEFAULT_ASPECT_RATIO / SCREEN_ASPECT_RATIO)

#define DEFAULT_SCREEN_WIDTH  (640)
#define DEFAULT_SCREEN_HEIGHT (480)
#define SCREEN_STRETCH_X(a)   ((a) * (float) SCREEN_WIDTH / DEFAULT_SCREEN_WIDTH)
#define SCREEN_STRETCH_Y(a)   ((a) * (float) SCREEN_HEIGHT / DEFAULT_SCREEN_HEIGHT)
#define SCREEN_SCALE_X(a) (SCREEN_STRETCH_X(a))
#define SCREEN_SCALE_Y(a) SCREEN_STRETCH_Y(a)



// common.h
#define ARRAY_SIZE(array) (sizeof(array) / sizeof(array[0]))

#define Max(a,b) ((a) > (b) ? (a) : (b))
#define Min(a,b) ((a) < (b) ? (a) : (b))

// get mask for int & BIT(0)
#define BIT(num) (1<<(num))


enum StreamFlags
{
	STREAMFLAGS_DONT_REMOVE = 0x01,
	STREAMFLAGS_SCRIPTOWNED = 0x02,
	STREAMFLAGS_DEPENDENCY = 0x04,	// Is this right?
	STREAMFLAGS_PRIORITY = 0x08,
	STREAMFLAGS_NOFADE = 0x10,

	STREAMFLAGS_CANT_REMOVE = STREAMFLAGS_DONT_REMOVE | STREAMFLAGS_SCRIPTOWNED,
	STREAMFLAGS_KEEP_IN_MEMORY = STREAMFLAGS_DONT_REMOVE | STREAMFLAGS_SCRIPTOWNED | STREAMFLAGS_DEPENDENCY,
};

enum eRaplayMode {
	MODE_RECORD = 0, // playing game
	MODE_PLAYBACK = 1
};

void MboxSTD(std::string msg, std::string title);

// пример проверки
//CheckPatchByte(0x507598, 0xE8);
//patch::RedirectCall(0x507598, HK_CFont_PrintString); // CHud::Draw
bool CheckPatchByte(int address, int8_t in_bin)
{
	if (plugin::patch::GetChar(address) != in_bin) { MboxSTD("Wrong Patch address: 0x" + std::to_string(address), "GTA3"); return false; }
	return true;
}

bool FolderExists(std::string& folderPath)
{
	struct stat info;
	if (stat(folderPath.c_str(), &info) != 0) { return false; }
	return (info.st_mode & S_IFDIR) != 0;
}

bool FileExists(std::string& filePath) {
	std::ifstream file(filePath);
	return file.good();
}


int GetModelIndex(CEntity* pEntity) // lol
{
	if (!pEntity) { return -1; }
	return (pEntity->m_nModelIndex);
}

std::string GetModelName(CEntity* pEntity)
{
	if (!pEntity) { return ""; }
	return (CModelInfo::ms_modelInfoPtrs[pEntity->m_nModelIndex]->m_szName); // +".txd" ?
}

std::string GetModelTxdSlotName(CEntity* pEntity)
{
	if (!pEntity) { return ""; }
	return (CTxdStore::GetTxdName(CModelInfo::ms_modelInfoPtrs[pEntity->m_nModelIndex]->m_nTxdIndex)); // +".txd" ?
}




void DisableHud() // 1.0
{
	// 0x48E0E0 Render2dStuff
	// 0x5052A0 CHud::Draw()
	// 0x5052EE CHud::Draw() return;
	plugin::patch::Nop(0x5052AA, 2 + 5); // push 1. call
	plugin::patch::RedirectJump(0x5052AA, (void*)0x5052EE); // // re3 draw hud 	if (CReplay::IsPlayingBack())	return;
}


void EnableHud() // 1.0
{
	plugin::patch::SetShort(0x5052AA, 0x016A); // push 1
	plugin::patch::SetChar(0x5052AA + 2, 0xE8); // call
	plugin::patch::SetInt(0x5052AA + 2 + 1, 0xFFF8DCAF); // AF DC F8 FF
}




CWeaponInfo* GetPlayerCurrentWeaponInfo()
{
	if (!FindPlayerPed()) { return nullptr; }
	CWeaponInfo* info = CWeaponInfo::GetWeaponInfo(FindPlayerPed()->m_aWeapons[FindPlayerPed()->m_nCurrentWeapon].m_eWeaponType);
	return info;
}

int32_t GetPlayerCurrentWeaponType()
{
	//if (!FindPlayerPed()) { return eWeaponType::WEAPONTYPE_UNARMED; }
	if (!FindPlayerPed()) { return eWeaponType::WEAPONTYPE_UNARMED; }
	//int32_t WeaponType = FindPlayerPed()->m_aWeapons[FindPlayerPed()->m_nCurrentWeapon].m_eWeaponType;
	return FindPlayerPed()->m_aWeapons[FindPlayerPed()->m_nCurrentWeapon].m_eWeaponType;
}


//-----
bool IsWeaponPistol()
{
	if (!FindPlayerPed()) { return false; }
	return (GetPlayerCurrentWeaponType() == WEAPONTYPE_COLT45);
}

bool IsWeaponUziPlayer()
{
	if (!FindPlayerPed()) { return false; }
	return (GetPlayerCurrentWeaponType() == WEAPONTYPE_UZI);
}

bool IsWeaponAK47Player()
{
	if (!FindPlayerPed()) { return false; }
	return (GetPlayerCurrentWeaponType() == WEAPONTYPE_AK47);
}

bool IsWeaponM16Player()
{
	if (!FindPlayerPed()) { return false; }
	return (GetPlayerCurrentWeaponType() == WEAPONTYPE_M16);
}


bool IsUnArmedPlayer()
{
	if (!FindPlayerPed()) { return false; }
	return (GetPlayerCurrentWeaponType() == WEAPONTYPE_UNARMED);
}
//-----





//----RW
//RwGlobals*& lRwEngineInstance = *(RwGlobals**)0x661228; // RenderWare.h
void* RwMalloc(size_t size) { return RwEngineInstance->memoryFuncs.rwmalloc(size); } // , 0 ??
void* RwCalloc(size_t numObj, size_t sizeObj) {
	void* mem = RwMalloc(numObj * sizeObj);
	if (mem)
		memset(mem, 0, numObj * sizeObj);
	return mem;
}
void RwFree(void* mem) { RwEngineInstance->memoryFuncs.rwfree(mem); }




//------------------------------------------------------------------
static bool gbIsConsoleOpened = false;
HANDLE InitConsole() // with proto
{
	//gbIsConsoleOpened = true; // tmp disable
	AllocConsole();

	//SetConsoleOutputCP(866);
	setlocale(LC_ALL, "Russian");
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);


	freopen("CONIN$", "r", stdin);
	freopen("CONOUT$", "w", stdout);

	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN);

	return hConsole;
}

//void LeaveConsole(HANDLE hConsole = nullptr)
void LeaveConsole(HANDLE hConsole) // with proto
{
	if (hConsole != nullptr) { SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE); } // Reset to default color
	FreeConsole();
}

void Mbox(const char* msg, const char* title)
{
	MessageBoxA(HWND_DESKTOP, msg, title, MB_SYSTEMMODAL | MB_ICONWARNING);
}

//void MboxSTD(const std::string& msg, const std::string& title = "title")
void MboxSTD(std::string msg, std::string title)
{
	MessageBoxA(HWND_DESKTOP, msg.c_str(), title.c_str(), MB_SYSTEMMODAL | MB_ICONWARNING);
}
void EXIT_F()
{
	ExitProcess(EXIT_FAILURE);
}
void EXIT_S()
{
	ExitProcess(EXIT_SUCCESS);
}
void RaiseError(const char* fmt, ...)
{
	char buf[2048];
	va_list args;
	va_start(args, fmt);
	vsprintf_s(buf, fmt, args);
	va_end(args);

	MessageBoxA(HWND_DESKTOP, buf, "Fatal Error", MB_SYSTEMMODAL | MB_ICONWARNING);
	ExitProcess(EXIT_FAILURE);
}


std::string ToUpper(std::string strToConvert)
{
	std::transform(strToConvert.begin(), strToConvert.end(), strToConvert.begin(), std::toupper); //::toupper
	return strToConvert;
}
std::string ToLower(std::string strToConvert)
{
	std::transform(strToConvert.begin(), strToConvert.end(), strToConvert.begin(), std::tolower);
	return strToConvert;
}
std::string CustomStringConcat(std::string str1, std::string str2) { return str1 + str2; }



#ifdef RAND_MT19937
int _RandVUKL(int min, int max) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> distribution(min, max - 1); // Используем max - 1, чтобы исключить верхнее значение
	return distribution(gen);
}
int _RandVKL(int min, int max) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> distribution(min, max);
	return distribution(gen);
}
#elif define RAND_SRAND
int _RandVUKL(int min, int max) {
	// Инициализируем генератор случайных чисел с использованием текущего времени
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	// Генерируем случайное число в диапазоне [min, max - 1]
	return min + std::rand() % (max - min);
}

int _RandVKL(int min, int max) {
	// Инициализируем генератор случайных чисел с использованием текущего времени
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	// Генерируем случайное число в диапазоне [min, max]
	return min + std::rand() % (max - min + 1);
}
#endif
bool Shance(int shance, int maxshance)
{
	int randomValue = _RandVKL(0, maxshance);
	return randomValue <= shance;
}




// GAME =======================================
bool IsMenuActive()
{
	return FrontEndMenuManager.m_bMenuActive;
}


// СreateCharSync(PEDTYPE_CIVMALE, MODEL_COP, CVector(866.0f, -307.8f, 8.3f));
static CPed* СreateChar(ePedType ped_Type, int ped_model, CVector ped_pos, bool CreatedByScript = true) {
	if (CStreaming::ms_aInfoForModel[ped_model].m_nLoadState == LOADSTATE_LOADED) {
		CPed* ped_2 = CPopulation::AddPed(ped_Type, ped_model, ped_pos);
		if (ped_2) {
			ped_2->m_nCharCreatedBy = CreatedByScript ? eCharCreatedBy::MISSION_CHAR : eCharCreatedBy::RANDOM_CHAR; // CPed.h
			return ped_2;
		}
		else {
			return nullptr;
		}
	}
	else {
		CStreaming::RequestModel(ped_model, GAME_REQUIRED);
		CStreaming::LoadAllRequestedModels(false);
		return nullptr;
	}
}

// СreateCharSync(PEDTYPE_CIVMALE, MODEL_COP, CVector(866.0f, -307.8f, 8.3f));
static CPed* СreateCharSync(ePedType ped_Type, int ped_model, CVector ped_pos, bool CreatedByScript = true, eObjective objective = eObjective::OBJECTIVE_NONE, void* objective_entity = nullptr, ePedState ePedState = ePedState::PEDSTATE_NONE) // not tested
{
	if (CStreaming::ms_aInfoForModel[ped_model].m_nLoadState != LOADSTATE_LOADED)
	{
		CStreaming::RequestModel(ped_model, GAME_REQUIRED);
		CStreaming::LoadAllRequestedModels(false);
		while (CStreaming::ms_aInfoForModel[ped_model].m_nLoadState != LOADSTATE_LOADED) { Sleep(10); } // remake this code
	}

	if (CStreaming::ms_aInfoForModel[ped_model].m_nLoadState == LOADSTATE_LOADED) {
		CPed* ped_2 = CPopulation::AddPed(ped_Type, ped_model, ped_pos);
		if (ped_2) {
			ped_2->m_nCharCreatedBy = CreatedByScript ? eCharCreatedBy::MISSION_CHAR : eCharCreatedBy::RANDOM_CHAR; // CPed.h
			//ped_2->m_ePedState = ePedState::PEDSTATE_FOLLOW_PATH;
			//ped_2->SetObjective(OBJECTIVE_KILL_CHAR_ANY_MEANS, FindPlayerPed()); 
			ped_2->m_ePedState = ePedState;
			if (objective_entity) { ped_2->SetObjective(objective, objective_entity); }
			return ped_2;
		}
		else {
			return nullptr;
		}
	}
	else // optional
	{
		CStreaming::RequestModel(ped_model, GAME_REQUIRED);
		CStreaming::LoadAllRequestedModels(false);
		return nullptr;
	}
}


// ChangePedModel(FindPlayerPed(), 1);
void ChangePedModel(CPed* ped, int modelId)
{ // MI_SPECIAL01 = 26
	//https://wiki.gtaconnected.com/Resources/GTA3/PedSkins
	if ((modelId >= MI_SPECIAL01 && modelId <= MI_SPECIAL04 || modelId == MODEL_TAXI_D)) { return; }
	if (!CModelInfo::ms_modelInfoPtrs[modelId]) { return; }


	//if (FindPlayerPed()->IsPedInControl() && CModelInfo::GetModelInfo("player", nullptr)) // CModelInfo::GetModelInfo("player", nullptr) RUIN expression
	//if (FindPlayerPed())
	if (ped)
	{
		//CPlayerPed* ped = FindPlayerPed();
		int AnimGrp = ped->m_nAnimGroupId; // eAnimGroup ??

		uint8_t flags = CStreaming::ms_aInfoForModel[modelId].m_nFlags;
		ped->DeleteRwObject();
		CStreaming::RequestModel(modelId, STREAMFLAGS_DEPENDENCY | STREAMFLAGS_DONT_REMOVE);
		CStreaming::LoadAllRequestedModels(false);
		ped->m_nModelIndex = -1;
		ped->SetModelIndex(modelId);
		ped->m_nAnimGroupId = AnimGrp;
		if (modelId != MODEL_NULL) {
			if (!(flags & STREAMFLAGS_DONT_REMOVE))
				CStreaming::SetModelIsDeletable(modelId);
		}
	}
}

void TeleportPlayer(CVector destination, int degree = -1, bool auto_find_z = false) // teleport pPed?
{
#define _M_PI       3.14159265358979323846   // pi
#define _PI (float)_M_PI
#define _DEGTORAD(x) ((x) * _PI / 180.0f)

	CEntity* entity = FindPlayerEntity();
	if (entity)
	{
		if (auto_find_z) { destination.z = CWorld::FindGroundZForCoord(destination.x, destination.y) + 0.1f; }
		//CStreaming::StreamZoneModels(destination); // can crash?
		entity->Teleport(destination);

		CWorld::Remove(entity);
		CWorld::Add(entity);

		CPed* player = FindPlayerPed();
		CVehicle* pVehicle = FindPlayerVehicle(); // ? FindPlayerVehicle()->IsCar() Garages.cpp 482 bool IsCar(void) { return m_vehType == VEHICLE_TYPE_CAR; }
		if (player) {
			CWorld::Remove(player);
			CWorld::Add(player);
		}
		CStreaming::StreamZoneModels(destination); // orig

		if (degree >= 0)
		{
			while (degree >= 180.0f) { degree -= 2 * 180.0f; } // limit degree
			while (degree < -180.0f) { degree += 2 * 180.0f; }

			if (player && (player->m_bInVehicle) && pVehicle)
			{
				//CObject* pObject = (handle != -1) ? CPools::GetObjectPool()->GetAt(handle) : obj; // code re3 ERROR NOT FOUND BY OBJECT РАЗБЕРИСЬ
				//InitConsole();
				//int handle = CPools::GetObjectPool()->GetIndex((CObject*)entity); // nf
				//std::cout << "han: " << handle << "\n";
				float angle = _DEGTORAD(degree);
				entity->SetHeading(angle);
				//Command<Commands::SET_OBJECT_HEADING>(handle, angle);

			}

		}
	}
}

void TeleportPed(CPed* pPed, CVector destination, int degree = -1, bool auto_find_z = false)
{
#define _M_PI       3.14159265358979323846   // pi
#define _PI (float)_M_PI
#define _DEGTORAD(x) ((x) * _PI / 180.0f)

	//CEntity* entity = FindPlayerEntity();
	if (!pPed) { return; }
	CEntity* entity = pPed;
	if (entity)
	{
		if (auto_find_z) { destination.z = CWorld::FindGroundZForCoord(destination.x, destination.y) + 0.1f; }
		//CStreaming::StreamZoneModels(destination); // can crash?
		entity->Teleport(destination);

		CWorld::Remove(entity);
		CWorld::Add(entity);

		CPed* player = FindPlayerPed();
		CVehicle* pVehicle = FindPlayerVehicle(); // ? FindPlayerVehicle()->IsCar() Garages.cpp 482 bool IsCar(void) { return m_vehType == VEHICLE_TYPE_CAR; }
		if (player) {
			CWorld::Remove(player);
			CWorld::Add(player);
		}
		CStreaming::StreamZoneModels(destination); // orig

		if (degree >= 0)
		{
			while (degree >= 180.0f) { degree -= 2 * 180.0f; } // limit degree
			while (degree < -180.0f) { degree += 2 * 180.0f; }

			if (player && (player->m_bInVehicle) && pVehicle)
			{
				//CObject* pObject = (handle != -1) ? CPools::GetObjectPool()->GetAt(handle) : obj; // code re3 ERROR NOT FOUND BY OBJECT РАЗБЕРИСЬ
				//InitConsole();
				//int handle = CPools::GetObjectPool()->GetIndex((CObject*)entity); // nf
				//std::cout << "han: " << handle << "\n";
				float angle = _DEGTORAD(degree);
				entity->SetHeading(angle);
				//Command<Commands::SET_OBJECT_HEADING>(handle, angle);

			}

		}
	}
}


// ped_2->m_ePedState = ePedState::PEDSTATE_FOLLOW_PATH;
void ChangePedsPedState(std::vector<CPed*> peds, ePedState pedState, bool random = true)
{
	for (size_t i = 0; i < peds.size(); i++) { if (peds[i] && random && (_RandVKL(0, 1) == 0)) { peds[i]->m_ePedState = pedState; } }
}

void SetPedsWantToKill(std::vector<CPed*> peds)
{
	for (size_t i = 0; i < peds.size(); i++)
	{
		if (peds[i] && (_RandVKL(0, 1) == 1))
		{
			//CPedType::ms_apPedType[type]->m_threats |= threat;
			//peds[i]->SetAttack(FindPlayerPed());
			//peds[i]->ReactToAttack(FindPlayerEntity());
			//peds[i]->SetObjective(OBJECTIVE_KILL_CHAR_ON_FOOT, FindPlayerPed());
			peds[i]->SetObjective(OBJECTIVE_KILL_CHAR_ANY_MEANS, FindPlayerPed());
			//peds[i]->SetObjective(OBJECTIVE_FLEE_CHAR_ON_FOOT_TILL_SAFE, FindPlayerPed()); // убегать в страхе
		}
	}
}

void RemovePed(CPed* ped) // COMMAND_DELETE_CHAR ??
{
	if (ped) { Command<Commands::DELETE_CHAR>(CPools::GetPedRef(ped)); }
	return;
	if (ped) {
		if (ped->m_bInVehicle) {
			if (ped->m_pVehicle->m_pDriver == ped) {
				ped->m_pVehicle->RemoveDriver();
				ped->m_pVehicle->SetState(STATUS_ABANDONED);
				if (ped->m_pVehicle->m_eDoorLock == DOORLOCK_COP_CAR)
					ped->m_pVehicle->m_eDoorLock = DOORLOCK_UNLOCKED;
				if (ped->m_ePedType == PEDTYPE_COP && ped->m_pVehicle->IsLawEnforcementVehicle())
					ped->m_pVehicle->ChangeLawEnforcerState(0);
			}
			else {
				ped->m_pVehicle->RemovePassenger(ped);
			}
		}
		CWorld::RemoveReferencesToDeletedObject(ped);
		free(ped);
		--CPopulation::ms_nTotalMissionPeds;
	}
}

void ClearPedPool()
{
	for (CPed* pPed : CPools::ms_pPedPool)
	{
		if (pPed->m_nCharCreatedBy != eCharCreatedBy::MISSION_CHAR) { RemovePed(pPed); } // or m_nCharCreatedBy == RANDOM_CHAR
	}
}


#define PED_RADUIS 0.35f
#define PED_LIM 80
//void Spawn3dSectorPeds(int16_t ped_models[], CVector FL, CVector FR, CVector RL, CVector RR)
//void Spawn3dSectorPeds(std::vector<int16_t> ped_models, CVector FL, CVector FR, CVector RL, CVector RR)
std::vector<CPed*> Spawn3dSectorPeds(std::vector<int16_t> ped_models, CVector start, CVector end, float distance) // start end ped cords! +- radius
{ // ped sz x y
	//std::cout << "Spawn3dSectorPeds()" << "\n";
	std::vector<CPed*> peds;
	float x = start.x;
	float y = start.y;
	//float z = ((start.z + end.z) / 2.0f) + 0.1; // 0.1 anti stuck
	float z = Max(start.z, end.z) + 0.1; // 0.1 anti stuck
	uint16_t peds_cnt = 0;
	for (size_t column = 0;; column++) // cols [Y]
	{
		x = start.x; // reset buffer
		//y += (PED_RADUIS + PED_DISTANCE + PED_RADUIS); // or
		y = start.y + ((PED_RADUIS + distance + PED_RADUIS) * column);
		for (size_t row = 0;; row++) // rows [X]
		{
			//x += (PED_RADUIS + PED_DISTANCE + PED_RADUIS); // need reset upper!!, or
			x = start.x + ((PED_RADUIS + distance + PED_RADUIS) * row);
			if (peds_cnt >= PED_LIM) { return peds; }
			++peds_cnt;
			int16_t ped_model = ped_models[_RandVUKL(0, ped_models.size())];
			//CPed* pPed = СreateCharSync(ePedType::PEDTYPE_CIVMALE, ped_model, CVector(x, y, z), true, eObjective::OBJECTIVE_KILL_CHAR_ANY_MEANS, FindPlayerPed());
			CPed* pPed = СreateCharSync(ePedType::PEDTYPE_CIVMALE, ped_model, CVector(x, y, z), true, OBJECTIVE_NONE, nullptr, ePedState::PEDSTATE_CPR);
			peds.push_back(pPed);
			if ((x + (PED_RADUIS * 3) + distance) > end.x) { break; } // row
		}
		if ((y + (PED_RADUIS * 3) + distance) > end.y) { break; } // colunm
	}
	return peds;
}



wchar_t* CPagerMsgBuff = nullptr;
bool DisplayPagerMsg(std::string msg) // status is add
{
	//if (CUserDisplay::Pager.m_messages[0]) { return false; }
	int16_t& PagerOn = *(int16_t*)0x95CCA0; // CHud::Draw()
	//std::cout << "PG: " << PagerOn << "\n"; // 0 not draw. 1 display. 2 go back
	if (PagerOn != 0) { return false; }
	if (CPagerMsgBuff) { delete[] CPagerMsgBuff; CPagerMsgBuff = nullptr; }
	//size_t len = strlen(copyStr) + 1;
	size_t len = msg.length() + 1;
	CPagerMsgBuff = new wchar_t[len];
	mbstowcs(CPagerMsgBuff, msg.c_str(), len);
	CUserDisplay::Pager.AddMessage(CPagerMsgBuff, 140, 2, 0);
	return true;
}
// не обязательно, очистка снова, по идее, при вызове DisplayPagerMsg
void OnPagerHide() // free string
{
	//std::cout << "OnPagerHide()" << "\n";
	int16_t& PagerOn = *(int16_t*)0x95CCA0; // CHud::Draw()
	PagerOn = 0;
	delete[] CPagerMsgBuff; // всё ещё указывает
	CPagerMsgBuff = nullptr;
}
void PatchOnPagerHide() // set callback 4 free string
{
	plugin::patch::Nop(0x5081B5, 0x5081BE - 0x5081B5); // PagerOn = 0;
	plugin::patch::RedirectCall(0x5081B5, OnPagerHide);
}


bool IsPointInSectorWithoutZ(CVector point, CVector start, CVector end) // start x++, y++ > end
{
	// Проверяем, что точка находится между start и end по координате x
	if ((point.x >= start.x && point.x <= end.x) /*|| (point.x >= end.x && point.x <= start.x)*/) {
		// Проверяем, что точка находится между start и end по координате y
		if ((point.y >= start.y && point.y <= end.y) /*|| (point.y >= end.y && point.y <= start.y)*/) {
			return true;
		}
	}
	return false;
}

int GetPedNumSectorNearResprays() // -1 not in sectors
{
	if (!FindPlayerPed()) { return -2; }
	if (IsPointInSectorWithoutZ(FindPlayerPed()->GetPosition(), CVector(900.4f, -443.5f, 0), CVector(993.6f, -263.4f, 0))) { return 0; } // Portland RS
	else if (IsPointInSectorWithoutZ(FindPlayerPed()->GetPosition(), CVector(286.2f, -629.3f, 0), CVector(392.0f, -418.0f, 0))) { return 1; } // Staunton Island RS
	else if (IsPointInSectorWithoutZ(FindPlayerPed()->GetPosition(), CVector(-1163.7f, 6.2f, 0), CVector(-1056.0f, 97.6f, 0))) { return 2; } // Shoreside Vale RS
	return -1;
}

bool DKSleep(float deltaTime, float wait_time, float& sleepBuffer)
{
	sleepBuffer += deltaTime; // Накапливаем время
	// Если накопленное время больше или равно времени ожидания
	if (sleepBuffer >= wait_time) {
		sleepBuffer = 0.0f; // Сбрасываем накопленное время
		return true; // Время ожидания истекло, возвращаем true
	}
	return false; // Время ожидания не истекло, возвращаем false
}

std::string getFileName(const std::string& filePath, bool withoutExt = true) {
	size_t pos = filePath.find_last_of("/\\"); // Find the last occurrence of '/' or '\\'
	std::string fileName = (pos == std::string::npos) ? filePath : filePath.substr(pos + 1); // Get the file name

	if (withoutExt) {
		size_t dotPos = fileName.find_last_of('.'); // Find the last occurrence of '.'
		if (dotPos != std::string::npos) {
			fileName = fileName.substr(0, dotPos); // Remove the extension
		}
	}

	return fileName;
}

//	gsCutsceneAudioTracks = LoadAllFilesFromFormatFromFolder("audio", "*.mp3");
std::vector<std::string> LoadAllFilesFromFormatFromFolder(std::string folderPath, std::string format = "*.ogg", bool tolower = true)
{
	if (folderPath.back() != '\\' && folderPath.back() != '/') { folderPath += "\\"; }

	std::vector<std::string> Files; // Создаем вектор для хранения путей к .ogg файлам
	WIN32_FIND_DATA findFileData;
	HANDLE hFind = FindFirstFile((folderPath + (tolower ? ToLower(format) : format)).c_str(), &findFileData);

	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			std::string filePath = folderPath + findFileData.cFileName;
			Files.push_back(filePath);
			//std::cout << "ScanFile: " << filePath << "\n";
		} while (FindNextFile(hFind, &findFileData) != 0);

		FindClose(hFind);
	}

	return Files;
}

//std::vector<RwTexture*> CTextures::GetRwTexturesFromTxd(std::string file_dir)
//{
//	std::vector<RwTexture*> textures;
//
//	if (!std::filesystem::exists(file_dir))
//	{
//		return textures;
//	}
//
//	RwTexDictionary* pRwTexDictionary = LoadTexDictionary(file_dir.c_str());
//
//	if (pRwTexDictionary)
//	{
//		RwLinkList* pRLL = (RwLinkList*)pRwTexDictionary->texturesInDict.link.next;
//		RwTexDictionary* pEndDic;
//
//		do
//		{
//			pEndDic = (RwTexDictionary*)pRLL->link.next;
//			RwTexture* pTex = (RwTexture*)&pRLL[-1];
//
//			textures.push_back(pTex);
//
//			pRLL = (RwLinkList*)pEndDic;
//		} while (pEndDic != (RwTexDictionary*)&pRwTexDictionary->texturesInDict);
//	}
//
//	return textures;
//}

std::vector<RwTexture*> GetRwTexturesFromTxd(RwTexDictionary* pRwTexDictionary)
{
	std::vector<RwTexture*> textures;
	if (pRwTexDictionary)
	{
		RwLinkList* pRLL = (RwLinkList*)pRwTexDictionary->texturesInDict.link.next;
		RwTexDictionary* pEndDic;

		do
		{
			pEndDic = (RwTexDictionary*)pRLL->link.next;
			RwTexture* pTex = (RwTexture*)&pRLL[-1];

			textures.push_back(pTex);

			pRLL = (RwLinkList*)pEndDic;
		} while (pEndDic != (RwTexDictionary*)&pRwTexDictionary->texturesInDict);
	}

	return textures;
}
RwTexture* GetRwTextureByName(RwTexDictionary* pRwTexDictionary, std::string name, bool to_lower = true)
{
	std::vector<RwTexture*> m_textures = GetRwTexturesFromTxd(pRwTexDictionary);
	for (size_t i = 0; i < m_textures.size(); i++)
	{
		if ((strcmp(name.c_str(), m_textures[i]->name) == 0) || (to_lower && strcmp(ToLower(name).c_str(), m_textures[i]->name) == 0)) { return m_textures[i]; }
	}
	return (RwTexture*)nullptr;
}
std::vector<std::string> GetTexNamesRpMaterialList(RpMaterialList* matList)
{
	std::vector<std::string> _res;
	if (!matList) { return _res; } // err!!
	for (int m_i = 0; m_i < matList->numMaterials; ++m_i)
	{
		RpMaterial* mat = matList->materials[m_i];
		if (mat && mat->texture) { _res.push_back(mat->texture->name); }
	}
	return _res;
}

bool TrySetTexture(CEntity* pObj, RwTexture* pTex, std::string sTexName = "", std::string sOurName = "") // "" all tex
{
	if ((!pObj) || (!pTex)) { return false; }

	RpAtomic* pAtomic = pObj->m_pRwAtomic;
	if (!pAtomic) { return false; }
	RpGeometry* geo = pAtomic->geometry;
	if (!geo) { return false; }
	RpMaterialList matList = geo->matList;
	//if (!matList) { return; }
	//std::cout << "\n\n";
	for (int i = 0; i < matList.numMaterials; ++i)
	{
		RpMaterial* mat = matList.materials[i];
		if (mat && mat->texture) {
			if (((sTexName == "") && (sOurName != "")) || (!strcmp(mat->texture->name, sOurName.c_str())) || (ToLower(mat->texture->name) == ToLower(sTexName))) { mat->texture = pTex; }
			//const char* textureName = mat->texture->name;
			//printf("%d: %s \t 0x%p\n", i, textureName, mat->texture);
		}
		//else { debug("!Material %d .", i); }
	}
}



RwTexture* GetRandomTex(RwTexDictionary* pTxd);
void copyRwRaster(const RwRaster* src, RwRaster*& dest);
//RwTexture* gdpTex;
bool TrySetAllTexture(RpAtomic* pRpAtomic, RwTexture* pTex, RwTexDictionary* pdict, CEntity* pEntity = nullptr, bool dump_error = false, bool allrandom = false) // "" all tex
{
	RwRaster* p_Raster = nullptr;
	if (pEntity) { pRpAtomic = pEntity->m_pRwAtomic; }
	if (!pRpAtomic) { if (dump_error) { std::cout << "!rpAtomic\n"; } return false; }
	if (dump_error) { printf("Atomic: 0x%p\n", pRpAtomic); }
	RpGeometry* geo = pRpAtomic->geometry;
	if (!geo) { if (dump_error) { std::cout << "!geo\n"; } return false; }
	RpMaterialList matList = geo->matList;
	//if (!matList) { return; }
	//std::cout << "\n\n";
	for (int i = 0; i < matList.numMaterials; ++i)
	{
		RpMaterial* mat = matList.materials[i];
		//RpMaterialDestroy(mat); continue;
		if (mat && mat->texture) {
			if (allrandom && pdict)
			{
				mat->texture = GetRandomTex(pdict);
			}
			else
			{
				//if (!gdpTex) { gdpTex = mat->texture; continue; }
				//rwLinkListRemoveLLLink(&mat->texture->lInDictionary);
				//RwTextureDestroy(mat->texture);
				mat->texture = pTex;
				//mat->texture->raster = pTex->raster;

				//*mat->texture->raster = *pTex->raster;
				//RwRaster* pOldRaster = mat->texture->raster;
				//mat->texture->raster = pTex->raster;
				//if (mat->texture->refCount <= 1) { RwRasterDestroy(pOldRaster); }


				//std::cout << "mat->texture->raster: 0x" << mat->texture->raster << "\n";
				//RwRasterDestroy(mat->texture->raster);
				//matList.numMaterials--;
				//mat->texture->dict = nullptr;
				//RwTextureDestroy(mat->texture);

				//mat->texture = pTex;
				//if (RwImage* pImage = RwImageCreate(pTex->raster->width, pTex->raster->height, 32))
				//{
				//	RwImageAllocatePixels(pImage);
				//	RwImageSetFromRaster(pImage, pTex->raster);
				//	RwRaster* pOldRaster = mat->texture->raster;
				//	RwImage* pImage1 = RwImageSetFromRaster(pImage, mat->texture->raster);
				//	std::cout << "pImage1: 0x" << pImage1 << "\n";
				//	std::cout << "pImage: 0x" << pImage << "\n";
				//	mat->texture->raster = RwRasterSetFromImage(mat->texture->raster, pImage);
				//	//RwRasterDestroy(pOldRaster);
				//	RwImageDestroy(pImage);
				//	RwImageDestroy(pImage1);
				//}

				//RwImageCopy(pTex->raster);
				//mat->texture = nullptr;
				//mat->texture->raster = pTex->raster;
				//mat->texture->lInDictionary = *new RwLLLink();
				//mat->texture->raster
				//RwRasterCreate();

				//copyRwRaster(pTex->raster, mat->texture->raster);
				//RwTexture* pNewTex = RwTextureCreate(pTex->raster);
				//mat->texture->raster = pNewTex->raster;
			}
		}
		//else { debug("!Material %d .", i); }
	}
	//std::cout << "\n\n";
	return true;
}

void TrySetRandomTexture4TxdTexture(RwTexDictionary* pdictorig, RwTexDictionary* pdict, std::string onlythisorigtex = "", bool dump_error = false, RwTexture* pStaticTex = nullptr)
{
	if (!pdictorig || !pdict) { if (dump_error) { std::cout << "!Err\n"; } return; }
	RwLinkList* pRLL = (RwLinkList*)pdictorig->texturesInDict.link.next;
	RwTexDictionary* pEndDic;

	do
	{
		pEndDic = (RwTexDictionary*)pRLL->link.next;
		RwTexture* pTex = (RwTexture*)&pRLL[-1];
		if (pTex)
		{
			if ((onlythisorigtex != "") && (ToLower(pTex->name) == ToLower(onlythisorigtex))) { pTex->raster = pStaticTex ? pStaticTex->raster : GetRandomTex(pdict)->raster; }
			else if ((onlythisorigtex == "")) // 4 all
			{
				//std::cout << "p: 0x" << pTex << "  n: " << pTex->name << "\n";
				pTex->raster = pStaticTex ? pStaticTex->raster : GetRandomTex(pdict)->raster;
				//pTex = GetRandomTex(pdict);
			}
		}

		pRLL = (RwLinkList*)pEndDic;
	} while (pEndDic != (RwTexDictionary*)&pdictorig->texturesInDict);

	//RwRaster* p_Raster = nullptr;
	//pAtomic* pRpAtomic = pEntity->m_pRwAtomic;
	//if (!pRpAtomic) { if (dump_error) { std::cout << "!rpAtomic\n"; } return; }
	//if (dump_error) { printf("Atomic: 0x%p\n", pRpAtomic); }
	//RpGeometry* geo = pRpAtomic->geometry;
	//if (!geo) { if (dump_error) { std::cout << "!geo\n"; } return; }
	//RpMaterialList matList = geo->matList;
	////if (!matList) { return; }
	////std::cout << "\n\n";
	//for (int i = 0; i < matList.numMaterials; ++i)
	//{
	//	RpMaterial* mat = matList.materials[i];
	//	//RpMaterialDestroy(mat); continue;
	//	if (mat && mat->texture) {
	//		if (allrandom && pdict)
	//		{
	//			mat->texture = GetRandomTex(pdict);
	//		}
	//	}
	//}
}




//RwImage*
//psGrabScreen(RwCamera* pCamera)
//{
//#ifndef LIBRW
//	RwRaster* pRaster = RwCameraGetRaster(pCamera);
//	if (RwImage* pImage = RwImageCreate(pRaster->width, pRaster->height, 32)) {
//		RwImageAllocatePixels(pImage);
//		RwImageSetFromRaster(pImage, pRaster);
//		return pImage;
//	}
//#else
//	rw::Image* image = RwCameraGetRaster(pCamera)->toImage();
//	image->removeMask();
//	if (image)
//		return image;
//#endif
//	return nullptr;
//}

//Image*
//Raster::toImage(void)
//{
//	return engine->driver[this->platform]->rasterToImage(this);
//}

//void  // FIND
//Raster::destroy(void)
//{
//	s_plglist.destruct(this);
//	rwFree(this);
//	numAllocated--;
//}

void SetAllBuildingPoolTexture(RwTexture* pTex, std::string sOurName = "", bool copy = false)
{
	for (CBuilding* pBuild : CPools::ms_pBuildingPool)
	{
		if (!pBuild) { continue; }
		//TrySetTexture(pBuild, GetRandomTex(gpTxd)); continue;
		//RwTexture* pTexCopy = copy ? RwTextureCreateCopy(pTex) : pTex;
		//std::cout << "ptex: 0x" << pTexCopy << "\n";
		TrySetTexture(pBuild, pTex, "", sOurName);
	}
}

void copyRwRaster(const RwRaster* src, RwRaster*& dest)
{
	// Copy simple fields
	*dest = *src;

	// Allocate and copy cpPixels if not NULL
	if (src->cpPixels) {
		dest->cpPixels = (unsigned char*)malloc(src->height * src->stride);
		if (dest->cpPixels) {
			memcpy(dest->cpPixels, src->cpPixels, src->height * src->stride);
		}
		else {
			fprintf(stderr, "Memory allocation failed for cpPixels\n");
		}
	}
	else {
		dest->cpPixels = NULL;
	}

	// Allocate and copy palette if not NULL
	if (src->palette) {
		// Assuming palette size is known, e.g., 256 colors * 4 bytes (RGBA)
		dest->palette = (unsigned char*)malloc(256 * 4);
		if (dest->palette) {
			memcpy(dest->palette, src->palette, 256 * 4);
		}
		else {
			fprintf(stderr, "Memory allocation failed for palette\n");
		}
	}
	else {
		dest->palette = NULL;
	}

	// Allocate and copy originalPixels if not NULL
	if (src->originalPixels) {
		dest->originalPixels = (unsigned char*)malloc(src->originalHeight * src->originalStride);
		if (dest->originalPixels) {
			memcpy(dest->originalPixels, src->originalPixels, src->originalHeight * src->originalStride);
		}
		else {
			fprintf(stderr, "Memory allocation failed for originalPixels\n");
		}
	}
	else {
		dest->originalPixels = NULL;
	}
}

std::vector<RwTexture*> GenRandTexes(RwTexDictionary* pTxd, int NeedSize = 6)
{
	std::vector<RwTexture*> vRandTexes;
	if (!pTxd) { return vRandTexes; }
	for (int i = 0; i < NeedSize; i++) { vRandTexes.push_back(GetRandomTex(pTxd)); }
	return vRandTexes;
}


RwTexture* RwTextureCreateCopy(RwTexture* pTex)
{
	if (!pTex)
		return nullptr;

	RwTexture* pNewTex = RwTextureCreate(pTex->raster);
	if (!pNewTex)
		return nullptr;

	// Копируем свойства текстуры (имя, фильтрация и т.д.)
	pNewTex->filterAddressing = pTex->filterAddressing;
	pNewTex->refCount = 1; // Новый объект, ссылка только одна

	// Копируем содержимое растрового изображения
	if (pTex->raster && pNewTex->raster)
	{
		// Копирование растрового изображения, если это возможно
		// Эта часть зависит от реализации вашей графической библиотеки
		RwRaster* pSrcRaster = pTex->raster;
		RwRaster* pDstRaster = pNewTex->raster;

		// Копируем пиксельные данные
		void* srcPixels = RwRasterLock(pSrcRaster, 0, rwRASTERLOCKREAD);
		void* dstPixels = RwRasterLock(pDstRaster, 0, rwRASTERLOCKWRITE);

		if (srcPixels && dstPixels)
		{
			memcpy(dstPixels, srcPixels, pSrcRaster->width * pSrcRaster->height * (pSrcRaster->depth / 8));
		}

		RwRasterUnlock(pSrcRaster);
		RwRasterUnlock(pDstRaster);
	}

	return pNewTex;
}

RwTexture* GetRandomTex(std::string sTxd_path)
{
	RwTexDictionary* pTxd = CFileLoader::LoadTexDictionary(GAME_PATH((char*)(sTxd_path.c_str())));
	//RwTexture* m_tex = GetRwTextureByName(pTxd, "kuzya");
	//m_speedometerTex = GetFirstTexture(m_txd);
	std::vector<RwTexture*> m_textures = GetRwTexturesFromTxd(pTxd);
	return m_textures[_RandVUKL(0, m_textures.size())];
}

RwTexture* GetRandomTex(RwTexDictionary* pTxd)
{
	if (!pTxd) { return (RwTexture*)nullptr; }
	//RwTexture* m_tex = GetRwTextureByName(pTxd, "kuzya");
	std::vector<RwTexture*> m_textures = GetRwTexturesFromTxd(pTxd);
	return m_textures[_RandVUKL(0, m_textures.size())];
}

RwTexture* GetRandomTex(std::vector<RwTexture*>& texs)
{
	if (texs.size() == 0) { return (RwTexture*)nullptr; }
	return texs[_RandVUKL(0, texs.size())];
}

void DumpTexturesNamesO(RpAtomic* pRpAtomic, CObject* pObject = nullptr, bool dump_error = true)
{
	if (pObject) { pRpAtomic = pObject->m_pRwAtomic; }
	if (!pRpAtomic) { if (dump_error) { std::cout << "!rpAtomic\n"; } return; }
	printf("Atomic: 0x%p\n", pRpAtomic);
	RpGeometry* geo = pRpAtomic->geometry;
	if (!geo) { if (dump_error) { std::cout << "!geo\n"; } return; }
	RpMaterialList matList = geo->matList;
	//if (!matList) { return; }
	//std::cout << "\n\n";
	for (int i = 0; i < matList.numMaterials; ++i)
	{
		RpMaterial* mat = matList.materials[i];
		if (mat && mat->texture) {
			const char* textureName = mat->texture->name;
			printf("%d: %s \t 0x%p\n", i, textureName, mat->texture);
		}
		//else { debug("!Material %d .", i); }
	}
	std::cout << "\n\n";
}

void DumpTexturesNames(RpAtomic* pRpAtomic, CEntity* pEntity = nullptr, bool dump_error = true)
{
	if (pEntity) { pRpAtomic = pEntity->m_pRwAtomic; }
	if (!pRpAtomic) { if (dump_error) { std::cout << "!rpAtomic\n"; } return; }
	if (dump_error) { printf("Atomic: 0x%p\n", pRpAtomic); }
	RpGeometry* geo = pRpAtomic->geometry;
	if (!geo) { if (dump_error) { std::cout << "!geo\n"; } return; }
	RpMaterialList matList = geo->matList;
	//if (!matList) { return; }
	//std::cout << "\n\n";
	for (int i = 0; i < matList.numMaterials; ++i)
	{
		RpMaterial* mat = matList.materials[i];
		if (mat && mat->texture) {
			const char* textureName = mat->texture->name;
			if (dump_error) { printf("%d: %s \t 0x%p\n", i, textureName, mat->texture); }
			else { printf("%d: %s\n", i, textureName); }
		}
		//else { debug("!Material %d .", i); }
	}
	std::cout << "\n\n";
}

// crash if entity is ped
void DumpEntityData(CEntity* pEntity)
{
	if (!pEntity) { std::cout << "!pEntity" << "\n"; return; }
	std::cout << "MI: " << GetModelIndex(pEntity) << " Entity: 0x" << pEntity << "  Name:  " << GetModelName(pEntity) << "\t TXD: " << GetModelTxdSlotName(pEntity) << "\n";
	std::cout << "\n" << "Tex List" << "\n";
	DumpTexturesNames(nullptr, pEntity, false);
	std::cout << "\n\n";
}

void DumpCVector(CVector& vec, std::string end = "\n") { std::cout << "X: " << vec.x << " Y: " << vec.y << " Z: " << vec.z << end; }
void DumpObjectColData(CObject* pObject)
{
	if (!pObject) { return; }
	CColModel* hisCol = CModelInfo::ms_modelInfoPtrs[pObject->m_nModelIndex]->m_pColModel;
	if (!hisCol) { return; }
	std::cout << "obj name: " << CModelInfo::ms_modelInfoPtrs[pObject->m_nModelIndex]->m_szName << "\n";
	std::cout << "hisCol: 0x" << hisCol << "\n";
	std::cout << "m_nNumOfBoxes: " << hisCol->m_nNumOfBoxes << "\n";
	std::cout << "m_nNumOfLines: " << hisCol->m_nNumOfLines << "\n";
	std::cout << "m_nNumOfSpheres: " << hisCol->m_nNumOfSpheres << "\n";
	std::cout << "m_nNumOfTriangles: " << hisCol->m_nNumOfTriangles << "\n";

	// boxes
	std::cout << "BOX: 0x" << (void*)&(hisCol->m_pBoxes[0]) << "\n";
	std::cout << "box[0] MIN: ";
	DumpCVector(hisCol->m_pBoxes[0].m_vecMin);
	std::cout << "box[0] MAX: ";
	DumpCVector(hisCol->m_pBoxes[0].m_vecMax);
	std::cout << "box[0] SRF MAT: " << (int)hisCol->m_pBoxes[0].m_surface.material << "\n";
	std::cout << "box[0] SRF FLAG: " << (int)hisCol->m_pBoxes[0].m_surface.flag << "\n";
	std::cout << "box[0] SRF LIGHT: " << (int)hisCol->m_pBoxes[0].m_surface.light << "\n";
	std::cout << "box[0] SRF LIGHTING: " << (int)hisCol->m_pBoxes[0].m_surface.lighting << "\n";

	std::cout << "\n";
}

void DumpTexSize(RwTexture* pTex)
{
	if (!pTex) { return; }
	std::cout << "width: " << pTex->raster->width << "\n";
	std::cout << "originalWidth: " << pTex->raster->originalWidth << "\n";
	std::cout << "height: " << pTex->raster->height << "\n";
	std::cout << "originalHeight: " << pTex->raster->originalHeight << "\n";
	std::cout << "\n";
}

void DumpTxdAsCPP(RwTexDictionary* pTex, std::string slot_name)
{
	InitConsole();
	std::vector<RwTexture*> m_textures;
	if (!pTex)
	{
		m_textures = GetRwTexturesFromTxd(CTxdStore::ms_pTxdPool->GetAt(CTxdStore::FindTxdSlot(slot_name.c_str()))->m_pRwDictionary);
	}
	else
	{
		m_textures = GetRwTexturesFromTxd(pTex);
	}
	//std::vector<RwTexture*> m_textures = GetRwTexturesFromTxd(CTxdStore::ms_pTxdPool->GetAt(CTxdStore::FindTxdSlot("particle"))->m_pRwDictionary);


	std::reverse(m_textures.begin(), m_textures.end());
	for (size_t i = 0; i < m_textures.size(); i++)
	{
		std::cout << "TrySetRandomTexture4TxdTexture(CTxdStore::ms_pTxdPool->GetAt(CTxdStore::FindTxdSlot(\"" << slot_name << "\"))->m_pRwDictionary, gptxd, \""
			<< m_textures[i]->name << "\", true);" << "\n";
	}
	std::cout << "\n\n";
}









bool SetWanted(int _wnt)
{ // old bug if wanted > _wnt not set
	if ((_wnt < 0) || (_wnt > 6)) { return false; }
	CPlayerPed* playerPed = FindPlayerPed();
	if (playerPed)
	{
		CWanted* wanted = playerPed->m_pWanted;
		if (!wanted) return false;
		wanted->SetMaximumWantedLevel(6);
		//CWanted::SetMaximumWantedLevel(6); //??

		//SetWantedLevelNoDrop означает если wanted больше аргумента оно не скинет текущий wanted
		////playerPed->SetWantedLevelNoDrop(0);
		//playerPed->GetWanted()->m_nChaosLevel = 0; // not need
		//playerPed->GetWanted()->m_nWantedLevel = 0; // fix drop 4 SetWantedLevelNoDrop or use SetWantedLevel
		//playerPed->SetWantedLevelNoDrop(_wnt); // not work no drop. m_nChaosLevel decrease in CWanted::Update(CWanted *pWanted)

		//playerPed->GetWanted()->CheatWantedLevel(_wnt); // not tested

		playerPed->SetWantedLevel(_wnt); // can low wanted. only reset
		return true;
	}
	return false;
}

void SetPlayerFrozen(bool flag)
{
	//01B4: set_player $PLAYER_CHAR frozen_state 0
	//436 COMMAND_SET_PLAYER_CONTROL
	CWorld::Players[CWorld::PlayerInFocus].MakePlayerSafe(flag); // stop car and no move
}


void DrawColModel(CMatrix* mat, CColModel* colModel)
{
	if ((!mat) || (!colModel)) { return; }
	int i;
	CVector min, max;
	CVector verts[8];
	CVector c;
	float r;

	RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void*)TRUE);
	RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
	RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
	RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);
	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, nullptr);

	// boxes Красный
	min = colModel->m_boundBox.m_vecMin;
	max = colModel->m_boundBox.m_vecMax;

	verts[0] = *mat * CVector(min.x, min.y, min.z);
	verts[1] = *mat * CVector(min.x, min.y, max.z);
	verts[2] = *mat * CVector(min.x, max.y, min.z);
	verts[3] = *mat * CVector(min.x, max.y, max.z);
	verts[4] = *mat * CVector(max.x, min.y, min.z);
	verts[5] = *mat * CVector(max.x, min.y, max.z);
	verts[6] = *mat * CVector(max.x, max.y, min.z);
	verts[7] = *mat * CVector(max.x, max.y, max.z);

	CLines::RenderLineWithClipping(
		verts[0].x, verts[0].y, verts[0].z,
		verts[1].x, verts[1].y, verts[1].z,
		0xFF0000FF, 0xFF0000FF);
	CLines::RenderLineWithClipping(
		verts[1].x, verts[1].y, verts[1].z,
		verts[3].x, verts[3].y, verts[3].z,
		0xFF0000FF, 0xFF0000FF);
	CLines::RenderLineWithClipping(
		verts[3].x, verts[3].y, verts[3].z,
		verts[2].x, verts[2].y, verts[2].z,
		0xFF0000FF, 0xFF0000FF);
	CLines::RenderLineWithClipping(
		verts[2].x, verts[2].y, verts[2].z,
		verts[0].x, verts[0].y, verts[0].z,
		0xFF0000FF, 0xFF0000FF);

	CLines::RenderLineWithClipping(
		verts[4].x, verts[4].y, verts[4].z,
		verts[5].x, verts[5].y, verts[5].z,
		0xFF0000FF, 0xFF0000FF);
	CLines::RenderLineWithClipping(
		verts[5].x, verts[5].y, verts[5].z,
		verts[7].x, verts[7].y, verts[7].z,
		0xFF0000FF, 0xFF0000FF);
	CLines::RenderLineWithClipping(
		verts[7].x, verts[7].y, verts[7].z,
		verts[6].x, verts[6].y, verts[6].z,
		0xFF0000FF, 0xFF0000FF);
	CLines::RenderLineWithClipping(
		verts[6].x, verts[6].y, verts[6].z,
		verts[4].x, verts[4].y, verts[4].z,
		0xFF0000FF, 0xFF0000FF);

	CLines::RenderLineWithClipping(
		verts[0].x, verts[0].y, verts[0].z,
		verts[4].x, verts[4].y, verts[4].z,
		0xFF0000FF, 0xFF0000FF);
	CLines::RenderLineWithClipping(
		verts[1].x, verts[1].y, verts[1].z,
		verts[5].x, verts[5].y, verts[5].z,
		0xFF0000FF, 0xFF0000FF);
	CLines::RenderLineWithClipping(
		verts[2].x, verts[2].y, verts[2].z,
		verts[6].x, verts[6].y, verts[6].z,
		0xFF0000FF, 0xFF0000FF);
	CLines::RenderLineWithClipping(
		verts[3].x, verts[3].y, verts[3].z,
		verts[7].x, verts[7].y, verts[7].z,
		0xFF0000FF, 0xFF0000FF);


	// spheres Розовый
	for (i = 0; i < colModel->m_nNumOfSpheres; i++) {
		c = *mat * colModel->m_pSpheres[i].m_vecCenter;
		r = colModel->m_pSpheres[i].m_fRadius;

		CLines::RenderLineWithClipping(
			c.x, c.y, c.z - r,
			c.x - r, c.y - r, c.z,
			0xFF00FFFF, 0xFF00FFFF);
		CLines::RenderLineWithClipping(
			c.x, c.y, c.z - r,
			c.x - r, c.y + r, c.z,
			0xFF00FFFF, 0xFF00FFFF);
		CLines::RenderLineWithClipping(
			c.x, c.y, c.z - r,
			c.x + r, c.y - r, c.z,
			0xFF00FFFF, 0xFF00FFFF);
		CLines::RenderLineWithClipping(
			c.x, c.y, c.z - r,
			c.x + r, c.y + r, c.z,
			0xFF00FFFF, 0xFF00FFFF);
		CLines::RenderLineWithClipping(
			c.x - r, c.y - r, c.z,
			c.x, c.y, c.z + r,
			0xFF00FFFF, 0xFF00FFFF);
		CLines::RenderLineWithClipping(
			c.x - r, c.y + r, c.z,
			c.x, c.y, c.z + r,
			0xFF00FFFF, 0xFF00FFFF);
		CLines::RenderLineWithClipping(
			c.x + r, c.y - r, c.z,
			c.x, c.y, c.z + r,
			0xFF00FFFF, 0xFF00FFFF);
		CLines::RenderLineWithClipping(
			c.x + r, c.y + r, c.z,
			c.x, c.y, c.z + r,
			0xFF00FFFF, 0xFF00FFFF);
	}

	// lines Голубой
	for (i = 0; i < colModel->m_nNumOfLines; i++) {
		verts[0] = colModel->m_pLines[i].m_vecStart;
		verts[1] = colModel->m_pLines[i].m_vecEnd;

		verts[0] = *mat * verts[0];
		verts[1] = *mat * verts[1];

		CLines::RenderLineWithClipping(
			verts[0].x, verts[0].y, verts[0].z,
			verts[1].x, verts[1].y, verts[1].z,
			0x00FFFFFF, 0x00FFFFFF);
	}

	// Boxes Белый
	for (i = 0; i < colModel->m_nNumOfBoxes; i++) {
		min = colModel->m_pBoxes[i].m_vecMin;
		max = colModel->m_pBoxes[i].m_vecMax;

		verts[0] = *mat * CVector(min.x, min.y, min.z);
		verts[1] = *mat * CVector(min.x, min.y, max.z);
		verts[2] = *mat * CVector(min.x, max.y, min.z);
		verts[3] = *mat * CVector(min.x, max.y, max.z);
		verts[4] = *mat * CVector(max.x, min.y, min.z);
		verts[5] = *mat * CVector(max.x, min.y, max.z);
		verts[6] = *mat * CVector(max.x, max.y, min.z);
		verts[7] = *mat * CVector(max.x, max.y, max.z);

		CLines::RenderLineWithClipping(
			verts[0].x, verts[0].y, verts[0].z,
			verts[1].x, verts[1].y, verts[1].z,
			0xFFFFFFFF, 0xFFFFFFFF);
		CLines::RenderLineWithClipping(
			verts[1].x, verts[1].y, verts[1].z,
			verts[3].x, verts[3].y, verts[3].z,
			0xFFFFFFFF, 0xFFFFFFFF);
		CLines::RenderLineWithClipping(
			verts[3].x, verts[3].y, verts[3].z,
			verts[2].x, verts[2].y, verts[2].z,
			0xFFFFFFFF, 0xFFFFFFFF);
		CLines::RenderLineWithClipping(
			verts[2].x, verts[2].y, verts[2].z,
			verts[0].x, verts[0].y, verts[0].z,
			0xFFFFFFFF, 0xFFFFFFFF);

		CLines::RenderLineWithClipping(
			verts[4].x, verts[4].y, verts[4].z,
			verts[5].x, verts[5].y, verts[5].z,
			0xFFFFFFFF, 0xFFFFFFFF);
		CLines::RenderLineWithClipping(
			verts[5].x, verts[5].y, verts[5].z,
			verts[7].x, verts[7].y, verts[7].z,
			0xFFFFFFFF, 0xFFFFFFFF);
		CLines::RenderLineWithClipping(
			verts[7].x, verts[7].y, verts[7].z,
			verts[6].x, verts[6].y, verts[6].z,
			0xFFFFFFFF, 0xFFFFFFFF);
		CLines::RenderLineWithClipping(
			verts[6].x, verts[6].y, verts[6].z,
			verts[4].x, verts[4].y, verts[4].z,
			0xFFFFFFFF, 0xFFFFFFFF);

		CLines::RenderLineWithClipping(
			verts[0].x, verts[0].y, verts[0].z,
			verts[4].x, verts[4].y, verts[4].z,
			0xFFFFFFFF, 0xFFFFFFFF);
		CLines::RenderLineWithClipping(
			verts[1].x, verts[1].y, verts[1].z,
			verts[5].x, verts[5].y, verts[5].z,
			0xFFFFFFFF, 0xFFFFFFFF);
		CLines::RenderLineWithClipping(
			verts[2].x, verts[2].y, verts[2].z,
			verts[6].x, verts[6].y, verts[6].z,
			0xFFFFFFFF, 0xFFFFFFFF);
		CLines::RenderLineWithClipping(
			verts[3].x, verts[3].y, verts[3].z,
			verts[7].x, verts[7].y, verts[7].z,
			0xFFFFFFFF, 0xFFFFFFFF);
	}

	// triangles Зелёные
	for (i = 0; i < colModel->m_nNumOfTriangles; i++) {
		colModel->GetTrianglePoint(verts[0], colModel->m_pTriangles[i].m_nVertA);
		colModel->GetTrianglePoint(verts[1], colModel->m_pTriangles[i].m_nVertB);
		colModel->GetTrianglePoint(verts[2], colModel->m_pTriangles[i].m_nVertC);
		verts[0] = *mat * verts[0];
		verts[1] = *mat * verts[1];
		verts[2] = *mat * verts[2];
		CLines::RenderLineWithClipping(
			verts[0].x, verts[0].y, verts[0].z,
			verts[1].x, verts[1].y, verts[1].z,
			0x00FF00FF, 0x00FF00FF);
		CLines::RenderLineWithClipping(
			verts[0].x, verts[0].y, verts[0].z,
			verts[2].x, verts[2].y, verts[2].z,
			0x00FF00FF, 0x00FF00FF);
		CLines::RenderLineWithClipping(
			verts[1].x, verts[1].y, verts[1].z,
			verts[2].x, verts[2].y, verts[2].z,
			0x00FF00FF, 0x00FF00FF);
	}

	RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
	RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);
	RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)FALSE);
	RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void*)TRUE);
	RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)TRUE);
}

void DrawColModel_Coloured(CMatrix* mat, CColModel* colModel)
{
	if ((!mat) || (!colModel)) { return; }
	int i;
	int s;
	float f;
	CVector verts[8];
	CVector min, max;
	int r, g, b;
	RwImVertexIndex* iptr;
	RwIm3DVertex* vptr;

	RenderBuffer::ClearRenderBuffer();
	RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void*)TRUE);
	RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
	RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
	RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);
	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, nullptr);

	for (i = 0; i < colModel->m_nNumOfTriangles; i++) {
		colModel->GetTrianglePoint(verts[0], colModel->m_pTriangles[i].m_nVertA);
		colModel->GetTrianglePoint(verts[1], colModel->m_pTriangles[i].m_nVertB);
		colModel->GetTrianglePoint(verts[2], colModel->m_pTriangles[i].m_nVertC);
		verts[0] = *mat * verts[0];
		verts[1] = *mat * verts[1];
		verts[2] = *mat * verts[2];

		// game doesn't do this
		r = 255;
		g = 128;
		b = 0;

		s = colModel->m_pTriangles[i].m_nMaterial;
		f = (s & 0xF) / 32.0f + 0.5f;
		switch (CSurfaceTable::GetAdhesionGroup(s)) {
		case ADHESIVE_RUBBER:
			r = f * 255.0f;
			g = 0;
			b = 0;
			break;
		case ADHESIVE_HARD:
			r = f * 255.0f;
			g = f * 255.0f;
			b = f * 128.0f;
			break;
		case ADHESIVE_ROAD:
			r = f * 128.0f;
			g = f * 128.0f;
			b = f * 128.0f;
			break;
		case ADHESIVE_LOOSE:
			r = 0;
			g = f * 255.0f;
			b = 0;
			break;
		case ADHESIVE_WET:
			r = 0;
			g = 0;
			b = f * 255.0f;
			break;
		default:
			// this doesn't make much sense
			r *= f;
			g *= f;
			b *= f;
		}

		if (s == SURFACE_TRANSPARENT_CLOTH || s == SURFACE_METAL_CHAIN_FENCE ||
			s == SURFACE_TRANSPARENT_STONE || s == SURFACE_SCAFFOLD_POLE)
			if (CTimer::m_FrameCounter & 1) {
				r = 0;
				g = 0;
				b = 0;
			}

		if (s > SURFACE_METAL_GATE) {
			r = _RandVUKL(0, 256);
			g = _RandVUKL(0, 256);
			b = _RandVUKL(0, 256);
			printf("Illegal surfacetype:%d on MI:\n", s);
		}

		RenderBuffer::StartStoring(6, 3, &iptr, &vptr);
		RwIm3DVertexSetRGBA(&vptr[0], r, g, b, 255);
		RwIm3DVertexSetRGBA(&vptr[1], r, g, b, 255);
		RwIm3DVertexSetRGBA(&vptr[2], r, g, b, 255);
		RwIm3DVertexSetU(&vptr[0], 0.0f);
		RwIm3DVertexSetV(&vptr[0], 0.0f);
		RwIm3DVertexSetU(&vptr[1], 0.0f);
		RwIm3DVertexSetV(&vptr[1], 1.0f);
		RwIm3DVertexSetU(&vptr[2], 1.0f);
		RwIm3DVertexSetV(&vptr[2], 1.0f);
		RwIm3DVertexSetPos(&vptr[0], verts[0].x, verts[0].y, verts[0].z);
		RwIm3DVertexSetPos(&vptr[1], verts[1].x, verts[1].y, verts[1].z);
		RwIm3DVertexSetPos(&vptr[2], verts[2].x, verts[2].y, verts[2].z);
		iptr[0] = 0; iptr[1] = 1; iptr[2] = 2;
		iptr[3] = 0; iptr[4] = 2; iptr[5] = 1;
		RenderBuffer::StopStoring();
	}

	for (i = 0; i < colModel->m_nNumOfBoxes; i++) {
		min = colModel->m_pBoxes[i].m_vecMin;
		max = colModel->m_pBoxes[i].m_vecMax;

		verts[0] = *mat * CVector(min.x, min.y, min.z);
		verts[1] = *mat * CVector(min.x, min.y, max.z);
		verts[2] = *mat * CVector(min.x, max.y, min.z);
		verts[3] = *mat * CVector(min.x, max.y, max.z);
		verts[4] = *mat * CVector(max.x, min.y, min.z);
		verts[5] = *mat * CVector(max.x, min.y, max.z);
		verts[6] = *mat * CVector(max.x, max.y, min.z);
		verts[7] = *mat * CVector(max.x, max.y, max.z);

		s = colModel->m_pBoxes[i].m_surface.material;
		f = (s & 0xF) / 32.0f + 0.5f;
		switch (CSurfaceTable::GetAdhesionGroup(s)) {
		case ADHESIVE_RUBBER:
			r = f * 255.0f;
			g = 0;
			b = 0;
			break;
		case ADHESIVE_HARD:
			r = f * 255.0f;
			g = f * 255.0f;
			b = f * 128.0f;
			break;
		case ADHESIVE_ROAD:
			r = f * 128.0f;
			g = f * 128.0f;
			b = f * 128.0f;
			break;
		case ADHESIVE_LOOSE:
			r = 0;
			g = f * 255.0f;
			b = 0;
			break;
		case ADHESIVE_WET:
			r = 0;
			g = 0;
			b = f * 255.0f;
			break;
		default:
			// this doesn't make much sense
			r *= f;
			g *= f;
			b *= f;
		}

		if (s == SURFACE_TRANSPARENT_CLOTH || s == SURFACE_METAL_CHAIN_FENCE ||
			s == SURFACE_TRANSPARENT_STONE || s == SURFACE_SCAFFOLD_POLE)
			if (CTimer::m_FrameCounter & 1) {
				r = 0;
				g = 0;
				b = 0;
			}

		RenderBuffer::StartStoring(36, 8, &iptr, &vptr);
		RwIm3DVertexSetRGBA(&vptr[0], r, g, b, 255);
		RwIm3DVertexSetRGBA(&vptr[1], r, g, b, 255);
		RwIm3DVertexSetRGBA(&vptr[2], r, g, b, 255);
		RwIm3DVertexSetRGBA(&vptr[3], r, g, b, 255);
		RwIm3DVertexSetRGBA(&vptr[4], r, g, b, 255);
		RwIm3DVertexSetRGBA(&vptr[5], r, g, b, 255);
		RwIm3DVertexSetRGBA(&vptr[6], r, g, b, 255);
		RwIm3DVertexSetRGBA(&vptr[7], r, g, b, 255);
		RwIm3DVertexSetU(&vptr[0], 0.0f);
		RwIm3DVertexSetV(&vptr[0], 0.0f);
		RwIm3DVertexSetU(&vptr[1], 0.0f);
		RwIm3DVertexSetV(&vptr[1], 1.0f);
		RwIm3DVertexSetU(&vptr[2], 1.0f);
		RwIm3DVertexSetV(&vptr[2], 1.0f);
		RwIm3DVertexSetU(&vptr[3], 0.0f);
		RwIm3DVertexSetV(&vptr[3], 0.0f);
		RwIm3DVertexSetU(&vptr[4], 0.0f);
		RwIm3DVertexSetV(&vptr[4], 1.0f);
		RwIm3DVertexSetU(&vptr[5], 1.0f);
		RwIm3DVertexSetV(&vptr[5], 1.0f);
		RwIm3DVertexSetU(&vptr[6], 0.0f);
		RwIm3DVertexSetV(&vptr[6], 1.0f);
		RwIm3DVertexSetU(&vptr[7], 1.0f);
		RwIm3DVertexSetV(&vptr[7], 1.0f);
		RwIm3DVertexSetPos(&vptr[0], verts[0].x, verts[0].y, verts[0].z);
		RwIm3DVertexSetPos(&vptr[1], verts[1].x, verts[1].y, verts[1].z);
		RwIm3DVertexSetPos(&vptr[2], verts[2].x, verts[2].y, verts[2].z);
		RwIm3DVertexSetPos(&vptr[3], verts[3].x, verts[3].y, verts[3].z);
		RwIm3DVertexSetPos(&vptr[4], verts[4].x, verts[4].y, verts[4].z);
		RwIm3DVertexSetPos(&vptr[5], verts[5].x, verts[5].y, verts[5].z);
		RwIm3DVertexSetPos(&vptr[6], verts[6].x, verts[6].y, verts[6].z);
		RwIm3DVertexSetPos(&vptr[7], verts[7].x, verts[7].y, verts[7].z);
		iptr[0] = 0; iptr[1] = 1; iptr[2] = 2;
		iptr[3] = 1; iptr[4] = 3; iptr[5] = 2;
		iptr[6] = 1; iptr[7] = 5; iptr[8] = 7;
		iptr[9] = 1; iptr[10] = 7; iptr[11] = 3;
		iptr[12] = 2; iptr[13] = 3; iptr[14] = 7;
		iptr[15] = 2; iptr[16] = 7; iptr[17] = 6;
		iptr[18] = 0; iptr[19] = 5; iptr[20] = 1;
		iptr[21] = 0; iptr[22] = 4; iptr[23] = 5;
		iptr[24] = 0; iptr[25] = 2; iptr[26] = 4;
		iptr[27] = 2; iptr[28] = 6; iptr[29] = 4;
		iptr[30] = 4; iptr[31] = 6; iptr[32] = 7;
		iptr[33] = 4; iptr[34] = 7; iptr[35] = 5;
		RenderBuffer::StopStoring();
	}

	RenderBuffer::RenderStuffInBuffer();
	RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
	RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);
	RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)FALSE);
	RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void*)TRUE);
	RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)TRUE);
}


void CreateSimpleBoxCollision(int modelindex, CVector sz, CVector of = CVector(0.0f, 0.0f, 0.0f)) // BY DIKTOR
{
	// full size  Но куб должен иметь пивот ровно в центре куба! NOT -SZ!!
	// в отладчике есть также сфера у простого бокса
	//DrawColModel WHITE
	CModelInfo::ms_modelInfoPtrs[modelindex]->m_pColModel->m_pBoxes[0].m_vecMin = CVector((-sz.x / 2) + of.x, (-sz.y / 2) + of.y, (-sz.z / 2) + of.z); // от центра
	CModelInfo::ms_modelInfoPtrs[modelindex]->m_pColModel->m_pBoxes[0].m_vecMax = CVector((sz.x / 2) + of.x, (sz.y / 2) + of.y, (sz.z / 2) + of.z);

	//DrawColModel RED
	CModelInfo::ms_modelInfoPtrs[modelindex]->m_pColModel->m_boundBox.m_vecMin = CVector((-sz.x / 2) + of.x, (-sz.y / 2) + of.y, (-sz.z / 2) + of.z);
	CModelInfo::ms_modelInfoPtrs[modelindex]->m_pColModel->m_boundBox.m_vecMax = CVector((sz.x / 2) + of.x, (sz.y / 2) + of.y, (sz.z / 2) + of.z);

	CModelInfo::ms_modelInfoPtrs[modelindex]->m_bDoWeOwnTheColModel = true;
	CModelInfo::ms_modelInfoPtrs[modelindex]->m_pColModel->m_nNumOfBoxes = 1;
	//delete of; // ?
}

void CreateSimpleBoxCollision(CBaseModelInfo*& mi, CVector sz, CVector of = CVector(0.0f, 0.0f, 0.0f)) // BY DIKTOR
{ // 2 точки для смещения центра
	if (!mi) { return; }
	// full size  Но куб должен иметь пивот ровно в центре куба! NOT -SZ!!
	//DrawColModel WHITE
	mi->m_pColModel->m_pBoxes[0].m_vecMin = CVector((-sz.x / 2) + of.x, (-sz.y / 2) + of.y, (-sz.z / 2) + of.z); // от центра
	mi->m_pColModel->m_pBoxes[0].m_vecMax = CVector((sz.x / 2) + of.x, (sz.y / 2) + of.y, (sz.z / 2) + of.z);

	//DrawColModel RED
	mi->m_pColModel->m_boundBox.m_vecMin = CVector((-sz.x / 2) + of.x, (-sz.y / 2) + of.y, (-sz.z / 2) + of.z);
	mi->m_pColModel->m_boundBox.m_vecMax = CVector((sz.x / 2) + of.x, (sz.y / 2) + of.y, (sz.z / 2) + of.z);

	mi->m_bDoWeOwnTheColModel = true;
	mi->m_pColModel->m_nNumOfBoxes = 1;
	//delete of; // ?
}


float XDBG = 0.0f, YDBG = 0.0f, ZDBG = 0.0f;
float XOFFDBG = 0.0f, YOFFDBG = 0.0f, ZOFFDBG = 0.0f;
void OnTick_DebugSizeCollisionObject(CObject*& obj)
{
	if (!obj) { return; }
	DrawColModel(&(obj->m_matrix), CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex]->m_pColModel);

#define STEP 0.1f
#define X 'X'
#define Y 'Y'
#define Z 'Z'
#define RESIZE_KEY VK_SHIFT
#define OFFSET_KEY VK_MENU // mb alt? VK_SPACE  VK_MENU

	// OFFSET
	if ((GetAsyncKeyState(OFFSET_KEY) & 0x8000) && (GetAsyncKeyState(RESIZE_KEY) & 0x8000) && (GetAsyncKeyState(X) & 0x8000)) { XOFFDBG -= STEP; }
	else if ((GetAsyncKeyState(OFFSET_KEY) & 0x8000) && (GetAsyncKeyState(X) & 0x8000)) { XOFFDBG += STEP; }
	else if ((GetAsyncKeyState(OFFSET_KEY) & 0x8000) && (GetAsyncKeyState(RESIZE_KEY) & 0x8000) && (GetAsyncKeyState(Y) & 0x8000)) { YOFFDBG -= STEP; }
	else if ((GetAsyncKeyState(OFFSET_KEY) & 0x8000) && (GetAsyncKeyState(Y) & 0x8000)) { YOFFDBG += STEP; }
	else if ((GetAsyncKeyState(OFFSET_KEY) & 0x8000) && (GetAsyncKeyState(RESIZE_KEY) & 0x8000) && (GetAsyncKeyState(Z) & 0x8000)) { ZOFFDBG -= STEP; }
	else if ((GetAsyncKeyState(OFFSET_KEY) & 0x8000) && (GetAsyncKeyState(Z) & 0x8000)) { ZOFFDBG += STEP; }

	// SIZE
	else if ((GetAsyncKeyState(RESIZE_KEY) & 0x8000) && (GetAsyncKeyState(X) & 0x8000)) { XDBG -= STEP; }
	else if ((GetAsyncKeyState(X) & 0x8000)) { XDBG += STEP; }
	else if ((GetAsyncKeyState(RESIZE_KEY) & 0x8000) && (GetAsyncKeyState(Y) & 0x8000)) { YDBG -= STEP; }
	else if ((GetAsyncKeyState(Y) & 0x8000)) { YDBG += STEP; }
	else if ((GetAsyncKeyState(RESIZE_KEY) & 0x8000) && (GetAsyncKeyState(Z) & 0x8000)) { ZDBG -= STEP; }
	else if ((GetAsyncKeyState(Z) & 0x8000)) { ZDBG += STEP; }


	else if ((GetAsyncKeyState('R') & 0x8000)) // RESET
	{
		XDBG = YDBG = ZDBG = 0.0f;
		XOFFDBG = YOFFDBG = ZOFFDBG = 0.0f;
	}
	else { return; }

	//if ((XDBG == 0.0f) && (YDBG == 0.0f) && (ZDBG == 0.0f)) // tmp dbg
	//{
	//	//float lx = 0.0f, ly = 0.0f, lz = 0.0f;
	//	////mi->m_pColModel->m_pBoxes[0].m_vecMax
	//	//CVector max = (CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex])->m_pColModel->m_pBoxes[0].m_vecMax;
	//	//CVector min = (CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex])->m_pColModel->m_pBoxes[0].m_vecMin;
	//	//XDBG = max.x + min.x
	//	CVector sz = CVector(5.42563f, 0.086548f, 4.74647f);
	//	XDBG = sz.x; YDBG = sz.y; ZDBG = sz.z;
	//}

	std::cout << "X: " << XDBG << " Y: " << YDBG << " Z: " << ZDBG << "\n";
	std::cout << "XOFF: " << XOFFDBG << " YOFF: " << YOFFDBG << " ZOFF: " << ZOFFDBG << "\n\n";
	CreateSimpleBoxCollision(obj->m_nModelIndex, CVector(XDBG, YDBG, ZDBG), CVector(XOFFDBG, YOFFDBG, ZOFFDBG));
	//CreateSimpleBoxCollision((CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex]), CVector(5.42563f, 0.086548f, 4.74647f), CVector(0.0f, 0.0f, 0.0f));
#undef STEP
#undef X
#undef Y
#undef Z
#undef RESIZE_KEY
#undef OFFSET_KEY
}













// Fix Colls
void OnFixModels(CBaseModelInfo*& mi) // get debug sizes from OnTick_DebugSizeCollisionObject !!
{
	//return;
	if (!mi) { return; }
	//CModelInfo::ms_modelInfoPtrs[gPortland.m_pDoorOne->m_nModelIndex]->m_pColModel->m_bOwnsCollisionVolumes = false;

	//std::cout << "FIXING " << (char*)&(*mi->m_szName) << ": 0x" << (void*)mi << "\n";
	// full size  Но куб должен иметь пивот ровно в центре куба! NOT -SZ!!
	if (!strcmp((char*)&(*mi->m_szName), "ind_slidedoor")) //gPortland
	{
		CreateSimpleBoxCollision(mi, CVector(6.0f, 0.1f, 5.4f), CVector(-0.1f, -0.1f, -0.4f));
	}
	else if (!strcmp((char*)&(*mi->m_szName), "door4_garage")) // gStauntonIsland
	{
		//CreateSimpleBoxCollision(mi, CVector(6.0f, 0.1f, 5.4f), CVector(-0.1f, -0.1f, -0.4f));
	}
	//else if (!strcmp((char*)&(*mi->m_szName), "Sub_sprayshopdoor")) // gShoresideVale [HAVE COLLISION]
	{
		//CreateSimpleBoxCollision(mi, CVector(0.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 0.0f));
	}
}


//--HOOK---LOADING--COLLLISION
uint8_t work_buff[55000];
bool fix_resind = false;
struct ColHeader
{
	uint32_t ident;
	uint32_t size;
};
void MyLoadCollisionFile(const char* filename)
{
	int fd;
	char modelname[24];
	CBaseModelInfo* mi;
	ColHeader header;
	//CColModel* respray_ind_model = new CColModel;
	//bool fix_found = false;

	//printf("Loading collision file %s\n", filename); //--------------
	fd = CFileMgr::OpenFile(filename, "rb");

	while (CFileMgr::Read(fd, (char*)&header, sizeof(header))) {
		//assert(header.ident == 'LLOC'); // ------------
		CFileMgr::Read(fd, (char*)work_buff, header.size);
		memcpy(modelname, work_buff, 24);

		mi = CModelInfo::GetModelInfo(modelname, nullptr);
		//if (strcmp(modelname, "ind_slidedoor") == 0) { std::cout << "!!!!!!!\n"; }  // 292 ind_slidedoor  INDUSTNW\INDUSTNW.col

		if (mi) {
			//ind_slidedoor ind_plyrwoor
			//if (!strcmp(modelname, "ind_plyrwoor")) { CFileLoader::LoadCollisionModel(work_buff + 24, *respray_ind_model, modelname); fix_found = true; }
			if (mi->m_pColModel) {
				CFileLoader::LoadCollisionModel(work_buff + 24, *mi->m_pColModel, modelname);
			}
			else {
				CColModel* model = new CColModel;
				CFileLoader::LoadCollisionModel(work_buff + 24, *model, modelname);
				//mi->SetColModel(model, true);
				mi->m_pColModel = model;
				mi->m_bDoWeOwnTheColModel = true;
			}
			OnFixModels(mi); // custom
		}
		else {
			printf("colmodel %s can't find a modelinfo\n", modelname);
		}
	}

	//if (fix_found && !fix_resind)
	//{
	//	mi = CModelInfo::GetModelInfo("ind_slidedoor", nullptr);
	//	//if (mi) { std::cout << "++++++++\n"; }
	//	if (mi) {
	//		std::cout << "Fix\n";
	//		mi->m_pColModel = respray_ind_model;
	//		mi->m_bDoWeOwnTheColModel = true;
	//		fix_resind = true;
	//	}
	//}

	CFileMgr::CloseFile(fd);
}
void __cdecl HK_LoadCollisionFile(const char* filename)
{
	//std::cout << "HK_LoadCollisionFile(" << filename << ");" << "\n";
	auto LoadCollisionFile = (void(__cdecl*)(const char*))0x478B20;
	//LoadCollisionFile(filename);
	MyLoadCollisionFile(filename);
}
void Init_PatchHooks()
{
	//return;
	plugin::patch::RedirectCall(0x4763B2, HK_LoadCollisionFile); // CFileLoader::LoadLevel(int filepath)
	plugin::patch::RedirectCall(0x476589, HK_LoadCollisionFile); // CFileLoader::LoadCollisionFromDatFile(int a1)
}





// TEST BLOCK
//float GetAnyZCoord(CVector point)
//{
//	//CCollision::LoadCollisionWhenINeedIt(bool forceChange)
//	//	l = GetCollisionInSector(*CWorld::GetSector(x, y));
//
//	//CGame::currLevel = CTheZones::GetLevelFromPosition(&point);
//	CCollision::SortOutCollisionAfterLoad();
//	CStreaming::LoadScene(point);
//	float z = CWorld::FindGroundZForCoord(point.x, point.y);
//	return z;
//}





void CopyColModel(CColModel* my, CColModel*& other) // test this
{
	if (!my) { return; }
	if (!other) { other = new CColModel; } // can bu return with &
	//if (!other) { return; }

	int i;
	int numVerts;

	my->m_boundSphere = other->m_boundSphere;
	my->m_boundBox = other->m_boundBox;

	// copy spheres
	if (other->m_nNumOfSpheres) {
		if (my->m_nNumOfSpheres != other->m_nNumOfSpheres) {
			my->m_nNumOfSpheres = other->m_nNumOfSpheres;
			if (my->m_pSpheres)
				RwFree(my->m_pSpheres);
			my->m_pSpheres = (CColSphere*)RwMalloc(my->m_nNumOfSpheres * sizeof(CColSphere));
		}
		for (i = 0; i < my->m_nNumOfSpheres; i++)
			my->m_pSpheres[i] = other->m_pSpheres[i];
	}
	else {
		my->m_nNumOfSpheres = 0;
		if (my->m_pSpheres)
			RwFree(my->m_pSpheres);
		my->m_pSpheres = nullptr;
	}

	// copy lines
	if (other->m_nNumOfLines) {
		if (my->m_nNumOfLines != other->m_nNumOfLines) {
			my->m_nNumOfLines = other->m_nNumOfLines;
			if (my->m_pLines)
				RwFree(my->m_pLines);
			my->m_pLines = (CColLine*)RwMalloc(my->m_nNumOfLines * sizeof(CColLine));
		}
		for (i = 0; i < my->m_nNumOfLines; i++)
		{
			//my->m_pLines[i] = other->m_pLines[i];
			my->m_pLines[i].m_vecStart = other->m_pLines[i].m_vecStart;
			my->m_pLines[i].field_C = other->m_pLines[i].field_C;
			my->m_pLines[i].m_vecEnd = other->m_pLines[i].m_vecEnd;
			my->m_pLines[i].field_1C = other->m_pLines[i].field_1C;
		}
	}
	else {
		my->m_nNumOfLines = 0;
		if (my->m_pLines)
			RwFree(my->m_pLines);
		my->m_pLines = nullptr;
	}

	// copy boxes
	if (other->m_nNumOfBoxes) {
		if (my->m_nNumOfBoxes != other->m_nNumOfBoxes) {
			my->m_nNumOfBoxes = other->m_nNumOfBoxes;
			if (my->m_pBoxes)
				RwFree(my->m_pBoxes);
			my->m_pBoxes = (CColBox*)RwMalloc(my->m_nNumOfBoxes * sizeof(CColBox));
		}
		for (i = 0; i < my->m_nNumOfBoxes; i++)
			my->m_pBoxes[i] = other->m_pBoxes[i];
	}
	else {
		my->m_nNumOfBoxes = 0;
		if (my->m_pBoxes)
			RwFree(my->m_pBoxes);
		my->m_pBoxes = nullptr;
	}

	// copy mesh
	if (other->m_nNumOfTriangles) {
		// copy vertices
		numVerts = 0;
		for (i = 0; i < other->m_nNumOfTriangles; i++) {
			if (other->m_pTriangles[i].m_nVertA > numVerts)
				numVerts = other->m_pTriangles[i].m_nVertA;
			if (other->m_pTriangles[i].m_nVertB > numVerts)
				numVerts = other->m_pTriangles[i].m_nVertB;
			if (other->m_pTriangles[i].m_nVertC > numVerts)
				numVerts = other->m_pTriangles[i].m_nVertC;
		}
		numVerts++;
		if (my->m_pVertices)
			RwFree(my->m_pVertices);
		if (numVerts) {
			my->m_pVertices = (CompressedVector*)RwMalloc(numVerts * sizeof(CompressedVector));
			for (i = 0; i < numVerts; i++)
				my->m_pVertices[i] = other->m_pVertices[i];
		}

		// copy triangles
		if (my->m_nNumOfTriangles != other->m_nNumOfTriangles) {
			my->m_nNumOfTriangles = other->m_nNumOfTriangles;
			if (my->m_pTriangles)
				RwFree(my->m_pTriangles);
			my->m_pTriangles = (CColTriangle*)RwMalloc(my->m_nNumOfTriangles * sizeof(CColTriangle));
		}
		for (i = 0; i < my->m_nNumOfTriangles; i++)
			my->m_pTriangles[i] = other->m_pTriangles[i];
	}
	else {
		my->m_nNumOfTriangles = 0;
		if (my->m_pTriangles)
			RwFree(my->m_pTriangles);
		my->m_pTriangles = nullptr;
		if (my->m_pVertices)
			RwFree(my->m_pVertices);
		my->m_pVertices = nullptr;
	}
}


bool TryFoundAndPrintTexes(CObject*& pObj)
{
	if (!pObj) { /*std::cout << "!pObj\n";*/ return false; }
	RwObject* ro = pObj->m_pRwObject;
	if (!ro) { /*std::cout << "!ro\n";*/ return false; }
	RpClump* rc = pObj->m_pRwClump;
	if (!rc) { /*std::cout << "!rc\n";*/ return false; }
	RpAtomic* rpAtomic = pObj->m_pRwAtomic;
	if (!rpAtomic) { /*std::cout << "!rpAtomic\n";*/ return false; }
	// RpAtomic = RpClump = RwObject    RwObject = (RpClump,RpAtomic)
	//std::cout << "ro: 0x" << ro << "\n";
	//std::cout << "rc: 0x" << rc << "\n";
	//std::cout << "rpAtomic: 0x" << rpAtomic << "\n";
	RpGeometry* geo = rpAtomic->geometry;
	if (!geo) { /*std::cout << "!geo\n";*/ return false; }
	RpMaterialList matList = geo->matList;
	//if (!matList) { continue; }
	//std::cout << "OBJ FINDER: 0x" << pObj << "\n";
	for (int i = 0; i < matList.numMaterials; ++i)
	{
		RpMaterial* mat = matList.materials[i];

		//if (!strcmp(mat->texture->name, "Industdoor10")) // 0 index
		//{
		//	RwTexDictionary* m_txd = CFileLoader::LoadTexDictionary(GAME_PATH((char*)"models\\DESP_SPRITE.txd"));
		//	RwTexture* m_WheelTex = GetFirstTexture(m_txd);
		//	matList.materials[0]->texture = m_WheelTex;
		//}

		if (mat && mat->texture) {
			const char* textureName = mat->texture->name;
			printf("[obj: 0x%p] %d: %s \n", pObj, i, textureName);
		}
		//else { debug("!Material %d .", i); }
	}
	std::cout << "\n\n";
}


void UDumpDoorsTxds()
{
#define NUM_GARAGES 32

	// portland Industdoor10
	for (int gi = 0; gi < NUM_GARAGES; gi++)
	{
		CGarage& gar = CGarages::aGarages[gi]; // portland 21?
		if (gar.m_nType != GARAGE_TYPE_PAYNSPRAY) { continue; }
		CObject* gardoor = gar.m_pDoorOne;
		if (!gardoor) { /*std::cout << "!gardoor\n";*/ continue; }
		TryFoundAndPrintTexes(gardoor);
	}
}



// PrintCenterPoint 0, 0 [RR!!]
//void PrintRotatedTex(RwTexture* pTex, Point& PrintCenterPoint, float fDegree, float Scalex = 1.0f, float Scaley = 1.0f, Point* FrameSize = nullptr)
//{
//	// можно добавить скейл текстуры, оффсеты по текстуре 0.0 1.0
//	if (!pTex) { return; } // pFrameSize размер подокошка, null = размеры tex
//	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, pTex->raster);
//	Point* lpTexSize = new Point(pTex->raster->originalWidth, pTex->raster->originalHeight);
//	Point* lpFrameSize = FrameSize ? FrameSize : new Point(pTex->raster->originalWidth * Scalex, pTex->raster->originalHeight * Scaley);
//	//DumpTexSize(pTex);
//	//std::cout << "pTex: 0x" << pTex << "\n";
//
//	CRect screenRect( // выделяем область подокошка в игре
//		SCREEN_COORD_RIGHT(PrintCenterPoint.x + (lpFrameSize->x / 2.0f)),     // X-координата верхнего левого угла на экране
//		SCREEN_COORD_BOTTOM(PrintCenterPoint.y + (lpFrameSize->y / 2.0f)),    // Y-координата верхнего левого угла на экране
//
//		SCREEN_COORD_RIGHT(PrintCenterPoint.x - (lpFrameSize->x / 2.0f)),              // X-координата правого нижнего угла на экране
//		SCREEN_COORD_BOTTOM(PrintCenterPoint.y - (lpFrameSize->y / 2.0f))              // Y-координата правого нижнего угла на экране
//	);
//
//	//float FLX = (SZ_SPRITE.x - SZ_TXD_ELEMENT.x);
//	//float FLY = (SZ_SPRITE.y - SZ_TXD_ELEMENT.y);
//
//	//float FRX = SZ_SPRITE.x;
//	//float FRY = (SZ_SPRITE.y - SZ_TXD_ELEMENT.y);
//
//	//float RLX = (SZ_SPRITE.x - SZ_TXD_ELEMENT.x);
//	//float RLY = SZ_SPRITE.y;
//
//	//float RRX = SZ_SPRITE.x;
//	//float RRY = SZ_SPRITE.y;
//
//
//	//ShapeHelper::DrawTexturedRectangle(
//	//	screenRect,								  // Координаты на экране (игры)
//	//	CRGBA(255, 255, 255, 255),				  // Цвет текстуры
//	//	(FLX / lpTexSize->x), (FLY / lpTexSize->y), // Текстурные координаты верхнего левого угла на спрайте
//	//	(FRX / lpTexSize->x), (FRY / lpTexSize->y), // Текстурные координаты верхнего правого угла на спрайте
//
//	//	(RLX / lpTexSize->x), (RLY / lpTexSize->y), // Текстурные координаты нижнего левого угла на спрайте
//	//	(RRX / lpTexSize->x), (RRY / lpTexSize->y)  // Текстурные координаты нижнего правого угла на спрайте
//	//);
//
//	//ShapeHelper::DrawTexturedRectangle( // 0.0 1.0 отрисовка полной tex 0.5 будет половина точки
//	//	screenRect,								  // Координаты на экране (игры)
//	//	CRGBA(255, 255, 255, 255),				  // Цвет текстуры
//	//	0.0f, 0.0f, // FLX FLY // 0.0 начало текстуры, 1.0 конец
//	//	1.0f, 0.0f, // FRX FRY // 512*512 tex 0.5 будет 256*256
//	//	0.0f, 1.0f, // RLX RLY // это для рисовки подтекстур из tex
//	//	1.0f, 1.0f  // RRX RRY
//	//);
//
//	ShapeHelper::DrawRotatedTexturedRectangle( // 0.0 1.0 отрисовка полной tex 0.5 будет половина точки
//		screenRect,								  // Координаты на экране (игры)
//		SCREEN_COORD_RIGHT(PrintCenterPoint.x), SCREEN_COORD_BOTTOM(PrintCenterPoint.y), // точка вращения
//		fDegree,
//		CRGBA(255, 255, 255, 255),				  // Цвет текстуры
//		0.0f, 0.0f, // FLX FLY // 0.0 начало текстуры, 1.0 конец
//		1.0f, 0.0f, // FRX FRY // 512*512 tex 0.5 будет 256*256
//		0.0f, 1.0f, // RLX RLY // это для рисовки подтекстур из tex
//		1.0f, 1.0f  // RRX RRY
//	);
//
//	if (!FrameSize) { delete lpFrameSize; } // do not remove FrameSize pointer
//	delete lpTexSize;
//	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
//}
//
//void PrintTex(RwTexture* pTex, Point& PrintCenterPoint, float Scalex = 1.0f, float Scaley = 1.0f, Point* FrameSize = nullptr)
//{
//	if (!pTex) { return; }
//	PrintRotatedTex(pTex, PrintCenterPoint, 0.0f, Scalex, Scaley, FrameSize);
//}

float NormalizeDegree(float degree) // deg % 360 не учитывает -deg
{
	while (degree >= 360.0f) {
		degree -= 360.0f;
	}
	while (degree < 0.0f) {
		degree += 360.0f;
	}
	return degree;
}

void PatchColorFilter(bool disable = true)
{
	//int __thiscall CCamera::RenderMotionBlur(int this) //++
	//int __cdecl CMBlur::MotionBlurRender(int a1, char a2, char a3, char a4, char a5, int a6, int a7)
	//int __cdecl CMBlur::OverlayRender(int a1, int a2, int a3, int a4, signed int a5)

	//RenderMotionBlur -> MotionBlurRender -> OverlayRender
	void* RenderMotionBlur_Ptr = (void*)0x46F940;
	void* MotionBlurRender_Ptr = (void*)0x50AD70;
	void* OverlayRender_Ptr = (void*)0x50A9C0;

	// нестабильно
	//if (disable) { CheckPatchByte((((uintptr_t)RenderMotionBlur_Ptr) + 11), 0x74); } // anti crash check
	//else { CheckPatchByte((((uintptr_t)RenderMotionBlur_Ptr) + 11), 0xEB); }

	if (disable) { plugin::patch::SetChar((((uintptr_t)RenderMotionBlur_Ptr) + 11), 0xEB); } // disable filter [jmp]
	else { plugin::patch::SetChar((((uintptr_t)RenderMotionBlur_Ptr) + 11), 0x74); } // enable filter [jz]
}




//----------------------------------------------------------------------------------------
// patch additional tools
void SetString(int address, std::string str, bool vp = true) {
	for (size_t i = 0; i < str.length(); i++) { injector::WriteMemory(GetGlobalAddress(address++), str[i], vp); }
	injector::WriteMemory(GetGlobalAddress(address), '\0', vp);
}


inline void MakeJE(int address, int address_dest, bool vp = true) // 4b offset TOTAL 6b
{
	injector::WriteMemory<uint16_t>((injector::memory_pointer_tr)GetGlobalAddress(address), 0x840F, vp); // je 4b [je 1b is 0x74]
	injector::MakeRelativeOffset((injector::memory_pointer_tr)GetGlobalAddress(address) + 2, (injector::memory_pointer_tr)GetGlobalAddress(address_dest), 4, vp);
}

// return what??
inline injector::memory_pointer_raw MakeJE(injector::memory_pointer_tr at, injector::memory_pointer_raw dest, bool vp = true) // 4b offset TOTAL 6b
{
	auto p = injector::GetBranchDestination(at, vp);
	injector::WriteMemory<uint16_t>(at, 0x840F, vp); // je 4b [je 1b is 0x74]
	injector::MakeRelativeOffset(at + 2, dest, 4, vp);
	return p;
}