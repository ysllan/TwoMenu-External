#pragma once

#include <string>
#include <vector>
#include <set>
#include <filesystem>

#include <Framework/Framework.hpp>
#include <Framework/Utilities/Base64.hpp>

#include "Options.hpp"

namespace Cheat
{
	class ConfigManager
	{
	public:
		class CConfigItem
		{
		public:
			std::string Name;
			void* Pointer;
			std::string Type;

			CConfigItem(std::string Name, void* Pointer, std::string Type)
			{
				this->Name = Name;
				this->Pointer = Pointer;
				this->Type = Type;
			}
		};

		std::vector<CConfigItem*> Items;
		std::vector<std::string> ConfigList;
		std::string ConfigPath;
		bool AutoLoadEnabled = false;
		std::string AutoLoadConfigName;

		void AddItem(void* Pointer, const char* Name, const std::string& Type);
		void SetupItem(int* Pointer, float Value, const std::string& Name);
		void SetupItem(float* Pointer, float Value, const std::string& Name);
		void SetupItem(bool* Pointer, float Value, const std::string& Name);

		void Setup();
		void RefreshConfigs();
		void CreateConfig(const std::string& name);
		void SaveConfig(const std::string& name);
		void LoadConfig(const std::string& name);
		void DeleteConfig(const std::string& name);
		void LoadAutoConfigSettings();
		void SaveAutoConfigSettings();

		void SaveLoginData();
		void LoadLoginData();

		ConfigManager();
	};
}
