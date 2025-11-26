#pragma once
#include "Windows.h"
#include <iostream>
#include <fstream>
#include <random>
#include <cstdlib>
#include <ctime>

#include "INIReader.h"
#define CFG_LOG_ERROR

namespace nsCfgUtils
{
	bool FileExists(std::string filePath)
	{
		//if (is_valid_utf8(filePath)) { filePath = utf8_to_cp1251(filePath); }
		std::ifstream file(filePath);
		return file.good();
	}

	void FileWrite(std::string filePath, std::string text)
	{
		//if (is_valid_utf8(filePath)) { filePath = utf8_to_cp1251(filePath); }

		// Open the file for writing. If it doesn't exist, create it.
		std::ofstream file(filePath, std::ios::out | std::ios::trunc);

		if (file.is_open()) {
			// Write the text to the file.
			file << text;

			// Close the file.
			file.close();
			//std::cout << "File written successfully." << std::endl;
		}
		//else {
		//	std::cerr << "Error opening or creating the file." << std::endl;
		//}
	}

	void FileClearMake(std::string filePath) // or make empty file
	{
		//if (is_valid_utf8(filePath)) { filePath = utf8_to_cp1251(filePath); }
		std::ofstream file(filePath, std::ios::out | std::ios::trunc);
		if (file.is_open()) { file.close(); }
	}

	void FileWriteAllLines(std::string filePath, std::vector<std::string> lines)
	{
		//if (is_valid_utf8(filePath)) { filePath = utf8_to_cp1251(filePath); }
		if (!FileExists(filePath)) { FileClearMake(filePath); }
		std::ofstream file(filePath);
		if (!file.is_open()) { return; }
		for (const std::string& line : lines) { file << line << '\n'; }

		file.close();
	}
}

class Config // REAL EXAMPLE: val = 1.2
{
public:
	INIReader* m_pReader = nullptr;
	std::string m_sPath = "";

	// vars [m Member]
	int m_iVKeyHandler1 = VK_RBUTTON;
	int m_iVKeyHandler2 = -1;
	bool m_bPlayMainThemeInMenu = false;
	bool m_bUseSound = false;
	float m_fBulletTimeScale = 0.25f;

	float m_fMaxBGTransparent = 0.5f;
	float m_fMaxTransparent = 1.0f;
	float m_fTimerBGTransparent = 1.0f;
	float m_fTimerTransparent = 0.9f;

	void SetLocale()
	{
		//std::ifstream infile(settingsFile);
		//std::locale loc("C");
		//infile.imbue(loc);
		//std::locale::global(std::locale("en_US.UTF-8"));
		//setlocale(LC_ALL, "Russian");
		setlocale(LC_NUMERIC, "C"); // без него не парсит real (float, double)
	}

	//Config() { } // no default ctor
	Config(std::string cfg_path)
	{
		if (!nsCfgUtils::FileExists(cfg_path)) { this->MakeStandartIni(cfg_path); }
		this->SetLocale();
		this->m_sPath = cfg_path;
		this->m_pReader = new INIReader(this->m_sPath);
	}

	void ReInit(std::string cfg_path)
	{
		delete this->m_pReader;
		if (!nsCfgUtils::FileExists(cfg_path)) { this->MakeStandartIni(cfg_path); }
		this->SetLocale();
		this->m_sPath = cfg_path;
		this->m_pReader = new INIReader(this->m_sPath);
#ifdef CFG_LOG_ERROR
		//if (reader->ParseError() < 0) { std::cout << "Can't load ini file\n"; return; }
#endif
		IniParse();
	}

	bool IniParse()
	{
		if (this->m_pReader->ParseError() < 0) { return false; }

		// example
		//m_bPodlyanki = this->m_pReader->GetBoolean("MAIN", "Podlyanki", false);
		//m_iSoundVolume = this->m_pReader->GetInteger("MAIN", "SoundVolume", 0); // 0-100%
		//m_fSpinErrorDegreeRange = this->m_pReader->GetReal("MAIN", "SpinErrorDegreeRange", 0.0); // 7.0

		this->m_iVKeyHandler1 = this->m_pReader->GetInteger("MAIN", "VKeyHandler1", VK_RBUTTON); // 2
		this->m_iVKeyHandler2 = this->m_pReader->GetInteger("MAIN", "VKeyHandler2", -1); // -1
		this->m_bPlayMainThemeInMenu = this->m_pReader->GetBoolean("MAIN", "PlayMainThemeInMenu", true); // true
		this->m_bUseSound = this->m_pReader->GetBoolean("MAIN", "UseSound", true); // true
		this->m_fBulletTimeScale = this->m_pReader->GetReal("MAIN", "BulletTimeScale", 0.25f); // 0.25f
		this->m_fMaxBGTransparent = this->m_pReader->GetReal("MAIN", "MaxBGTransparent", 0.5f); // 0.5f
		this->m_fMaxTransparent = this->m_pReader->GetReal("MAIN", "MaxTransparent", 1.0f); // 1.0f
		this->m_fTimerBGTransparent = this->m_pReader->GetReal("MAIN", "TimerBGTransparent", 1.0f); // 1.0f
		this->m_fTimerTransparent = this->m_pReader->GetReal("MAIN", "TimerTransparent", 0.9f); // 0.9f


		return true;
	}

	void DebugValues()
	{
		std::cout << "m_iVKeyHandler1: " << this->m_iVKeyHandler1 << "\n\n";
		std::cout << "m_iVKeyHandler2: " << this->m_iVKeyHandler2 << "\n\n";
		std::cout << "m_bPlayMainThemeInMenu: " << this->m_bPlayMainThemeInMenu << "\n\n";
		std::cout << "m_bUseSound: " << this->m_bUseSound << "\n\n";
		std::cout << "m_fBulletTimeScale: " << this->m_fBulletTimeScale << "\n\n";
		std::cout << "m_fMaxBGTransparent: " << this->m_fMaxBGTransparent << "\n\n";
		std::cout << "m_fMaxTransparent: " << this->m_fMaxTransparent << "\n\n";
		std::cout << "m_fTimerBGTransparent: " << this->m_fTimerBGTransparent << "\n\n";
		std::cout << "m_fTimerTransparent: " << this->m_fTimerTransparent << "\n\n";
	}

	void MakeStandartIni(std::string sIniPath)
	{
		nsCfgUtils::FileWriteAllLines(sIniPath,
			{
				"[MAIN]",
				"",
				"VKeyHandler1 = 2",
				"VKeyHandler2 = -1",
				"PlayMainThemeInMenu = 1",
				"UseSound = 1",
				"BulletTimeScale = 0.25",
				"MaxBGTransparent = 0.5",
				"MaxTransparent = 1.0",
				"TimerBGTransparent = 1.0",
				"TimerTransparent = 0.9",
			});
	}
};