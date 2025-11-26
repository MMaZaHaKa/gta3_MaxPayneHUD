#pragma once
#include "Windows.h"
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>

#include "lib\bass.h"
#pragma comment(lib, "bass.lib")

#include "plugin.h"
using namespace plugin;


namespace AudioUtils
{
	//----------------------------------------------------FILE---TOOLS-------
	bool AU_FileExists(std::string& filePath) {
		std::ifstream file(filePath);
		return file.good();
	}

	std::vector<std::string> AU_FileReadAllLines(std::string filePath)
	{
		//if (is_valid_utf8(filePath)) { filePath = utf8_to_cp1251(filePath); }

		std::vector<std::string> lines;
		std::ifstream file(filePath);

		if (!file.is_open()) { return lines; }

		std::string line;
		while (std::getline(file, line)) {
			lines.push_back(line);
		}

		file.close();
		return lines;
	}

	std::string AU_FileReadAllText(std::string filePath)
	{
		//if (is_valid_utf8(filePath)) { filePath = utf8_to_cp1251(filePath); }

		std::ifstream file(filePath);
		std::string content;

		if (!file.is_open()) {
			//std::cerr << "Error opening the file." << std::endl;
			return content; // Return an empty string in case of an error.
		}

		std::string line;
		while (std::getline(file, line)) {
			content += line + '\n'; // Concatenate the line and a newline character.
		}

		file.close();
		return content;
	}

	std::vector<std::string> LoadAllFilesFromFolder(std::string folderPath, std::string ext = "ogg")
	{
		if (folderPath.back() != '\\' && folderPath.back() != '/') { folderPath += "\\"; }

		std::vector<std::string> oggFiles; // Создаем вектор для хранения путей к .ogg файлам
		WIN32_FIND_DATA findFileData;
		//HANDLE hFind = FindFirstFile((folderPath + "*.ogg").c_str(), &findFileData);
		HANDLE hFind = FindFirstFile((folderPath + "*." + ext).c_str(), &findFileData);

		if (hFind != INVALID_HANDLE_VALUE)
		{
			do
			{
				std::string filePath = folderPath + findFileData.cFileName;
				oggFiles.push_back(filePath);
				//std::cout << "ScanFile: " << filePath << "\n";
			} while (FindNextFile(hFind, &findFileData) != 0);

			FindClose(hFind);
		}

		return oggFiles;
	}
	//---------------------------------------------------!FILE---TOOLS------------------------



	//--------------------------SOUND---PLAY-------------
	//StopCurrentStream() stop sample play (example ogg)
	//StopLiveRadio() stop live radio. чтобы остановить всё вызови и то и то
#define LOG_AUIDIO_LOGIC_
#define USE_3D_BASS false // TODO
	//inline void StopLiveRadio();

	std::string gsCurrDir = ""; // a\b\ 
	std::vector<std::string> gvAudioPaths; // ~3sec

	HSAMPLE gStream = 0; // текущий поток
	bool gStreamNeed = false; // play/pause true, release false



	inline bool IsBASSInited() { return !(BASS_GetDevice() == -1); }

	bool Init_SoundSystem(bool use3d = USE_3D_BASS) // 3d todo funcs
	{
		if (IsBASSInited()) { return true; }
		if ((BASS_Init(-1, 44100, use3d ? BASS_DEVICE_3D : 0, 0, NULL) == FALSE)) { return false; }
		//if ((BASS_Init(-1, 44100, BASS_DEVICE_3D, 0, NULL) == FALSE)) { return false; }
		//if ((BASS_Init(-1, 44100, 0, 0, NULL) == FALSE)) { return false; }

		//if ((BASS_GetDevice() == -1) && (BASS_Init(-1, 44100, 0, 0, NULL) == FALSE)) { return false; }
		//if (BASS_Init(-1, 44100, 0, 0, NULL) == FALSE) { return false; }
		return true;
	}

	// Функция для остановки текущего потока и освобождения ресурсов
	// todo list streams not clear async
	void StopCurrentStream()
	{
		if (gStream != 0)
		{
			BASS_ChannelStop(gStream); // Остановка воспроизведения
			BASS_SampleFree(gStream);  // Освобождение ресурсов
			gStream = 0; // Сброс текущего потока
		}
	}

	bool IsSomthingPlaying() { return gStream != 0; }

	void SetPlaySyncPercentVolume(int percent_volume)
	{
		if (percent_volume < 0) { percent_volume = 0; }
		if (percent_volume > 100) { percent_volume = 100; }
		if (gStream) { BASS_ChannelSetAttribute(gStream, BASS_ATTRIB_VOL, percent_volume / 100.0f); }
	}

	void PlaySync(std::string sPath, int percent_vol = 20)
	{
		if ((!IsBASSInited()) && (!Init_SoundSystem()))
		{
#ifdef LOG_AUIDIO_LOGIC
			std::cout << "! IsBASSInited && !Init_SoundSystem PlayAsync()" << "\n";
#endif
			return;
		}

#ifdef LOG_AUIDIO_LOGIC
		std::cout << "Play(sPath) File Exists?: " << FileExists(sPath) << "\n";
#endif
		if (!AU_FileExists(sPath)) { std::cout << "!Play file" << "\n"; return; }

		StopCurrentStream(); // Остановка текущего потока перед воспроизведением нового

		// playing
		const char* gameRelativePath = plugin::paths::GetGameDirRelativePathA((char*)(sPath.c_str()));
		gStream = BASS_StreamCreateFile(FALSE, gameRelativePath, 0, 0, BASS_STREAM_PRESCAN); // Создание нового потока
		if (gStream == 0) { return; } // error
		BASS_ChannelSetAttribute(gStream, BASS_ATTRIB_VOL, (float)((percent_vol % 101) / 100.0f)); // volume (vol 0-100)
		BASS_ChannelPlay(gStream, FALSE); // Запуск воспроизведения
		// TODO List play with can removable?

		BASS_ChannelRemoveFX(gStream, -1); // Очистка эффектов
	}

	// todo global stream, semaphore (queue?), pause? free
	void PlayAsync(std::string sPath, int percent_vol = 20)
	{
		if ((!IsBASSInited()) && (!Init_SoundSystem()))
		{
#ifdef LOG_AUIDIO_LOGIC
			std::cout << "! IsBASSInited && !Init_SoundSystem PlayAsync()" << "\n";
#endif
			return;
		}

#ifdef LOG_AUIDIO_LOGIC
		std::cout << "Play(sPath) File Exists?: " << FileExists(sPath) << "\n";
#endif
		if (!AU_FileExists(sPath)) { std::cout << "!Play file" << "\n"; return; }

		// playing
		const char* gameRelativePath = plugin::paths::GetGameDirRelativePathA((char*)(sPath.c_str()));
		HSAMPLE stream = BASS_StreamCreateFile(FALSE, gameRelativePath, 0, 0, BASS_STREAM_PRESCAN); // stream
		if (stream == 0) { return; } // error
		BASS_ChannelSetAttribute(stream, BASS_ATTRIB_VOL, (float)((percent_vol % 101) / 100.0f)); // volume (vol 0-100)
		BASS_ChannelPlay(stream, FALSE); // Запуск воспроизведения
		// TODO List play with can removable? 

		BASS_ChannelRemoveFX(stream, -1); // Очистка эффектов
		BASS_SampleFree(stream); // Освобождение ресурсов после воспроизведения
	}

	void Play(std::string sPath, int percent_vol = 20, bool bSync = true)
	{
		if (bSync) { PlaySync(sPath, percent_vol); }
		else { PlayAsync(sPath, percent_vol); }
	}

	bool Init_SoundSystem_WithPath(std::string sSoundDir = "")
	{
		if (!Init_SoundSystem()) { return false; }
		//if ((BASS_GetDevice() == -1) && (BASS_Init(-1, 44100, 0, 0, NULL) == FALSE)) { return false; }
		//if (BASS_Init(-1, 44100, 0, 0, NULL) == FALSE) { return false; }
		if (sSoundDir != "")
		{
			gvAudioPaths = LoadAllFilesFromFolder(sSoundDir);
#ifdef LOG_AUIDIO_LOGIC
			std::cout << "gvAudioPaths.size(): " << gvAudioPaths.size() << "\n";
#endif
		}
		else
		{
#ifdef LOG_AUIDIO_LOGIC
			std::cout << "Init_SoundSystem() OK INIT" << "\n";
#endif
		}
		return true;
	}
	//--------------------------SOUND---PLAY-------------


	//----test block
//#include "bass_fx.hpp"
	void ApplyMyEchoEffect(HSTREAM stream) {
		if (!stream) { return; }

		HFX reverbFX = BASS_ChannelSetFX(stream, BASS_FX_DX8_REVERB, 0);
		if (reverbFX == 0) {
			std::cerr << "Не удалось установить эффект реверберации: " << BASS_ErrorGetCode() << std::endl;
			return;
		}

		// Настройка параметров реверберации
		BASS_DX8_REVERB reverb;
		//reverb.fInGain = 0.5f;       // Входной уровень
		//reverb.fReverbMix = 0.5f;    // Соотношение реверберации
		//reverb.fReverbTime = 1.0f;   // Время реверберации
		//reverb.fHighFreqRTRatio = 0.5f; // Высокочастотное соотношение

		//reverb.fInGain = 0.8f;       // Входной уровень
		//reverb.fReverbMix = 0.8f;    // Соотношение реверберации
		//reverb.fReverbTime = 0.8f;   // Время реверберации
		//reverb.fHighFreqRTRatio = 0.3f; // Высокочастотное соотношение

		reverb.fInGain = 0.0f;       // Входной уровень
		reverb.fReverbMix = 0.2f;    // Соотношение реверберации
		//reverb.fReverbTime = 200.8f;   // Время реверберации
		//reverb.fHighFreqRTRatio = 200.0f; // Высокочастотное соотношение

		// Применение параметров
		if (!BASS_FXSetParameters(reverbFX, &reverb)) {
			// Обработка ошибки
			std::cerr << "Не удалось применить параметры реверберации: " << BASS_ErrorGetCode() << std::endl;
		}
	}
	void ApplyMyParamEqEffect(HSTREAM stream) {
		if (!stream) { return; }

		HFX paramEqFX = BASS_ChannelSetFX(stream, BASS_FX_DX8_PARAMEQ, 0);
		if (paramEqFX == 0) {
			std::cerr << "Не удалось установить параметрический эквалайзер: " << BASS_ErrorGetCode() << std::endl;
			return;
		}

		BASS_DX8_PARAMEQ paramEq;
		paramEq.fCenter = 50.0f;     // Центральная частота
		paramEq.fBandwidth = 5.0f;     // Полоса пропускания
		paramEq.fGain = 200.0f;          // Усиление

		if (!BASS_FXSetParameters(paramEqFX, &paramEq)) {
			std::cerr << "Не удалось применить параметры параметрического эквалайзера: " << BASS_ErrorGetCode() << std::endl;
		}
	}

	//--------!test




	//---live radio streaming bolck
	HSTREAM gHLiveStream;
	bool gbIsPlayingLiveStream = false;
	int giLiveStreamPercentVolume = 20;
	void SetLiveRadioPercentVolume(int percent_volume)
	{
		if (gHLiveStream)
		{
			if (percent_volume < 0) { percent_volume = 0; }
			if (percent_volume > 100) { percent_volume = 100; }
			giLiveStreamPercentVolume = percent_volume;
			BASS_ChannelSetAttribute(gHLiveStream, BASS_ATTRIB_VOL, giLiveStreamPercentVolume / 100.0f);
		}
	}
	inline int getLiveRadioPercentVolume() { return giLiveStreamPercentVolume; }

	inline bool IsLiveRadioAudible(bool check_mute = false)
	{
		if (check_mute && (!getLiveRadioPercentVolume())) { return false; }
		return gbIsPlayingLiveStream && BASS_ChannelIsActive(gHLiveStream) == BASS_ACTIVE_PLAYING;
	}

	inline void StopLiveRadio()
	{
		if (gHLiveStream)
		{
			BASS_ChannelStop(gHLiveStream);
			BASS_StreamFree(gHLiveStream);
			gHLiveStream = NULL;
			gbIsPlayingLiveStream = false;
		}
	}

	// Функция DSP
	//void CALLBACK DSPPROC(HDSP handle, DWORD channel, void* buffer, DWORD length, void* user) {}

	void UpdatePosTEST(CVector vec)
	{
		BASS_3DVECTOR pos = { vec.x, vec.y, vec.z };    // Позиция слушателя
		BASS_3DVECTOR vel = { 0.0f, 0.0f, 0.0f };    // Скорость слушателя (здесь 0, так как он стоит на месте)
		BASS_3DVECTOR front = { 0.0f, 0.0f, 1.0f };  // Направление вперед
		BASS_3DVECTOR top = { 0.0f, 1.0f, 0.0f };    // Направление вверх

		BASS_Set3DPosition(&pos, &vel, &front, &top);
		BASS_Apply3D(); // Применить изменения
	}

	// Функция для установки станции (URL потока)
	bool SetLiveRadioStation(const char* url, int percent_volume = -1/*, bool tmptest = false*/) //SYNC!!!!! IF START ON FRAME => THIS FRAME IS BEEN LAG!!
	{
		if ((!IsBASSInited()) && (!Init_SoundSystem())) { return false; }
		StopLiveRadio();
		//if (gHLiveStream) { StopLiveRadio(); }
		//if (gHLiveStream) { BASS_StreamFree(gHLiveStream); }
		gHLiveStream = BASS_StreamCreateURL(url, 0, BASS_STREAM_BLOCK | BASS_STREAM_AUTOFREE, 0, 0);
		if (!gHLiveStream)
		{
#ifdef LOG_AUIDIO_LOGIC
			std::cerr << "Ошибка создания потока: " << BASS_ErrorGetCode() << std::endl;
#endif
			return false;
		}

		// test reverb
		//HDSP hHDSP = BASS_ChannelSetDSP(gHLiveStream, DSPPROC, 0, 0);
		//BASS_ChannelRemoveDSP(gHLiveStream, hHDSP);
		//hHDSP = BASS_ChannelSetFX(gHLiveStream, BASS_FX_BFX_REVERB, 0);
		//BASS_ChannelRemoveFX(gHLiveStream, hHDSP);

		// Установить параметры источника звука в 3D пространстве
		//BASS_3DVECTOR pos = { 875.2f, -306.7f, 8.6f }; // Позиция источника звука
		//BASS_Set3DFactors(1.0, 1.0, 1.0); // Установка факторов расстояния, ролл-офф и доплера
		//BASS_ChannelSet3DPosition(
		//	gHLiveStream,
		//	&pos,					   // Позиция источника звука
		//	NULL,                     // Нет необходимости устанавливать вектор направления вперед
		//	NULL                      // Нет необходимости устанавливать вектор направления вверх
		//);
		//BASS_Apply3D(); // Применить изменения


		//if (tmptest)
		//{
		//	//ApplyMyEchoEffect(gHLiveStream);
		//	//ApplyMyParamEqEffect(gHLiveStream);

		//	//ApplyChorusEffect(gHLiveStream);
		//	//ApplyCompressorEffect(gHLiveStream);
		//	//ApplyDistortionEffect(gHLiveStream);
		//	//ApplyEchoEffect(gHLiveStream);
		//	//ApplyFlangerEffect(gHLiveStream);
		//	//ApplyGargleEffect(gHLiveStream);
		//	//ApplyI3DL2ReverbEffect(gHLiveStream);
		//	//ApplyParamEqEffect(gHLiveStream);
		//	//ApplyReverbEffect(gHLiveStream);
		//	//ApplyVolumeEffect(gHLiveStream);
		//}

		//ApplyMyEchoEffect(gHLiveStream);

		SetLiveRadioPercentVolume((percent_volume < 0) ? giLiveStreamPercentVolume : percent_volume);
		gbIsPlayingLiveStream = true;
		BASS_ChannelPlay(gHLiveStream, FALSE);
		return true;
	}
	// async start
	/*struct RadioStationArgs { const char* url; int percent_volume; }; // 4 CreateThread
	DWORD CALLBACK SetLiveRadioStationEntry(LPVOID lpParameter)
	{
		RadioStationArgs* args = static_cast<RadioStationArgs*>(lpParameter);
		if (args) { SetLiveRadioStation(args->url, args->percent_volume); delete args; }
		return TRUE;
	}
	void SetLiveRadioStationAsync(const char* url, int percent_volume = -1)
	{
		RadioStationArgs* args = new RadioStationArgs{ url, percent_volume };
		HANDLE threadHandle = CreateThread(NULL, 0, SetLiveRadioStationEntry, args, 0, NULL);
	}*/
	/*void SetLiveRadioStationAsync(const char* url, int percent_volume = -1)
	{
		struct RadioStationArgs { const char* url; int percent_volume; };
		auto SetLiveRadioStationEntry = [](LPVOID lpParameter) -> DWORD
		{
			RadioStationArgs* args = static_cast<RadioStationArgs*>(lpParameter);
			if (args) { SetLiveRadioStation(args->url, args->percent_volume); delete args; }
			return TRUE;
		};

		RadioStationArgs* args = new RadioStationArgs{ url, percent_volume };
		HANDLE hThread = CreateThread(NULL, 0, SetLiveRadioStationEntry, args, 0, NULL);
		if (hThread) { CloseHandle(hThread); }
	}*/

	volatile bool isSLRSARunning = false;
	HANDLE hSLRSAEvent;
	void SetLiveRadioStationAsync(const char* url, int percent_volume = -1)
	{
		struct RadioStationArgs { const char* url; int percent_volume; };

		auto SetLiveRadioStationEntry = [](LPVOID lpParameter) -> DWORD
		{
			RadioStationArgs* args = static_cast<RadioStationArgs*>(lpParameter);
			if (args) { SetLiveRadioStation(args->url, args->percent_volume); delete args; }
			isSLRSARunning = false;
			SetEvent(hSLRSAEvent);
			return TRUE;
		};

		while (isSLRSARunning)
		{
			WaitForSingleObject(hSLRSAEvent, INFINITE);
			Sleep(0);
		}

		isSLRSARunning = true;
		hSLRSAEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

		RadioStationArgs* args = new RadioStationArgs{ url, percent_volume };
		HANDLE hThread = CreateThread(NULL, 0, SetLiveRadioStationEntry, args, 0, NULL);
		if (hThread) { CloseHandle(hThread); }
	}

	// --- test radio block
	//bool CPad_GetChar(CPad* pPad, int32_t c) { return pPad ? CPad::NewKeyState.standardKeys[c] : false; }

	//bool IsPressed = false;
	//void drawHudEvent()
	//{
	//	if (CPad_GetChar(CPad::GetPad(0), 'R') && (!IsPressed))
	//	{
	//		AusioUtils::SetLiveRadioStationAsync("https://online.kissfm.ua/KissFM_Deep_HD", 20);
	//		IsPressed = true;
	//	}
	//	else if (!CPad_GetChar(CPad::GetPad(0), 'R')) { IsPressed = false; }
	//}

	//void testlive() // once
	//{
	//	BASS_Init(-1, 44100, 0, 0, nullptr);
	//	HSTREAM stream = BASS_StreamCreateURL("https://online.kissfm.ua/KissFM_Deep_HD", 0, 0, nullptr, nullptr);
	//	if (stream == 0) {
	//		// Ошибка создания потока
	//		return;
	//	}
	//	BASS_ChannelSetAttribute(stream, BASS_ATTRIB_VOL, 0.1f);

	//	BASS_ChannelPlay(stream, FALSE);
	//}
	//------END----RADIO----BLOCK-----


	void FreeSoundSystem() // dont work
	{
		StopCurrentStream(); // Остановка и освобождение текущего потока
		StopLiveRadio();
		BASS_Free(); // Освобождение всех ресурсов библиотеки BASS
	}


	//------game handlers
	inline int GetGameVolumePercent(bool bSFX = false)
	{ // FrontEndMenuManager MAX VOL 128
#define FRONTEND_AUDIO_MAX 127
	//InitConsole();
	//std::cout << "FrontEndMenuManager.m_nPrefsSfxVolume: " << FrontEndMenuManager.m_nPrefsSfxVolume << "\n";
	//std::cout << "FrontEndMenuManager.m_nPrefsMusicVolume: " << FrontEndMenuManager.m_nPrefsMusicVolume << "\n\n";
	//return 20;
		int res = bSFX ? (FrontEndMenuManager.m_nPrefsSfxVolume * 100) / FRONTEND_AUDIO_MAX : (FrontEndMenuManager.m_nPrefsMusicVolume * 100) / FRONTEND_AUDIO_MAX;
		//std::cout << "bSFX:" << bSFX << " vol:" << res << "\n";
		return res;
#undef FRONTEND_AUDIO_MAX
	}

	// callbacks
	//void(__stdcall* OnEscMenuCB)(bool bIsLoad) = NULL;
	typedef void(__stdcall* OnEscMenuCBFunc)(bool bIsLoad);
	OnEscMenuCBFunc OnEscMenuCB = NULL;
	void SetOnEscMenuCB(void* CB) { OnEscMenuCB = (OnEscMenuCBFunc)CB; }

	typedef void(__stdcall* OnFrontendChangeSFXCBFunc)(uint8_t volume);
	OnFrontendChangeSFXCBFunc OnFrontendChangeSFXCB = NULL;
	void SetOnFrontendChangeSFXCB(void* CB) { OnFrontendChangeSFXCB = (OnFrontendChangeSFXCBFunc)CB; }

	typedef void(__stdcall* OnFrontendChangeMusicCBFunc)(uint8_t volume);
	OnFrontendChangeMusicCBFunc OnFrontendChangeMusicCB = NULL;
	void SetOnFrontendChangeMusicCB(void* CB) { OnFrontendChangeMusicCB = (OnFrontendChangeMusicCBFunc)CB; }

	// calls
	void __stdcall OnEscMenu(bool bIsLoad)
	{
		//printf("OnEscMenu()\n");
		if (OnEscMenuCB) { OnEscMenuCB(bIsLoad); }
	}

	void __stdcall OnFrontendChangeSFX(uint8_t volume)
	{
		//printf("OnFrontendChangeSFX()\n");
		if (OnFrontendChangeSFXCB) { OnFrontendChangeSFXCB(volume); }
	}

	void __stdcall OnFrontendChangeMusic(uint8_t volume)
	{
		//printf("OnFrontendChangeMusic()\n");
		if (OnFrontendChangeMusicCB) { OnFrontendChangeMusicCB(volume); }
	}


	// helper hooks
	void* orig_printf_ptr = NULL;
	int __cdecl HKPRINTF(const char* str)
	{
		if (!strcmp(str, (char*)0x5F34A0)) // "LOAD sprite\n"
		{ // menu loaded once
			OnEscMenu(true);
		}
		else if (!strcmp(str, (char*)0x5F34D4)) // "REMOVE menu textures\n"
		{ // menu unloaded once
			OnEscMenu(false);
		}
		return orig_printf_ptr ? ((int(__cdecl*)(const char* str))orig_printf_ptr)(str) : printf(str);
	}

	void __stdcall HK_cAudioManager_SetEffectsMasterVolume(uint8_t volume)
	{
		OnFrontendChangeSFX(volume);
		((void(__stdcall*)(uint8_t volume))0x57A730)(volume); // cAudioManager::SetEffectsMasterVolume
	}

	void __stdcall HK_cAudioManager_SetMusicMasterVolume(uint8_t volume)
	{
		OnFrontendChangeMusic(volume);
		((void(__stdcall*)(uint8_t volume))0x57A750)(volume); // cAudioManager::SetMusicMasterVolume
	}

	void* SH_CalcPointerOffset(void* op_addr, int offset) // call offset => pointer func // XMemory.h
	{
		return (void*)(((uintptr_t)op_addr) + 1 + sizeof(uintptr_t) + offset);
	}

	// install
	void __stdcall SetAudioGameHandlersPatch()
	{
#define CALL_BYTES_CNT 5
		// CMenuManager::SwitchMenuOnAndOff 0x488790 ??
		//unsigned char buff[CALL_BYTES_CNT];
		//memcpy(buff, (void*)0x47A3C7, CALL_BYTES_CNT);
		orig_printf_ptr = SH_CalcPointerOffset((void*)0x47A3C7, plugin::patch::GetUInt(0x47A3C7 + 1));
		//std::cout << "orig_printf_ptr: 0x" << orig_printf_ptr << "\n";
		plugin::patch::RedirectCall(0x47A3C7, HKPRINTF); // "LOAD sprite\n"
		plugin::patch::RedirectCall(0x47A49D, HKPRINTF); // "REMOVE menu textures\n"

		// MENUACTION_SFXVOLUME MENUACTION_MUSICVOLUME CMenuManager::CheckSliderMovement
		// вызываются очень странно, с 0 нажимая 5ю будет все 5 вызов, а не последний 5й
		// также on reload game
		plugin::patch::RedirectCall(0x57C8AA, HK_cAudioManager_SetEffectsMasterVolume); // MENUACTION_SFXVOLUME void cDMAudio::SetEffectsMasterVolume(uint8 volume);
		plugin::patch::RedirectCall(0x57C8DA, HK_cAudioManager_SetMusicMasterVolume); // MENUACTION_MUSICVOLUME void cDMAudio::SetMusicMasterVolume(uint8 volume)
	}
}