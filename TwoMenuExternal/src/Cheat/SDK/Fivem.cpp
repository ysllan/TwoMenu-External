#include "Fivem.hpp"
#include <fstream>
#include <filesystem>
#include <thread>
#include <map>
#include <wininet.h>
#pragma comment(lib, "wininet.lib")
#include <Cheat/Config/Options.hpp>
#include <regex>
#include <Cheat/SDK/Offsets.hpp>
#include <Cheat/Shellcode/Shellcode.hpp>
namespace Cheat
{
	uint64_t ResolveRelative(uint64_t Address, int RelativeOffset) {
		if (!Address) return 0;
		int32_t Offset = Framework::Memory::ReadMemory<int32_t>(Address + RelativeOffset);
		return Address + 7 + Offset;
	}
void FivemSDK::Intialize()
{
	if (bIsIntialized)
		return;
	Offsets::Invisible = 0x2C;
	DWORD pid = 0;
	std::wstring wModuleName;
	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hSnapshot != INVALID_HANDLE_VALUE) {
		PROCESSENTRY32W pe;
		pe.dwSize = sizeof(pe);
		if (Process32FirstW(hSnapshot, &pe)) {
			do {
				std::wstring procName = pe.szExeFile;
				if (procName.find(XorStr(L"FiveM")) != std::wstring::npos &&
					(procName.find(XorStr(L"GTAProcess")) != std::wstring::npos ||
						procName.find(XorStr(L"GameProcess")) != std::wstring::npos)) {
					pid = pe.th32ProcessID;
					wModuleName = procName;
					ModuleName = Framework::Misc::Wstring2String(procName);
					break;
				}
			} while (Process32NextW(hSnapshot, &pe));
		}
		CloseHandle(hSnapshot);
	}
	if (pid == 0) return;
	Pid = pid;
	ModuleBase = Framework::Memory::GetModuleBaseByName(Pid, wModuleName.c_str());
	ModuleBaseSize = Framework::Memory::GetModuleBaseSizeByName(Pid, wModuleName);
	if (!ModuleBase) return;
	Framework::Memory::AttachProcess(Pid);
	int RealGameVersion = 3258;
	uint64_t versionSig = Framework::Memory::FindSignatureStr(XorStr("48 8D 0D ? ? ? ? E8 ? ? ? ? 48 8B F8 48 85 C0 75 ? 88 05"), ModuleBase, ModuleBaseSize);
	if (versionSig) {
		uint64_t versionStringAddr = ResolveRelative(versionSig, 3);
		if (versionStringAddr) {
			std::string versionString = Framework::Memory::ReadProcessMemoryString(versionStringAddr, 32);
			std::regex versionRegex(XorStr(R"((\d+))"));
			std::smatch match;
			if (std::regex_search(versionString, match, versionRegex)) {
				RealGameVersion = std::stoi(match[1].str());
			}
		}
	}
	if (RealGameVersion == 3258) {
		std::regex moduleRegex(XorStr(R"_(FiveM_b(\d+))_"));
		std::smatch match;
		if (std::regex_search(ModuleName, match, moduleRegex)) {
			RealGameVersion = std::stoi(match[1].str());
		}
	}
	this->BuildNumber = RealGameVersion;
	switch (RealGameVersion)
	{
	case 2189:
		GameVersion = GAME_VERSION_GTA_b2189;
		Offsets::EntityType = 0x10B8;
		Offsets::PlayerAppearance = 0x10B8;
		Offsets::Armor = 0x14E0;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10C8;
		Offsets::PlayerName = 0x5C;
		Offsets::PlayerNetID = 0x78;
		Offsets::WeaponManager = 0x10D8;
		Offsets::FragInsNmGTA = 0x1400;
		Offsets::ConfigFlags = 0x1414;
		Offsets::MaxHealth = 0x2A0;
		Offsets::LastVehicle = 0xD30;
		Offsets::VisibleFlag = 0x142C;
		Offsets::SpeedModifier = 0xCD0;
		Offsets::VehicleDriver = 0xC68;
		Offsets::DoorLock = 0x1390;
		Offsets::SeatBelt = 0x140C;
		Offsets::SeatBeltWindShield = 0x1418;
		Offsets::Handling = 0x938;
		Offsets::VehicleState = 0x94A;
		Offsets::Stamina = 0xCD4;
		Offsets::FrameFlags = 0x218;
		break;
	case 2372:
		GameVersion = GAME_VERSION_GTA_b2372;
		Offsets::EntityType = 0x10B8;
		Offsets::PlayerAppearance = 0x10B8;
		Offsets::Armor = 0x14E0;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10C8;
		Offsets::PlayerName = 0x84;
		Offsets::PlayerNetID = 0x88;
		Offsets::WeaponManager = 0x10D8;
		Offsets::FragInsNmGTA = 0x1400;
		Offsets::ConfigFlags = 0x1414;
		Offsets::MaxHealth = 0x2A0;
		Offsets::LastVehicle = 0xD30;
		Offsets::VisibleFlag = 0x142C;
		Offsets::SpeedModifier = 0xCF0;
		Offsets::VehicleDriver = 0xC68;
		Offsets::DoorLock = 0x1390;
		Offsets::SeatBelt = 0x140C;
		Offsets::SeatBeltWindShield = 0x1418;
		Offsets::Handling = 0x938;
		Offsets::VehicleState = 0x94A;
		Offsets::SteeringAngle = 0x9B4;
		Offsets::Stamina = 0xCD4;
		Offsets::FrameFlags = 0x270;
		break;
	case 2545:
		GameVersion = GAME_VERSION_GTA_b2545;
		Offsets::EntityType = 0x10B8;
		Offsets::PlayerAppearance = 0x10B8;
		Offsets::Armor = 0x1530;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10A8;
		Offsets::PlayerName = 0x84;
		Offsets::PlayerNetID = 0x88;
		Offsets::WeaponManager = 0x10D8;
		Offsets::FragInsNmGTA = 0x1450;
		Offsets::ConfigFlags = 0x1464;
		Offsets::MaxHealth = 0x2A0;
		Offsets::LastVehicle = 0xD30;
		Offsets::VisibleFlag = 0x147C;
		Offsets::SpeedModifier = 0xCF0;
		Offsets::VehicleDriver = 0xC68;
		Offsets::DoorLock = 0x1390;
		Offsets::SeatBelt = 0x145C;
		Offsets::SeatBeltWindShield = 0x1468;
		Offsets::Handling = 0x938;
		Offsets::VehicleState = 0x94A;
		Offsets::Stamina = 0xCF4;
		Offsets::FrameFlags = 0x270;
		break;
	case 2612:
		GameVersion = GAME_VERSION_GTA_b2612;
		Offsets::EntityType = 0x10B8;
		Offsets::PlayerAppearance = 0x10B8;
		Offsets::Armor = 0x1530;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10C8;
		Offsets::PlayerName = 0x84;
		Offsets::PlayerNetID = 0x88;
		Offsets::WeaponManager = 0x10D8;
		Offsets::FragInsNmGTA = 0x1450;
		Offsets::ConfigFlags = 0x1464;
		Offsets::MaxHealth = 0x2A0;
		Offsets::LastVehicle = 0xD30;
		Offsets::VisibleFlag = 0x147C;
		Offsets::SpeedModifier = 0xCF0;
		Offsets::VehicleDriver = 0xC68;
		Offsets::DoorLock = 0x1390;
		Offsets::SeatBelt = 0x145C;
		Offsets::SeatBeltWindShield = 0x1468;
		Offsets::Handling = 0x938;
		Offsets::VehicleState = 0x94A;
		Offsets::Stamina = 0xCF4;
		Offsets::FrameFlags = 0x218;
		break;
	case 2699:
		GameVersion = GAME_VERSION_GTA_b2699;
		Offsets::EntityType = 0x10B8;
		Offsets::PlayerAppearance = 0x10B8;
		Offsets::Armor = 0x1530;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10C8;
		Offsets::PlayerName = 0x84;
		Offsets::PlayerNetID = 0x88;
		Offsets::WeaponManager = 0x10D8;
		Offsets::FragInsNmGTA = 0x1450;
		Offsets::ConfigFlags = 0x1464;
		Offsets::MaxHealth = 0x2A0;
		Offsets::LastVehicle = 0xD30;
		Offsets::VisibleFlag = 0x147C;
		Offsets::SpeedModifier = 0xCF0;
		Offsets::VehicleDriver = 0xC68;
		Offsets::DoorLock = 0x1390;
		Offsets::SeatBelt = 0x145C;
		Offsets::SeatBeltWindShield = 0x1468;
		Offsets::Handling = 0x938;
		Offsets::VehicleState = 0x94A;
		Offsets::Stamina = 0xCF4;
		Offsets::FrameFlags = 0x218;
		break;
	case 2802:
		GameVersion = GAME_VERSION_GTA_b2802;
		Offsets::EntityType = 0x1098;
		Offsets::PlayerAppearance = 0x1098;
		Offsets::Armor = 0x150C;
		Offsets::BoneManager = 0x410;
		Offsets::PlayerInfo = 0x10A8;
		Offsets::PlayerName = 0x84;
		Offsets::PlayerNetID = 0x88;
		Offsets::WeaponManager = 0x10B8;
		Offsets::FragInsNmGTA = 0x1430;
		Offsets::ConfigFlags = 0x1444;
		Offsets::MaxHealth = 0x284;
		Offsets::LastVehicle = 0xD10;
		Offsets::VisibleFlag = 0x145C;
		Offsets::SpeedModifier = 0xCF0;
		Offsets::VehicleDriver = 0xC48;
		Offsets::DoorLock = 0x1370;
		Offsets::SeatBelt = 0x143C;
		Offsets::SeatBeltWindShield = 0x1448;
		Offsets::Handling = 0x918;
		Offsets::VehicleState = 0x92A;
		Offsets::Stamina = 0xCF4;
		Offsets::FrameFlags = 0x278;
		break;
	case 2944:
		GameVersion = GAME_VERSION_GTA_b2944;
		Offsets::EntityType = 0x1098;
		Offsets::PlayerAppearance = 0x1098;
		Offsets::Armor = 0x150C;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10A8;
		Offsets::PlayerNetID = 0xE8;
		Offsets::WeaponManager = 0x10B8;
		Offsets::FragInsNmGTA = 0x1430;
		Offsets::ConfigFlags = 0x1444;
		Offsets::MaxHealth = 0x284;
		Offsets::LastVehicle = 0xD10;
		Offsets::VisibleFlag = 0x145C;
		Offsets::SpeedModifier = 0xD40;
		Offsets::VehicleDriver = 0xC48;
		Offsets::DoorLock = 0x1370;
		Offsets::SeatBelt = 0x143C;
		Offsets::SeatBeltWindShield = 0x1448;
		Offsets::Handling = 0x918;
		Offsets::VehicleState = 0x92A;
		Offsets::Stamina = 0xCF4;
		Offsets::FrameFlags = 0x270;
		break;
	case 3095:
		GameVersion = GAME_VERSION_GTA_b3095;
		Offsets::EntityType = 0x1098;
		Offsets::PlayerAppearance = 0x1098;
		Offsets::Armor = 0x150C;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10A8;
		Offsets::PlayerNetID = 0xE8;
		Offsets::WeaponManager = 0x10B8;
		Offsets::FragInsNmGTA = 0x1430;
		Offsets::ConfigFlags = 0x1444;
		Offsets::MaxHealth = 0x284;
		Offsets::LastVehicle = 0xD10;
		Offsets::VisibleFlag = 0x145C;
		Offsets::SpeedModifier = 0xD40;
		Offsets::VehicleDriver = 0xC90;
		Offsets::DoorLock = 0x13C0;
		Offsets::SeatBelt = 0x143C;
		Offsets::SeatBeltWindShield = 0x1448;
		Offsets::Handling = 0x960;
		Offsets::VehicleState = 0x972;
		Offsets::Stamina = 0xCF4;
		Offsets::FrameFlags = 0x270;
		Offsets::DamageDef_Bullet = 0x0D60;
		Offsets::DamageDef_Melee = 0x0D64;
		Offsets::DamageDef_Blunt = 0x0D70;
		break;
	case 3323:
		GameVersion = GAME_VERSION_GTA_b3258;
		Offsets::EntityType = 0x1098;
		Offsets::PlayerAppearance = 0x1098;
		Offsets::Armor = 0x150C;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10A8;
		Offsets::PlayerNetID = 0xE8;
		Offsets::WeaponManager = 0x10B8;
		Offsets::FragInsNmGTA = 0x1430;
		Offsets::ConfigFlags = 0x1414;
		Offsets::MaxHealth = 0x284;
		Offsets::LastVehicle = 0xD10;
		Offsets::VisibleFlag = 0x147C;
		Offsets::SpeedModifier = 0xD40;
		Offsets::DoorLock = 0x13C0;
		Offsets::SeatBelt = 0x145C;
		Offsets::SeatBeltWindShield = 0x1468;
		Offsets::Handling = 0x938;
		Offsets::Stamina = 0xCF4;
		Offsets::VehicleState = 0x972;
		Offsets::FrameFlags = 0x270;
		break;
	case 3407:
		GameVersion = GAME_VERSION_GTA_b3407;
		Offsets::EntityType = 0x1098;
		Offsets::PlayerAppearance = 0x1098;
		Offsets::Armor = 0x150C;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10A8;
		Offsets::PlayerNetID = 0xE8;
		Offsets::WeaponManager = 0x10B8;
		Offsets::FragInsNmGTA = 0x1430;
		Offsets::ConfigFlags = 0x1414;
		Offsets::MaxHealth = 0x284;
		Offsets::LastVehicle = 0xD10;
		Offsets::VisibleFlag = 0x147C;
		Offsets::SpeedModifier = 0xD40;
		Offsets::DoorLock = 0x13C0;
		Offsets::SeatBelt = 0x145C;
		Offsets::SeatBeltWindShield = 0x1468;
		Offsets::Handling = 0x938;
		Offsets::Stamina = 0xCF4;
		Offsets::VehicleState = 0x972;
		Offsets::FrameFlags = 0x270;
		break;
	case 3570:
		GameVersion = GAME_VERSION_GTA_b3570;
		Offsets::EntityType = 0x1098;
		Offsets::PlayerAppearance = 0x1098;
		Offsets::Armor = 0x150C;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10A8;
		Offsets::PlayerNetID = 0xE8;
		Offsets::WeaponManager = 0x10B8;
		Offsets::FragInsNmGTA = 0x1430;
		Offsets::ConfigFlags = 0x1444;
		Offsets::MaxHealth = 0x284;
		Offsets::LastVehicle = 0xD10;
		Offsets::VisibleFlag = 0x147C;
		Offsets::SpeedModifier = 0xD40;
		Offsets::DoorLock = 0x13C0;
		Offsets::SeatBelt = 0x145C;
		Offsets::SeatBeltWindShield = 0x1468;
		Offsets::Handling = 0x938;
		Offsets::Stamina = 0xCF4;
		Offsets::VehicleState = 0x972;
		Offsets::FrameFlags = 0x270;
		break;
	case 3258:
	default:
		GameVersion = GAME_VERSION_GTA_b3258;
		Offsets::EntityType = 0x1098;
		Offsets::PlayerAppearance = 0x1098;
		Offsets::Armor = 0x150C;
		Offsets::BoneManager = 0x430;
		Offsets::PlayerInfo = 0x10A8;
		Offsets::PlayerNetID = 0xE8;
		Offsets::WeaponManager = 0x10B8;
		Offsets::FragInsNmGTA = 0x1430;
		Offsets::ConfigFlags = 0x1444;
		Offsets::MaxHealth = 0x284;
		Offsets::LastVehicle = 0xD10;
		Offsets::VisibleFlag = 0x145C;
		Offsets::SpeedModifier = 0xD50;
		Offsets::DoorLock = 0x13C0;
		Offsets::SeatBelt = 0x143C;
		Offsets::SeatBeltWindShield = 0x1448;
		Offsets::Handling = 0x960;
		Offsets::VehicleState = 0x972;
		Offsets::Stamina = 0xCF4;
		Offsets::FrameFlags = 0x270;
		break;
	}
	{
		uint64_t WorldSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 05 ? ? ? ? 33 D2 48 8B 40 08"), ModuleBase, ModuleBaseSize);
		if (WorldSig) World = ResolveRelative(WorldSig, 3);
		uint64_t ReplaySig = Framework::Memory::FindSignatureStr(XorStr("48 8B 05 ? ? ? ? 66 89 0D ? ? ? ? 4C 89 2C D0"), ModuleBase, ModuleBaseSize);
		if (ReplaySig) ReplayInterface = ResolveRelative(ReplaySig, 3);
		uint64_t ViewPortSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 15 ? ? ? ? 48 8D 2D ? ? ? ? 48 8B CD"), ModuleBase, ModuleBaseSize);
		if (ViewPortSig) ViewPort = ResolveRelative(ViewPortSig, 3);
		uint64_t CameraSig = Framework::Memory::FindSignatureStr(XorStr("4C 8B 35 ? ? ? ? 33 FF 32 DB"), ModuleBase, ModuleBaseSize);
		if (CameraSig) Camera = ResolveRelative(CameraSig, 3);
		uint64_t SwapChainSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 0D ? ? ? ? 48 8B 01 44 8D 43 01 33 D2 FF 50 40 8B C8"), ModuleBase, ModuleBaseSize);
		if (SwapChainSig) SwapChain = ResolveRelative(SwapChainSig, 3);
		uint64_t BlipSig = Framework::Memory::FindSignatureStr(XorStr("4C 8D 05 ? ? ? ? 0F B7 C1"), ModuleBase, ModuleBaseSize);
		if (BlipSig) BlipList = ResolveRelative(BlipSig, 3);
		uint64_t RoomSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 05 ? ? ? ? 38 98 ? ? ? ? 8A C3"), ModuleBase, ModuleBaseSize);
		if (RoomSig) Room = ResolveRelative(RoomSig, 3);
		uint64_t SeatManagerSig = Framework::Memory::FindSignatureStr(XorStr("4C 8D B7 ? ? ? ? 41 8B DD 45 38 2E 7E 32"), ModuleBase, ModuleBaseSize);
		if (SeatManagerSig) Offsets::SeatManager = Framework::Memory::ReadMemory<uint32_t>(SeatManagerSig + 3);
		else Offsets::SeatManager = 0xC90; 
	}
	{
		uint64_t PointerToHandleSig = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC 20 8B 15 ? ? ? ? 48 8B F9 48 83 C1 10 33 DB"), ModuleBase, ModuleBaseSize);
		if (PointerToHandleSig) {
			Offsets::PointerToHandle = PointerToHandleSig; 
		}
		uint64_t GetGameplayCamRotSig = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 08 57 48 83 EC 30 8B DA 48 8B F9 E8 ? ? ? ? 48 8D 4C 24 ? 48 8D 90"), ModuleBase, ModuleBaseSize);
		if (GetGameplayCamRotSig) GetGameplayCamRot = GetGameplayCamRotSig;
		uint64_t GetScriptEntitySig = Framework::Memory::FindSignatureStr(XorStr("E8 ? ? ? ? 48 8B F8 48 85 C0 0F 84 ? ? ? ? 44 38 60"), ModuleBase, ModuleBaseSize);
		if (GetScriptEntitySig) {
			int32_t RelativeOffset = Framework::Memory::ReadMemory<int32_t>(GetScriptEntitySig + 1);
			GetScriptEntity = GetScriptEntitySig + 5 + RelativeOffset;
		}
		uint64_t GetFinalRenderedCamRotSig = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 08 57 48 83 EC 30 8B DA 48 8B F9 E8 ? ? ? ? 48 8D 4C 24 20 44 8B C3 48 8B D0"), ModuleBase, ModuleBaseSize);
		if (GetFinalRenderedCamRotSig) GetFinalRenderedCamRot = GetFinalRenderedCamRotSig;
		uint64_t GetGameplayCamCoordSig = Framework::Memory::FindSignatureStr(XorStr("40 53 48 83 EC ?? 48 8B D9 E8 ?? ?? ?? ?? 8B 90"), ModuleBase, ModuleBaseSize);
		if (GetGameplayCamCoordSig) GetGameplayCamCoord = GetGameplayCamCoordSig;
		uint64_t AttachEntityToEntitySig = Framework::Memory::FindSignatureStr(XorStr("48 8B C4 48 89 58 ? 48 89 68 ? 48 89 70 ? 57 41 54 41 55 41 56 41 57 48 83 EC ? 0F 29 70 ?"), ModuleBase, ModuleBaseSize);
		if (AttachEntityToEntitySig) AttachEntityToEntity = AttachEntityToEntitySig;
		uint64_t HasEntityClearLosToEntitySig = Framework::Memory::FindSignatureStr(XorStr("57 48 83 EC 60 48 8B 01 41 8B E8 48 8B F2 48 8B F9 33 DB"), ModuleBase, ModuleBaseSize);
		if (HasEntityClearLosToEntitySig) HasEntityClearLosToEntity = HasEntityClearLosToEntitySig;
		uint64_t ClearPedTasksSig = Framework::Memory::FindSignatureStr(XorStr("40 53 48 83 EC 30 E8 ?? ?? ?? ?? 48 8B D8 48 85 C0 0F 84"), ModuleBase, ModuleBaseSize);
		if (ClearPedTasksSig) ClearPedTasks = ClearPedTasksSig;
		uint64_t SetCurrentPedWeaponSig = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 41 8A F0 8B FA E8 ? ? ? ? 48 8B D8"), ModuleBase, ModuleBaseSize);
		if (SetCurrentPedWeaponSig) SetCurrentPedWeapon = SetCurrentPedWeaponSig;
		uint64_t ExplodeVehicleSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 41 ? 83 78 ? ? 8B 08 0F 95 C2 83 78 ? ? 41 0F 95 C0 E9 ? ? ? ?"), ModuleBase, ModuleBaseSize);
		if (ExplodeVehicleSig) ExplodeVehicle = ExplodeVehicleSig;
		uint64_t AddWeaponSig = Framework::Memory::FindSignatureStr(XorStr("48 8B C4 55 56 57 41 54 41 55 41 56 41 57 48 8D 68 90"), ModuleBase, ModuleBaseSize);
		if (AddWeaponSig) AddWeapon = AddWeaponSig;
		uint64_t CreateVehicleSig = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 ? 55 56 57 41 54 41 55 41 56 41 57 48 8B EC 48 83 EC 50"), ModuleBase, ModuleBaseSize);
		if (CreateVehicleSig) CreateVehicle = CreateVehicleSig;
		uint64_t BoneMaskSig = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 74 24 ?? 57 48 83 EC 60 48 8B 01 41 8B E8 48 8B F2 48 8B F9 33 DB"), ModuleBase, ModuleBaseSize);
		if (BoneMaskSig) BoneMask = BoneMaskSig;
		uint64_t UpdateCamBasePositionSig = Framework::Memory::FindSignatureStr(XorStr("48 8B C4 48 89 58 ? 48 89 70 ? 48 89 78 ? 55 48 8B EC 48 81 EC ? ? ? ? 0F 29 70 ? 0F 29 78 ? 48 8D 72"), ModuleBase, ModuleBaseSize);
		if (UpdateCamBasePositionSig) UpdateCamBasePosition = UpdateCamBasePositionSig;
		uint64_t GameplayCamHolderSig = Framework::Memory::FindSignatureStr(XorStr("4C 89 2D ? ? ? ? E8 ? ? ? ? E8"), ModuleBase, ModuleBaseSize);
		if (GameplayCamHolderSig) {
			GameplayCamHolder = GameplayCamHolderSig;
			GameplayCamTarget = ResolveRelative(GameplayCamHolder, 3);
		}
		uint64_t gravitySig = Framework::Memory::FindSignatureStr(XorStr("0F C6 F6 00 F3 0F 59 05"), ModuleBase, ModuleBaseSize);
		if (gravitySig) {
			Offsets::GravityOffset = Framework::Memory::ReadMemory<uint32_t>(gravitySig - 4);
		}
		uint64_t appearanceFlagSig = Framework::Memory::FindSignatureStr(XorStr("80 8F ? ? ? ? 01 8B 86 ? ? ? ? C1 E8 1E"), ModuleBase, ModuleBaseSize);
		if (appearanceFlagSig) {
			Offsets::PedAppearanceFlag = Framework::Memory::ReadMemory<uint32_t>(appearanceFlagSig + 2);
		}
		uint64_t drawHandlerSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 41 ? 48 85 C0 74 05 48 8B 40 18"), ModuleBase, ModuleBaseSize);
		if (drawHandlerSig) {
			Offsets::PedDrawHandler = Framework::Memory::ReadMemory<uint8_t>(drawHandlerSig + 3);
		}
		uint64_t headBlendSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 81 ? ? ? ? 48 85 C0 74 ? 48 8B 80 ? ? ? ? 48 85 C0 74 ? 8A 88"), ModuleBase, ModuleBaseSize);
		if (headBlendSig) {
			Offsets::PedHeadBlend = Framework::Memory::ReadMemory<uint32_t>(headBlendSig + 3);
		}
		uint64_t variationDataSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 81 ? ? ? ? 48 85 C0 74 ? 48 8B 80 ? ? ? ? 48 85 C0 74 ? 0F B6 80 ? ? ? ?"), ModuleBase, ModuleBaseSize);
		if (variationDataSig) {
			Offsets::PedVariationData = Framework::Memory::ReadMemory<uint32_t>(variationDataSig + 3);
		}
		uint64_t SetEntityAsNoLongerNeededSig = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 20 48 8B F1 8B 09"), ModuleBase, ModuleBaseSize);
		if (SetEntityAsNoLongerNeededSig) {
			Offsets::SetEntityAsNoLongerNeeded = SetEntityAsNoLongerNeededSig;
		}
		uint64_t DeletePedSig = Framework::Memory::FindSignatureStr(XorStr("48 83 EC 28 48 85 C9 74 12 48 8B D1"), ModuleBase, ModuleBaseSize);
		if (DeletePedSig) DeletePed = DeletePedSig;
		uint64_t DeleteVehicleSig = Framework::Memory::FindSignatureStr(XorStr("48 8B D9 48 8B 89 D0 00 00 00 48 85 C9 74 05 E8"), ModuleBase, ModuleBaseSize);
		if (DeleteVehicleSig) DeleteVehicle = DeleteVehicleSig - 17;
		uint64_t DeleteObjectSig = Framework::Memory::FindSignatureStr(XorStr("F6 40 70 80 75 0A"), ModuleBase, ModuleBaseSize);
		if (DeleteObjectSig) DeleteObject = DeleteObjectSig - 33;
		uint64_t GetNetObjByIdSig = Framework::Memory::FindSignatureStr(XorStr("14 41 0F B7 0E E8 ? ? ? ? 48 8B C8"), ModuleBase, ModuleBaseSize);
		if (GetNetObjByIdSig) {
			int32_t RelativeOffset = Framework::Memory::ReadMemory<int32_t>(GetNetObjByIdSig + 6);
			GetNetObjById = GetNetObjByIdSig + 10 + RelativeOffset;
		}
	}
	{
		uint64_t VisibleExtensionSig = Framework::Memory::FindSignatureStr(XorStr("48 8D 05 ? ? ? ? 48 89 03 83 4B 08 FF"), ModuleBase, ModuleBaseSize);
		if (VisibleExtensionSig) Offsets::VisibleExtension = ResolveRelative(VisibleExtensionSig, 3);
		uint64_t PlayerAimingAtSig = Framework::Memory::FindSignatureStr(XorStr("48 8D 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 48 85 C9 74 05 E8 ?? ?? ?? ?? 8A CB"), ModuleBase, ModuleBaseSize);
		if (PlayerAimingAtSig) {
			bIsPlayerAiming = ResolveRelative(PlayerAimingAtSig, 3);
			PlayerAimingAt = ResolveRelative(PlayerAimingAtSig + 12, 3);
		}
		uint64_t RaycastSig = Framework::Memory::FindSignatureStr(XorStr("48 8D 1D ? ? ? ? FF C1"), ModuleBase, ModuleBaseSize);
		if (RaycastSig) Offsets::RaycastTable = ResolveRelative(RaycastSig, 3);
		uint64_t HandleBulletSig = Framework::Memory::FindSignatureStr(XorStr("F3 41 0F 10 19 F3 41 0F 10 41 04"), ModuleBase, ModuleBaseSize);
		if (HandleBulletSig) HandleBullet = HandleBulletSig;
		Offsets::InvisibleAddress = Framework::Memory::FindSignatureStr(XorStr("E8 A5 FA 00 00"), ModuleBase, ModuleBaseSize);
		uint64_t IsEntityOccludedSig = Framework::Memory::FindSignatureStr(XorStr("48 8B C4 48 89 58 ? 48 89 78 ? 55 48 8D A8 ? ? ? ? 48 81 EC ? ? ? ? F6 41"), ModuleBase, ModuleBaseSize);
		if (IsEntityOccludedSig) Offsets::IsEntityOccluded = IsEntityOccludedSig;
		uint64_t NetworkPlayerMgrSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 0D ? ? ? ? 8A D3 48 8B 01 00 50 00 4C 8B 07 48 8B CF"), ModuleBase, ModuleBaseSize);
		if (NetworkPlayerMgrSig) Offsets::NetworkPlayerMgr = Framework::Memory::ResolveRelativeAddress(NetworkPlayerMgrSig, 7);
		uint64_t IsSessionStartedSig = Framework::Memory::FindSignatureStr(XorStr("40 38 35 ? ? ? ? 75 0E 4C 8B C3 49 8B D7 49 8B CE"), ModuleBase, ModuleBaseSize);
		if (IsSessionStartedSig) Offsets::IsSessionStarted = Framework::Memory::ResolveRelativeAddress(IsSessionStartedSig, 7);
	}
	if (World && ReplayInterface) {
		bIsIntialized = true;
	}
	{
		Offsets::NetworkStartTutorialSession = Framework::Memory::FindSignatureStr(XorStr("48 83 EC 28 E8 ? ? ? ? 48 85 C0 74 11 48 8B 88 D0 00 00 00 48 85 C9 74 05 E8"), ModuleBase, ModuleBaseSize);
		Offsets::GetTutorialSessionInstance = Framework::Memory::FindSignatureStr(XorStr("40 53 48 83 EC 20 B2 01 83 CB FF E8 ? ? ? ? 48 85 C0 74 1C 48 8B 80 D0 00 00 00"), ModuleBase, ModuleBaseSize);
		Offsets::NetworkEndTutorialSession = Framework::Memory::FindSignatureStr(XorStr("48 83 EC 28 E8 ? ? ? ? 48 85 C0 74 1A 48 8B 88 D0 00 00 00 48 85 C9 74 0E 80 B9 69 04 00 00 06"), ModuleBase, ModuleBaseSize);
		Offsets::IsInTutorialSession = Framework::Memory::FindSignatureStr(XorStr("40 53 48 83 EC 20 33 DB E8 ? ? ? ? 48 85 C0 74 00 48 8B 88 D0 00 00 00"), ModuleBase, ModuleBaseSize);
		Offsets::IsInTutorialSession2 = Framework::Memory::FindSignatureStr(XorStr("40 53 48 83 EC 00 33 DB E8 ? ? ? ? 48 85 C0 74 00 48 8B 88 00 00 00 00 48 85 C9 74 00 80 B9"), ModuleBase, ModuleBaseSize);
		Offsets::IsTutorialSessionChangePending = Framework::Memory::FindSignatureStr(XorStr("40 53 48 83 EC 20 33 DB E8 ? ? ? ? 48 85 C0 74 18 48 8B 88 D0 00 00 00 48 85 C9 74 0C 8A 99 AB 04 00 00 C0 EB 04"), ModuleBase, ModuleBaseSize);
		Offsets::NetworkOverrideClockTime = Framework::Memory::FindSignatureStr(XorStr("8B 05 ? ? ? ? 66 41 0F 6E C8 0F 57 C0 89 0D ? ? ? ? 89 15 ? ? ? ? 44 89 05"), ModuleBase, ModuleBaseSize);
		Offsets::ApplyForceWrapper = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 57 48 83 EC 50 48 8B 42 10"), ModuleBase, ModuleBaseSize);
		Offsets::SetPedInVehicle = Framework::Memory::FindSignatureStr(XorStr("48 8B C4 44 89 48 00 44 89 40 00 48 89 50 00 48 89 48 00 55 53 56 57 41 54 41 55 41 56 41 57"), ModuleBase, ModuleBaseSize);
		Offsets::EnableControlAction = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 00 48 89 6C 24 00 48 89 74 24 00 57 48 83 EC 00 41 8A F0 8B DA 8B F9"), ModuleBase, ModuleBaseSize);
		Offsets::DisableControlAction = Offsets::EnableControlAction;
		Offsets::HideHudComponentThisFrame = Framework::Memory::FindSignatureStr(XorStr("48 83 EC 00 48 8B 41 00 83 38 00 48 89 6C 24"), ModuleBase, ModuleBaseSize);
		if (Offsets::DisableControlAction) {
			m_OriginalDisableControlAction.resize(5);
			Framework::Memory::ReadProcessMemoryImpl(Offsets::DisableControlAction, m_OriginalDisableControlAction.data(), 5);
		}
		if (Offsets::HideHudComponentThisFrame) {
			m_OriginalHideHudComponent.resize(5);
			Framework::Memory::ReadProcessMemoryImpl(Offsets::HideHudComponentThisFrame, m_OriginalHideHudComponent.data(), 5);
		}
		Offsets::IsEntityVisibleInternal = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 08 55 48 8B EC 48 83 EC 50 F3 0F 10 45 00 F3 0F 10 2A F3 0F 10 5A 08"), ModuleBase, ModuleBaseSize);
		Offsets::GiveWeapon = Framework::Memory::FindSignatureStr(XorStr("48 89 5c 24 00 48 89 6c 24 00 48 89 74 24 00 57 48 83 ec 00 41 8b f0 8b fa 48 8b d9 e8"), ModuleBase, ModuleBaseSize);
		Offsets::NetSync = Framework::Memory::FindSignatureStr(XorStr("0F B7 CA 83 F9 07 7F 5E"), ModuleBase, ModuleBaseSize);
		Offsets::DSync = Framework::Memory::FindSignatureStr(XorStr("75 2E 8B 4B 10 42 8D 04 09"), ModuleBase, ModuleBaseSize);
		Offsets::MagicBulletsPatch = Framework::Memory::FindSignatureStr(XorStr("0F 29 4F 00 83 8F 00 00 00 00 00 48 8B 4F"), ModuleBase, ModuleBaseSize);
		Offsets::ArmsKinematics = Framework::Memory::FindSignatureStr(XorStr("E8 ? ? ? ? 48 83 C3 60 48 FF CF 75 E6 48 8B 5C 24"), ModuleBase, ModuleBaseSize);
		Offsets::LegsKinematics = Framework::Memory::FindSignatureStr(XorStr("E8 ? ? ? ? 48 83 C3 60 48 FF CF 75 DF 48 8B 5C 24 00 48 8B 6C 24 00 48 8B 74 24"), ModuleBase, ModuleBaseSize);
		Offsets::SilentAim = Framework::Memory::FindSignatureStr(XorStr("48 8D 45 00 F3 0F 10 00 F3 0F 10 48 00 F3 0F 11 45"), ModuleBase, ModuleBaseSize);
		Offsets::InfiniteCombatRoll = Framework::Memory::FindSignatureStr(XorStr("89 81 00 00 00 00 8B 87 00 00 00 00 F7 D0"), ModuleBase, ModuleBaseSize);
		Offsets::InfiniteAmmo0 = Framework::Memory::FindSignatureStr(XorStr("41 2B C9 3B C8 0F 4D C8"), ModuleBase, ModuleBaseSize);
		Offsets::InfiniteAmmo1 = Framework::Memory::FindSignatureStr(XorStr("41 2B D1 E8"), ModuleBase, ModuleBaseSize);
		uint64_t AimCPedPatternResultSig = Framework::Memory::FindSignatureStr(XorStr("48 8D 0D ? ? ? ? E8 ? ? ? ? 48 8B 0D ? ? ? ? 48 85 C9 74 05 E8 ? ? ? ? 8A CB"), ModuleBase, ModuleBaseSize);
		if (AimCPedPatternResultSig) Offsets::AimCPedPatternResult = AimCPedPatternResultSig;
		Offsets::NativeStatePatch = Framework::Memory::FindSignatureStr(XorStr("48 89 5C 24 08 57 48 83 EC 20 E8 ? ? ? ? 33 D2 48 8B C8 48 8B F8"), ModuleBase, ModuleBaseSize);
		Offsets::IsAimCamThirdPersonActivePatch = Framework::Memory::FindSignatureStr(XorStr("40 53 48 83 EC 20 E8 ? ? ? ? 33 D2 48 8B C8 E8 ? ? ? ? 33 DB 48 85 C0"), ModuleBase, ModuleBaseSize);
	}
	{
		auto ReadOffset = [&](uint64_t addr, int offset) -> int {
			if (!addr) return 0;
			return Framework::Memory::ReadMemory<int>(addr + offset);
		};
		uint64_t SpeedSigAddr = Framework::Memory::FindSignatureStr(XorStr("0f 2f c2 77 00 f3 0f 10 83 ? ? ? ? 48 83 c4"), ModuleBase, ModuleBaseSize);
		if (SpeedSigAddr) Offsets::SpeedModifier = ReadOffset(SpeedSigAddr, 9);
	uint64_t VehicleEngineSigAddr = Framework::Memory::FindSignatureStr(XorStr("f3 0f 11 80 ? ? ? ? 48 8b 87 ? ? ? ? f3 0f 10 05"), ModuleBase, ModuleBaseSize);
	if (VehicleEngineSigAddr) Offsets::VehicleEngineHealth = ReadOffset(VehicleEngineSigAddr, 4);
	uint64_t ObjectSigAddr = Framework::Memory::FindSignatureStr(XorStr("4c 8b 41 00 4d 85 c9"), ModuleBase, ModuleBaseSize);
	if (ObjectSigAddr) Offsets::CObject = Framework::Memory::ReadMemory<BYTE>(ObjectSigAddr + 3);
	uint64_t CWeaponSigAddr = Framework::Memory::FindSignatureStr(XorStr("48 8b 8b ? ? ? ? 48 8b d7 e8 ? ? ? ? 48 8b 8b ? ? ? ? 48 8b d7 e8"), ModuleBase, ModuleBaseSize);
	if (CWeaponSigAddr) Offsets::CWeapon = ReadOffset(CWeaponSigAddr, 3);
	uint64_t VehicleSigAddr = Framework::Memory::FindSignatureStr(XorStr("4c 8b 94 c7 ? ? ? ? eb 00 4d 8b d6 41 8a 82"), ModuleBase, ModuleBaseSize);
	if (VehicleSigAddr) Offsets::VehicleDriver = ReadOffset(VehicleSigAddr, 4);
	uint64_t RagDollSigAddr = Framework::Memory::FindSignatureStr(XorStr("8b 81 ? ? ? ? 83 e0 00 c1 e0 00 3d 00 00 00 00 0f 8f"), ModuleBase, ModuleBaseSize);
	if (RagDollSigAddr) Offsets::NoRagdoll = ReadOffset(RagDollSigAddr, 2);
	uint64_t SeatBealtAddr = Framework::Memory::FindSignatureStr(XorStr("F6 81 ? ? ? ? 00 75 00 8B 83"), ModuleBase, ModuleBaseSize);
	if (SeatBealtAddr) Offsets::SeatBelt = ReadOffset(SeatBealtAddr, 2);
	uint64_t VehicleDoorsLockAddr = Framework::Memory::FindSignatureStr(XorStr("74 00 83 b9 ? ? ? ? 00 75 00 45 84 f6"), ModuleBase, ModuleBaseSize);
	if (VehicleDoorsLockAddr) Offsets::DoorLock = ReadOffset(VehicleDoorsLockAddr, 4);
	uint64_t HandlingSigAddr = Framework::Memory::FindSignatureStr(XorStr("48 8b 83 ? ? ? ? 8b d5 48 89 44 24 00 4c 89 74 24"), ModuleBase, ModuleBaseSize);
	if (HandlingSigAddr) Offsets::Handling = ReadOffset(HandlingSigAddr, 3);
	uint64_t RecoilSigAddr = Framework::Memory::FindSignatureStr(XorStr("F3 0F 10 B0 ? ? ? ? 49 8B 87"), ModuleBase, ModuleBaseSize);
	if (RecoilSigAddr) Offsets::Recoil = ReadOffset(RecoilSigAddr, 4);
	uint64_t NoSpreadSigAddr = Framework::Memory::FindSignatureStr(XorStr("F3 41 0F 10 B0 ? ? ? ? 48 8B CA"), ModuleBase, ModuleBaseSize);
	if (NoSpreadSigAddr) Offsets::Spread = ReadOffset(NoSpreadSigAddr, 5);
	uint64_t WeaponManagerSigAddr = Framework::Memory::FindSignatureStr(XorStr("48 8B 88 ? ? ? ? 48 83 79 ? ? 74 ? 45 33 C9"), ModuleBase, ModuleBaseSize);
	if (WeaponManagerSigAddr) Offsets::WeaponManager = ReadOffset(WeaponManagerSigAddr, 3);
	uint64_t VehicleManagerSigAddr = Framework::Memory::FindSignatureStr(XorStr("D0 FA 25 ? ? ? ? 00 00 00 00 00 6B"), ModuleBase, ModuleBaseSize);
	if (VehicleManagerSigAddr) Offsets::VehicleManager = ReadOffset(VehicleManagerSigAddr, 3);
	uint64_t HealthSigAddr = Framework::Memory::FindSignatureStr(XorStr("48 8B 82 ? ? ? ? F3 0F 10 83 ? ? ? ?"), ModuleBase, ModuleBaseSize);
	if (HealthSigAddr) Offsets::Health = ReadOffset(HealthSigAddr, 3);
	uint64_t WeaponDamageModifierSigAddr = Framework::Memory::FindSignatureStr(XorStr("F3 0F 10 88 ? ? ? ? EB ? 41 0F 28 CA"), ModuleBase, ModuleBaseSize);
	if (WeaponDamageModifierSigAddr) Offsets::WeaponDamageModifier = ReadOffset(WeaponDamageModifierSigAddr, 4);
	uint64_t WeaponDefenseModifierSigAddr = Framework::Memory::FindSignatureStr(XorStr("F3 0F 11 80 ? ? ? ? F3 0F 10 87 ? ? ? ? 48"), ModuleBase, ModuleBaseSize);
	if (WeaponDefenseModifierSigAddr) Offsets::WeaponDefenseModifier = ReadOffset(WeaponDefenseModifierSigAddr, 4);
	uint64_t WeaponDefenseModifier2SigAddr = Framework::Memory::FindSignatureStr(XorStr("F3 0F 11 ? ? ? ? ? 8A 87 ? ? ? ? C0 E0"), ModuleBase, ModuleBaseSize);
	if (WeaponDefenseModifier2SigAddr) Offsets::WeaponDefenseModifier2 = ReadOffset(WeaponDefenseModifier2SigAddr, 4);
	uint64_t VehicleDamageModifierSigAddr = Framework::Memory::FindSignatureStr(XorStr("74 ? 48 8B 80 ? ? ? ? F3 44 0F 59 88"), ModuleBase, ModuleBaseSize);
	if (VehicleDamageModifierSigAddr) Offsets::VehicleDamageModifier = ReadOffset(VehicleDamageModifierSigAddr, 5);
	uint64_t VehicleDefenseModifierSigAddr = Framework::Memory::FindSignatureStr(XorStr("F6 C1 ? 75 ? 48 8B 83 ? ? ? ? 48 8B 4E"), ModuleBase, ModuleBaseSize);
	if (VehicleDefenseModifierSigAddr) Offsets::VehicleDefenseModifier = ReadOffset(VehicleDefenseModifierSigAddr, 8);
	uint64_t MeleeWeaponDamageModifierSigAddr = Framework::Memory::FindSignatureStr(XorStr("48 8B 85 ? ? ? ? 0F 2F CE 77 ? 0F 28 CE 49"), ModuleBase, ModuleBaseSize);
	if (MeleeWeaponDamageModifierSigAddr) Offsets::MeleeWeaponDamageModifier = ReadOffset(MeleeWeaponDamageModifierSigAddr, 3);
	uint64_t MeleeWeaponDefenseModifierSigAddr = Framework::Memory::FindSignatureStr(XorStr("45 84 ? ? 74 ? 48 8B 83"), ModuleBase, ModuleBaseSize);
	if (MeleeWeaponDefenseModifierSigAddr) Offsets::MeleeWeaponDefenseModifier = ReadOffset(MeleeWeaponDefenseModifierSigAddr, 8);
	uint64_t PlayerStaminaSigAddr = Framework::Memory::FindSignatureStr(XorStr("F3 0F 58 F2 0F 2F F0 F3 0F"), ModuleBase, ModuleBaseSize);
	if (PlayerStaminaSigAddr) {
		Offsets::Stamina = ReadOffset(PlayerStaminaSigAddr, 11);
		uint64_t ConsumptionSigAddr = Framework::Memory::FindSignatureStr(XorStr("F3 0F 5C CE F3 0F 11 83 ? ? ? ? 0F 2F CF"), ModuleBase, ModuleBaseSize);
		if (ConsumptionSigAddr) {
			Offsets::StaminaPatch = ConsumptionSigAddr + 20;
		}
	}
	uint64_t EntityTypeSigAddr = Framework::Memory::FindSignatureStr(XorStr("8B 82 ? ? ? ? C1 E0 ? C1 F8 ? 41 2B C4"), ModuleBase, ModuleBaseSize);
	if (EntityTypeSigAddr) Offsets::EntityType = ReadOffset(EntityTypeSigAddr, 2);
	uint64_t PlayerInfoSigAddr = Framework::Memory::FindSignatureStr(XorStr("48 8B 80 ? ? ? ? 48 85 C0 74 ? 39 90"), ModuleBase, ModuleBaseSize);
	if (PlayerInfoSigAddr) Offsets::PlayerInfo = ReadOffset(PlayerInfoSigAddr, 3);
	}
	CitizemPlayerNamesModule = Framework::Memory::GetModuleBaseByName(Pid, XorStr(L"citizen-playernames-five.dll"));
	if (CitizemPlayerNamesModule) {
		uint64_t NetIdToNamesSig = Framework::Memory::FindSignatureStr(XorStr("48 8B 0D ? ? ? ? 48 23 CA 48 8B 15 ? ? ? ? 48 C1 E1 04 48 03 0D"), CitizemPlayerNamesModule, Framework::Memory::GetModuleBaseSizeByName(Pid, XorStr(L"citizen-playernames-five.dll")));
		if (NetIdToNamesSig) {
			NetIdToNamesPtr = ResolveRelative(NetIdToNamesSig + 21, 3);
		}
		uint64_t GetPlayerNameSig = Framework::Memory::FindSignatureStr(XorStr("40 57 48 83 EC 70 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 60 48 8B F9"), CitizemPlayerNamesModule, Framework::Memory::GetModuleBaseSizeByName(Pid, XorStr(L"citizen-playernames-five.dll")));
		if (GetPlayerNameSig) {
			if (this->BuildNumber < 2060) {
				uint64_t LeaAddr = Framework::Memory::FindSignatureStr(XorStr("48 8D 47 54"), GetPlayerNameSig, 1000);
				if (LeaAddr) Offsets::PlayerName = 0x54;
			}
			else if (this->BuildNumber < 2372) {
				uint64_t LeaAddr = Framework::Memory::FindSignatureStr(XorStr("48 8D 47 5C"), GetPlayerNameSig, 1000);
				if (LeaAddr) Offsets::PlayerName = 0x5C;
			}
			else if (this->BuildNumber < 2944) {
				uint64_t LeaAddr = Framework::Memory::FindSignatureStr(XorStr("48 8D 87 84 00 00 00"), GetPlayerNameSig, 1000);
				if (LeaAddr) Offsets::PlayerName = 0x84;
			}
		}
	}
	ConHostModule = Framework::Memory::GetModuleBaseByName(Pid, XorStr(L"conhost-v2.dll"));
	if (ConHostModule) {
		SetCursorModeAddr = Framework::Memory::FindSignatureStr(XorStr("88 0D ? ? ? ? B2 01 80 F1 01 48 FF 25"), ConHostModule, Framework::Memory::GetModuleBaseSizeByName(Pid, L"conhost-v2.dll"));
	}
}
void FivemSDK::SetBlockInput(bool toggle)
	{
		if (!SetCursorModeAddr) return;
		HANDLE hThread = CreateRemoteThread(Framework::Memory::GetProcessHandle(), NULL, 0, (LPTHREAD_START_ROUTINE)SetCursorModeAddr, (LPVOID)toggle, 0, NULL);
		if (hThread)
		{
			CloseHandle(hThread);
		}
	}
	void FivemSDK::SetPlayerAiming(bool toggle)
	{
		if (!bIsPlayerAiming) return;
		Framework::Memory::WriteMemory<bool>(bIsPlayerAiming, toggle);
	}
	std::string DownloadString(std::string URL)
	{
		HINTERNET hInter = InternetOpenA(XorStr("Mozilla/5.0"), INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
		if (!hInter) return "";
		HINTERNET hUrl = InternetOpenUrlA(hInter, URL.c_str(), NULL, 0, INTERNET_FLAG_RELOAD, 0);
		if (!hUrl)
		{
			InternetCloseHandle(hInter);
			return "";
		}
		std::string Response;
		char Buffer[1024];
		DWORD BytesRead;
		while (InternetReadFile(hUrl, Buffer, sizeof(Buffer), &BytesRead) && BytesRead > 0)
		{
			Response.append(Buffer, BytesRead);
		}
		InternetCloseHandle(hUrl);
		InternetCloseHandle(hInter);
		return Response;
	}
	void FivemSDK::UpdatePlayerNamesHTTP(std::string ip, std::string port)
	{
		std::string url = XorStr("http://") + ip + XorStr(":") + port + XorStr("/players.json");
		std::string jsonResponse = DownloadString(url);
		if (jsonResponse.empty() || jsonResponse[0] != '[') return;
		try
		{
			auto json = nlohmann::json::parse(jsonResponse);
			LockLists.lock();
			PlayerIdToName.clear();
			for (auto& player : json) {
				if (player.contains("id") && player.contains("name")) {
					int id = player["id"];
					std::string name = player["name"];
					PlayerIdToName[id] = name;
				}
			}
			LockLists.unlock();
		}
		catch (...) {
			LockLists.unlock();
		}
	}
	bool IsDeadSDK(uintptr_t cped)
	{
		uintptr_t p = cped + Offsets::EntityType;
		return (Framework::Memory::ReadMemory<int>(p) & 0x2000) == 0 && (Framework::Memory::ReadMemory<int>(p) & 0xFFFFF800) << 18 != 0;
	}
	bool FivemSDK::UpdateEntities()
	{
		if (!pWorld)
		{
			pWorld = (CWorld*)Framework::Memory::ReadMemory<uint64_t>(World);
			if (!pWorld) return false;
		}
		pLocalPlayer = pWorld->LocalPlayer();
		if (pReplayInterface && !pLocalPlayer)
		{
			g_Options.General.ShutDown = true;
			return false;
		}
		if (!pLocalPlayer) return false;
		if (!pReplayInterface)
		{
			pReplayInterface = (CReplayInterface*)Framework::Memory::ReadMemory<uint64_t>(ReplayInterface);
			if (!pReplayInterface) return false;
		}
		if (!pPedInterface)
		{
			pPedInterface = pReplayInterface->PedInterface();
			if (!pPedInterface) return false;
		}
		if (!pCamGameplayDirector)
		{
			pCamGameplayDirector = (CCamGameplayDirector*)Framework::Memory::ReadMemory<uint64_t>(Camera);
			if (!pCamGameplayDirector) return false;
		}
		LockLists.lock();
		EntityList.clear();
		EntityList.shrink_to_fit();
		for (size_t i = 0; i < pPedInterface->PedMaximum(); i++)
		{
			CPed* Ped = pPedInterface->PedList()->Ped(i);
			if (!Ped) continue;
			if ((uint64_t)Ped > 0xCCCCCCCCCCCCC) continue;
			if (Ped->IsAnimal()) continue;
			if (g_Options.Visuals.ESP.Players.ExcludeDeads && Ped->GetHealth() <= 101.f) continue;
			PedStaticInfo StaticInfo;
			{
				StaticInfo.Ped = Ped;
				StaticInfo.iIndex = i;
				StaticInfo.bIsLocalPlayer = (Ped == pLocalPlayer);
				StaticInfo.bIsNPC = Ped->IsNPC();
				if (FriendList.find(Ped) != FriendList.end())
					StaticInfo.bIsFriend = true;
				else
					StaticInfo.bIsFriend = false;
				if (!StaticInfo.bIsNPC)
				{
					StaticInfo.NetId = Ped->GetPlayerInfo()->GetPlayerID();
					StaticInfo.Name = g_Fivem.GetPlayerName((uint64_t)Ped->GetPlayerInfo() + 0x20, StaticInfo.NetId);
				}
				else
				{
					StaticInfo.NetId = -1;
					StaticInfo.Name = XorStr("NPC");
				}
				StaticInfo.crSkeletonData = Framework::Memory::ReadMemory<uint64_t>(Framework::Memory::ReadMemory<uint64_t>(Framework::Memory::ReadMemory<uint64_t>((uintptr_t)Ped + Offsets::FragInsNmGTA) + 0x68) + 0x178);
				auto it_persist = AllEntitesList.find(Ped);
				if (it_persist != AllEntitesList.end()) {
					StaticInfo.last_time_seen = it_persist->second.last_time_seen;
				}
			}
			Entity CurrentEntity;
			CurrentEntity.StaticInfo = StaticInfo;
			if (CurrentEntity.StaticInfo.Name.empty() || CurrentEntity.StaticInfo.Name == XorStr("** Invalid **"))
			{
				if (!PlayerIdToName.empty())
				{
					auto it = PlayerIdToName.find(CurrentEntity.StaticInfo.NetId);
					if (it != PlayerIdToName.end())
					{
						CurrentEntity.StaticInfo.Name = it->second;
					}
					else
					{
						CurrentEntity.StaticInfo.Name = XorStr("username");
					}
				}
			}
			CurrentEntity.Cordinates = Ped->GetCoordinate();
			CurrentEntity.HeadPos = WorldToScreen(GetBonePosVec3(CurrentEntity, SKEL_Head));
			CurrentEntity.Visible = Ped->IsVisible(StaticInfo.last_time_seen);
			CurrentEntity.StaticInfo.last_time_seen = Ped->GetLastTimeSeen();
			if (CurrentEntity.StaticInfo.bIsLocalPlayer)
			{
				LocalPlayerInfo.Ped = Ped;
				LanGame = StaticInfo.bIsNPC;
				LocalPlayerInfo.iIndex = i;
				LocalPlayerInfo.WorldPos = CurrentEntity.Cordinates;
				LocalPlayerInfo.ScreenPos = WorldToScreen(CurrentEntity.Cordinates);
			}
			EntityList.push_back(CurrentEntity);
			AllEntitesList[Ped] = CurrentEntity.StaticInfo;
		}
		LockLists.unlock();
		if (!LanGame)
		{
			if (FivemFolder.empty() || CrashoMetryLocation.empty())
			{
				HKEY hKey;
				WCHAR Buffer[MAX_PATH];
				DWORD BufferSize = sizeof(Buffer);
				if (SafeCall(RegOpenKeyExW)(HKEY_CURRENT_USER, XorStr(L"SOFTWARE\\CitizenFX\\FiveM"), 0, KEY_READ, &hKey) == ERROR_SUCCESS)
				{
					if (RegQueryValueExW(hKey, XorStr(L"Last Run Location"), NULL, NULL, (LPBYTE)Buffer, &BufferSize) == ERROR_SUCCESS)
					{
						std::wstring ws(Buffer);
						std::string str(ws.begin(), ws.end());
						FivemFolder = str;
						CrashoMetryLocation = str + XorStr("data\\cache\\crashometry");
					}
					SafeCall(RegCloseKey)(hKey);
				}
			}
			if ((!CrashoMetryLocation.empty() && std::filesystem::exists(CrashoMetryLocation)) && (ServerIp.empty() || ServerIp.size() < 5))
			{
				std::ifstream Crashometry(CrashoMetryLocation, std::ios::binary);
				if (Crashometry.is_open())
				{
					std::string RawText((std::istreambuf_iterator<char>(Crashometry)), std::istreambuf_iterator<char>());
					Crashometry.close();
					if (!RawText.empty())
					{
						size_t UrlPos = RawText.find(XorStr("last_server_url"));
						if (UrlPos != std::string::npos)
						{
							std::string SearchArea = RawText.substr(UrlPos + 16, 256);
							size_t FirstAlpha = 0;
							while (FirstAlpha < SearchArea.size()) {
								char c = SearchArea[FirstAlpha];
								if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) break;
								FirstAlpha++;
							}
							SearchArea = SearchArea.substr(FirstAlpha);
							size_t EndPos = 0;
							while (EndPos < SearchArea.size()) {
								char c = SearchArea[EndPos];
								if (c == 0 || c < 32 || c > 126) break;
								EndPos++;
							}
							if (EndPos != 0) SearchArea = SearchArea.substr(0, EndPos);
							if (!SearchArea.empty()) {
								size_t DoubleSlash = SearchArea.find(XorStr("://"));
								if (DoubleSlash != std::string::npos) SearchArea = SearchArea.substr(DoubleSlash + 3);
								size_t Slash = SearchArea.find('/');
								if (Slash != std::string::npos) SearchArea = SearchArea.substr(0, Slash);
								size_t Colon = SearchArea.find(':');
								if (Colon != std::string::npos) {
									ServerIp = SearchArea.substr(0, Colon);
									ServerPort = SearchArea.substr(Colon + 1);
								}
								else {
									ServerIp = SearchArea;
									ServerPort = XorStr("30120");
								}
							}
						}
					}
				}
			}
			if (ServerIp.size() > 5 && ServerPort.size() > 1)
			{
				LanGame = false;
				static std::chrono::steady_clock::time_point LastUpdate = std::chrono::steady_clock::now();
				auto Now = std::chrono::steady_clock::now();
				if (std::chrono::duration_cast<std::chrono::seconds>(Now - LastUpdate).count() > 60 || PlayerIdToName.empty())
				{
					LastUpdate = Now;
					std::string ip = ServerIp;
					std::string port = ServerPort;
					std::thread([this, ip, port]() {
						this->UpdatePlayerNamesHTTP(ip, port);
						}).detach();
				}
			}
			else
			{
				LanGame = true;
			}
		}
		return true;
	}
	bool FivemSDK::UpdateVehicles()
	{
		if (!pCamGameplayDirector)
			return false;
		if (!pVehicleInterface)
		{
			pVehicleInterface = pReplayInterface->VehicleInterface();
			if (!pVehicleInterface)
				return false;
		}
		LockLists2.lock();
		VehicleList.clear();
		VehicleList.shrink_to_fit();
		for (size_t i = 0; i < pVehicleInterface->VehicleMaximum(); i++)
		{
			CVehicle* Vehicle = pVehicleInterface->VehicleList()->Vehicle(i);
			if (!Vehicle)
				continue;
			if (Vehicle->GetCoordinate().DistTo(GetLocalPlayerInfo().WorldPos) > 600)
				continue;
			VehicleInfo CurrentVeh;
			CurrentVeh.Vehicle = Vehicle;
			CurrentVeh.ModelInfo = Vehicle->GetModelInfo();
			if (CurrentVeh.ModelInfo)
			{
				CurrentVeh.Name = Framework::Memory::ReadProcessMemoryString(CurrentVeh.ModelInfo + 0x298, 24);
				if (CurrentVeh.Name.size() > 24)
					continue;
			}
			else
				continue;
			CurrentVeh.iIndex = i;
			VehicleList.push_back(CurrentVeh);
		}
		LockLists2.unlock();
	}
	Vector3D GetBonePosByInstFragAndID(uint64_t crSkeletonData, unsigned int BoneID)
	{
		Matrix4x4 v4 = Framework::Memory::ReadMemory<Matrix4x4>(Framework::Memory::ReadMemory<uint64_t>(crSkeletonData + 0x8));
		Matrix4x4 Result = Framework::Memory::ReadMemory<Matrix4x4>(Framework::Memory::ReadMemory<uint64_t>(crSkeletonData + 0x18) + (BoneID << 6));
		Vector3D vec1(v4._11, v4._12, v4._13);
		Vector3D vec2(v4._21, v4._22, v4._23);
		Vector3D vec3(v4._31, v4._32, v4._33);
		Vector3D vec4(v4._41, v4._42, v4._43);
		Vector3D vec5(Result._41, Result._42, Result._43);
		return Vector3D(
			vec1.x * vec5.x + vec4.x + vec2.x * vec5.y + vec3.x * vec5.z,
			vec1.y * vec5.x + vec4.y + vec2.y * vec5.y + vec3.y * vec5.z,
			vec1.z * vec5.x + vec4.z + vec2.z * vec5.y + vec3.z * vec5.z
		);
	}
	Vector3D FivemSDK::GetBonePosVec3(Entity Ped, unsigned int Mask)
	{
		uint64_t FragInstNMGta = Framework::Memory::ReadMemory<uint64_t>(Ped.StaticInfo.Ped + Offsets::FragInsNmGTA);
		if (FragInstNMGta)
		{
			Ped.StaticInfo.crSkeletonData = Framework::Memory::ReadMemory<uint64_t>(Framework::Memory::ReadMemory<uint64_t>(FragInstNMGta + 0x68) + 0x178);
			auto it = Ped.StaticInfo.MaskToBoneId.find(Mask);
			if (it == Ped.StaticInfo.MaskToBoneId.end())
			{
				unsigned int BoneId = 0;
				if (GetPedBoneIndex(Ped, Mask, BoneId))
				{
					if (BoneId)
					{
						Ped.StaticInfo.MaskToBoneId[Mask] = BoneId;
						return GetBonePosByInstFragAndID(Ped.StaticInfo.crSkeletonData, BoneId);
					}
				}
			}
			else
			{
				return GetBonePosByInstFragAndID(Ped.StaticInfo.crSkeletonData, it->second);
			}
		}
		return Ped.Cordinates;
	}
	Vector3D FivemSDK::GetWaypoint()
	{
		if (!BlipList) return { 0, 0, 0 };
		uint64_t BlipListPtr = Framework::Memory::ReadMemory<uint64_t>(BlipList);
		if (!BlipListPtr) return { 0, 0, 0 };
		for (int i = 0; i < 2000; i++)
		{
			uint64_t Blip = Framework::Memory::ReadMemory<uint64_t>(BlipListPtr + (i * 8));
			if (!Blip) continue;
			int Sprite = Framework::Memory::ReadMemory<int>(Blip + 0x40);
			int Color = Framework::Memory::ReadMemory<int>(Blip + 0x44);
			if (Sprite == 8) 
			{
				return Framework::Memory::ReadMemory<Vector3D>(Blip + 0x10);
			}
		}
		return { 0, 0, 0 };
	}
	bool FivemSDK::IsEntityVisible(uint64_t Address)
	{
		if (!Address) return false;
		return (Framework::Memory::ReadMemory<uint8_t>(Address + Offsets::Invisible) & 1) == 1;
	}
	bool FivemSDK::IsVisibleToScript(uint64_t Address)
	{
		if (!Address) return false;
		uint64_t extensionList = Framework::Memory::ReadMemory<uint64_t>(Address + 0x10);
		if (!extensionList) return IsEntityVisible(Address);
		uint64_t visibleExtensionMaybe = Framework::Memory::ReadMemory<uint64_t>(extensionList);
		if (visibleExtensionMaybe > 0x1000)
		{
			uint64_t vtable = Framework::Memory::ReadMemory<uint64_t>(visibleExtensionMaybe);
			if (vtable == Offsets::VisibleExtension)
			{
				return Framework::Memory::ReadMemory<uint32_t>(visibleExtensionMaybe + 0x8) != 0xFFFFFFFB;
			}
		}
		return IsEntityVisible(Address);
	}
	CPed* FivemSDK::GetAimingEntity()
	{
		return (CPed*)Framework::Memory::ReadMemory<uint64_t>(PlayerAimingAt);
	}
	bool FivemSDK::IsPlayerAiming()
	{
		return Framework::Memory::ReadMemory<bool>(bIsPlayerAiming);
	}
	bool FivemSDK::GetPedBoneIndex(Entity Ped, unsigned int Mask, unsigned int& newIdx)
	{
		uint64_t crSkeletonData = Framework::Memory::ReadMemory<uint64_t>(Ped.StaticInfo.crSkeletonData);
		if (Framework::Memory::ReadMemory<int16_t>(crSkeletonData + 0x1A))
		{
			uint16_t v1 = Framework::Memory::ReadMemory<uint16_t>(crSkeletonData + 0x18);
			if (v1)
			{
				int64_t v2 = Framework::Memory::ReadMemory<int64_t>(crSkeletonData + 0x10);
				int Count = 0;
				for (int64_t i = Framework::Memory::ReadMemory<int64_t>(v2 + 0x8 * (Mask % v1)); ; i = Framework::Memory::ReadMemory<int64_t>(i + 0x8))
				{
					Count++;
					if (!i || i >= 0xCCCCCCCCCCCCCC || Count > 3)
						return false;
					int v5 = Framework::Memory::ReadMemory<int>(i);
					if (Mask == v5)
					{
						int v6 = Framework::Memory::ReadMemory<int>(i + 0x4);
						newIdx = v6;
						return true;
					}
				}
			}
		}
		else if (Mask < Framework::Memory::ReadMemory<uint64_t>(crSkeletonData + 0x5E))
		{
			newIdx = Mask;
			return true;
		}
		return false;
	}
	ImVec2 FivemSDK::GetClosestHitBox(Entity Ped)
	{
		ImVec2 Result = ImVec2(0, 0);
		ImVec2 Head = Ped.HeadPos;
		if (!g_Fivem.IsOnScreen(Head))
			return Result;
		ImVec2 Neck = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Ped, SKEL_Neck_1));
		if (!g_Fivem.IsOnScreen(Neck))
			return Result;
		ImVec2 Chest = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Ped, SKEL_Spine3));
		if (!g_Fivem.IsOnScreen(Chest))
			return Result;
		ImVec2 Center = ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f);
		float HeadDistance = Head.DistTo(Center);
		float NeckDistance = Neck.DistTo(Center);
		float ChestDistance = Chest.DistTo(Center);
		float DistancesArray[] = { HeadDistance, NeckDistance, ChestDistance };
		float Closest = DistancesArray[0];
		int ClosestBone = 0;
		for (int i = 0; i < 5; ++i)
		{
			if (DistancesArray[i] < Closest)
			{
				Closest = DistancesArray[i];
				ClosestBone = i;
			}
		}
		switch (ClosestBone)
		{
		case 0: return Head; break;
		case 1: return Neck; break;
		case 2: return Chest; break;
		default: return Head; break;
		}
	}
	bool FivemSDK::FindClosestEntity(float Fov, int MaxDistance, bool NPC, bool ClosestFov, Entity* Output)
	{
		Entity Closest;
		float ClosestWorldDistance = FLT_MAX;
		float ClosestScreenDistance = FLT_MAX;
		std::vector<Entity> ClosestPeds;
		bool Found = false;
		LockLists.lock();
		for (Entity Current : EntityList)
		{
			if (Current.StaticInfo.bIsLocalPlayer)
				continue;
			if (Current.StaticInfo.bIsNPC && !NPC)
				continue;
			float WorldDistance = Current.Cordinates.DistTo(GetLocalPlayerInfo().WorldPos);
			if (WorldDistance > MaxDistance)
				continue;
			ImVec2 ClosestBone = GetClosestHitBox(Current);
			if (ClosestBone.x == 0 && ClosestBone.y == 0)
				continue;
			ImVec2 Center = ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f);
			float ScreenDistance = ClosestBone.DistTo(Center);
			if (ScreenDistance > Fov)
				continue;
			if (ScreenDistance < ClosestScreenDistance)
			{
				ClosestScreenDistance = ScreenDistance;
				if (ClosestFov)
				{
					Closest = Current;
				}
				else
				{
					ClosestPeds.push_back(Current);
				}
			}
		}
		LockLists.unlock();
		if (ClosestFov)
		{
			*Output = Closest;
			if (Closest.StaticInfo.iIndex != -1)
				Found = true;
		}
		else
		{
			for (Entity Current : ClosestPeds)
			{
				float WorldDistance = Current.Cordinates.DistTo(GetLocalPlayerInfo().WorldPos);
				if (WorldDistance < ClosestWorldDistance)
				{
					ClosestWorldDistance = WorldDistance;
					Closest = Current;
					Found = true;
				}
			}
			*Output = Closest;
		}
		return Found;
	}
	void FivemSDK::ProcessCameraMovement(Vector3D WorldPosition, int SmoothHorizontal, int SmoothVertical)
	{
		// Ajuste de �ngulos (Parte Mem�ria)
		if (!pCamGameplayDirector)
			return;

		auto FollowPedCamera = pCamGameplayDirector->GetFollowPedCamera();

		Vector3D CrosshairPosition = FollowPedCamera->GetCrosshairPosition();
		Vector3D ViewAngles = FollowPedCamera->GetViewAngles();

		float Distance = CrosshairPosition.DistTo(WorldPosition);

		Vector3D AimAngles = Vector3D((WorldPosition.x - CrosshairPosition.x) / Distance, (WorldPosition.y - CrosshairPosition.y) / Distance, (WorldPosition.z - CrosshairPosition.z) / Distance);

		Vector3D FinalAngles = AimAngles;

		Vector3D CameraDelta = Vector3D(AimAngles.x - ViewAngles.x, AimAngles.y - ViewAngles.y, AimAngles.z - ViewAngles.z);

		if (SmoothHorizontal > 1)
		{
			FinalAngles.x = ViewAngles.x + CameraDelta.x / (float)SmoothHorizontal;
			FinalAngles.y = ViewAngles.y + CameraDelta.y / (float)SmoothHorizontal;
		}

		if (SmoothVertical > 1)
			FinalAngles.z = ViewAngles.z + CameraDelta.z / (float)SmoothVertical;

		float AimbotFixZ = ViewAngles.z - FollowPedCamera->GetThirdpersonViewAngles().z;

		Vector3D ThirdPersonAngles = FinalAngles;
		ThirdPersonAngles.z = ThirdPersonAngles.z - AimbotFixZ;

		FollowPedCamera->SetThirdpersonViewAngles(ThirdPersonAngles);
		FollowPedCamera->SetViewAngles(FinalAngles);
	}
	void FivemSDK::TeleportToObject(uintptr_t Object, uintptr_t Navigation, uintptr_t ModelInfo, Vector3D Position, Vector3D VisualPosition, bool Stop)
	{
		float BackupMagic = 1.0f;
		if (Stop)
		{
			BackupMagic = Framework::Memory::ReadMemory<float>(ModelInfo + 0x2C);
			Framework::Memory::WriteMemory(ModelInfo + 0x2C, 0.f);
		}
		Framework::Memory::WriteMemory<float>(Object + 0x90, VisualPosition.x);
		Framework::Memory::WriteMemory<float>(Object + 0x94, VisualPosition.y);
		Framework::Memory::WriteMemory<float>(Object + 0x98, VisualPosition.z);
		Framework::Memory::WriteMemory<float>(Navigation + 0x50, Position.x);
		Framework::Memory::WriteMemory<float>(Navigation + 0x54, Position.y);
		Framework::Memory::WriteMemory<float>(Navigation + 0x58, Position.z);
		if (Stop)
		{
			Framework::Memory::WriteMemory(ModelInfo + 0x2C, BackupMagic);
		}
	}
	void FivemSDK::SpectatePed(uint64_t Ped, bool Toggle)
	{
		static std::vector<uint8_t> OriginalCamBytes;
		static std::vector<uint8_t> NopTable =
		{
			0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90
		};
		if (!GameplayCamHolder || !GameplayCamTarget)
			return;
		if (OriginalCamBytes.size() == 0)
		{
			for (size_t i = 0; i < NopTable.size(); i++)
			{
				OriginalCamBytes.push_back(Framework::Memory::ReadMemory<BYTE>(GameplayCamHolder + i));
			}
		}
		Framework::Memory::WriteProcessMemoryImpl(GameplayCamHolder, Toggle ? &NopTable[0] : &OriginalCamBytes[0], NopTable.size());
		Framework::Memory::WriteMemory(GameplayCamTarget, Toggle ? Ped : 0x0);
	}
	void Cheat::FivemSDK::ForceWeaponWheel(bool toggle)
	{
		if (!World) return;
		CPed* pLocalPlayer = Framework::Memory::ReadMemory<CPed*>(World + 0x8);
		if (!pLocalPlayer) return;
		CWeaponManager* pWeaponMgr = pLocalPlayer->GetWeaponManager();
		CWeaponInfo* pWeaponInfo = pWeaponMgr ? pWeaponMgr->GetWeaponInfo() : nullptr;
		if (toggle) {
			if (Offsets::DisableControlAction) Framework::Memory::WriteBytes(Offsets::DisableControlAction, { 0xC3 });
			if (Offsets::HideHudComponentThisFrame) Framework::Memory::WriteBytes(Offsets::HideHudComponentThisFrame, { 0xC3 });
			if (Offsets::EnableControlAction) Framework::Memory::WriteBytes(Offsets::EnableControlAction, { 0xC3, 0x90, 0x90, 0x90, 0x90 });
			pLocalPlayer->SetConfigFlag(CPED_CONFIG_FLAG_BlockWeaponSwitching, false);
			if (pWeaponInfo) {
				pWeaponInfo->SetWeaponFlag(WeaponFlag::HiddenFromWeaponWheel, false);
			}
		}
		else {
			if (Offsets::DisableControlAction && !m_OriginalDisableControlAction.empty()) 
				Framework::Memory::WriteBytes(Offsets::DisableControlAction, { m_OriginalDisableControlAction[0] });
			if (Offsets::HideHudComponentThisFrame && !m_OriginalHideHudComponent.empty()) 
				Framework::Memory::WriteBytes(Offsets::HideHudComponentThisFrame, { m_OriginalHideHudComponent[0] });
			if (Offsets::EnableControlAction && !m_OriginalDisableControlAction.empty()) 
				Framework::Memory::WriteBytes(Offsets::EnableControlAction, m_OriginalDisableControlAction);
			pLocalPlayer->SetConfigFlag(CPED_CONFIG_FLAG_BlockWeaponSwitching, true);
			if (pWeaponInfo) {
				pWeaponInfo->SetWeaponFlag(WeaponFlag::HiddenFromWeaponWheel, true);
			}
		}
	}
	ImVec2 FivemSDK::WorldToScreen(Vector3D Pos)
	{
		if (!pViewPort)
		{
			pViewPort = Framework::Memory::ReadMemory<uint64_t>(ViewPort);
			if (!pViewPort)
				return ImVec2(0, 0);
		}
		Matrix4x4 ViewMatrix = Framework::Memory::ReadMemory<Matrix4x4>(pViewPort + 0x24C);
		ViewMatrix.TransposeThisMatrix();
		Vector4D VecX(ViewMatrix._21, ViewMatrix._22, ViewMatrix._23, ViewMatrix._24);
		Vector4D VecY(ViewMatrix._31, ViewMatrix._32, ViewMatrix._33, ViewMatrix._34);
		Vector4D VecZ(ViewMatrix._41, ViewMatrix._42, ViewMatrix._43, ViewMatrix._44);
		Vector3D ScreenPos;
		ScreenPos.x = (VecX.x * Pos.x) + (VecX.y * Pos.y) + (VecX.z * Pos.z) + VecX.w;
		ScreenPos.y = (VecY.x * Pos.x) + (VecY.y * Pos.y) + (VecY.z * Pos.z) + VecY.w;
		ScreenPos.z = (VecZ.x * Pos.x) + (VecZ.y * Pos.y) + (VecZ.z * Pos.z) + VecZ.w;
		if (ScreenPos.z <= 0.1f)
			return ImVec2(0, 0);
		ScreenPos.z = 1.0f / ScreenPos.z;
		ScreenPos.x *= ScreenPos.z;
		ScreenPos.y *= ScreenPos.z;
		ScreenPos.x = (ImGui::GetIO().DisplaySize.x / 2) + (0.5f * ScreenPos.x * ImGui::GetIO().DisplaySize.x + 0.5f);
		ScreenPos.y = (ImGui::GetIO().DisplaySize.y / 2) - (0.5f * ScreenPos.y * ImGui::GetIO().DisplaySize.y + 0.5f);
		return ImVec2(ScreenPos.x, ScreenPos.y);
	}
	uint32_t GetRelayIpAddress(uint64_t PeerAddress)
	{
		if (g_Fivem.GetGameVersion() >= GAME_VERSION_GAME_b2944)
			return Framework::Memory::ReadMemory<uint32_t>(PeerAddress + 72);
		if (g_Fivem.GetGameVersion() >= GAME_VERSION_GAME_b2372)
			return Framework::Memory::ReadMemory<uint32_t>(PeerAddress + 60);
		return Framework::Memory::ReadMemory<uint32_t>(PeerAddress + 20);
	}
	uint32_t GetPublicIpAddress(uint64_t PeerAddress)
	{
		if (g_Fivem.GetGameVersion() >= GAME_VERSION_GAME_b2944)
			return Framework::Memory::ReadMemory<uint32_t>(PeerAddress + 168);
		if (g_Fivem.GetGameVersion() >= GAME_VERSION_GAME_b2372)
			return Framework::Memory::ReadMemory<uint32_t>(PeerAddress + 76);
		return Framework::Memory::ReadMemory<uint32_t>(PeerAddress + 28);
	}
	uint32_t GetLocalIpAddress(uint64_t PeerAddress)
	{
		if (g_Fivem.GetGameVersion() >= GAME_VERSION_GAME_b2944)
			return Framework::Memory::ReadMemory<uint32_t>(PeerAddress + 176);
		if (g_Fivem.GetGameVersion() >= GAME_VERSION_GAME_b2372)
			return Framework::Memory::ReadMemory<uint32_t>(PeerAddress + 84);
		return Framework::Memory::ReadMemory<uint32_t>(PeerAddress + 36);
	}
	std::string FivemSDK::GetPlayerName(uint64_t PeerAddress, int GameNetId)
	{
		static std::unordered_map<int, std::string> g_NetToIdNames;
		auto it = g_NetToIdNames.find(GameNetId);
		if (it != g_NetToIdNames.end())
		{
			return it->second.c_str();
		}
		std::string Result = XorStr("** Invalid **");
		if (PeerAddress == 0x20)
			return Result;
		uint32_t RelayIpAddr = GetRelayIpAddress(PeerAddress);
		uint32_t PublicIpAddr = GetPublicIpAddress(PeerAddress);
		uint32_t LocalAddr = GetLocalIpAddress(PeerAddress);
		int NetId = 0;
		uint32_t CurAddress = 0;
		if (g_Fivem.GetGameVersion() < GAME_VERSION_GAME_b2944)
		{
			if (RelayIpAddr != LocalAddr || RelayIpAddr != PublicIpAddr)
				return Framework::Memory::ReadProcessMemoryString(PeerAddress + Offsets::PlayerName, 64).c_str();
			CurAddress = RelayIpAddr;
		}
		else
		{
			CurAddress = LocalAddr;
		}
		NetId = (CurAddress & 0xFFFF) ^ 0xFEED;
		uint64_t HashPart1 = static_cast<uint8_t>(NetId) ^ 0xCBF29CE484222325;
		uint64_t HashPart2 = static_cast<uint8_t>(NetId >> 8) ^ 0x100000001B3 * HashPart1;
		uint64_t HashPart3 = static_cast<uint8_t>(NetId >> 16) ^ 0x100000001B3 * HashPart2;
		uint64_t HashPart4 = static_cast<uint8_t>(NetId >> 24) ^ 0x100000001B3 * HashPart3;
		uint64_t Hash = 0x100000001B3 * HashPart4;
		uint64_t HashMask = Framework::Memory::ReadMemory<uint64_t>(g_Fivem.NetIdToNamesPtr + 0x18);
		uint64_t HashPosition = Hash & HashMask;
		uint64_t TableBase = Framework::Memory::ReadMemory<uint64_t>(g_Fivem.NetIdToNamesPtr);
		uint64_t IndexAddress = TableBase + 0x10 * HashPosition;
		uint64_t Index = Framework::Memory::ReadMemory<uint64_t>(IndexAddress + sizeof(uint64_t));
		if (!Index)
			return Result;
		uint64_t EndAddress = Framework::Memory::ReadMemory<uint64_t>(g_Fivem.NetIdToNamesPtr - 0x10);
		if (Index == EndAddress)
			return Result;
		uint64_t InitialValue = Framework::Memory::ReadMemory<uint64_t>(Index);
		if (NetId != Framework::Memory::ReadMemory<DWORD>(Index + 0x10))
		{
			while (Index != InitialValue)
			{
				Index = Framework::Memory::ReadMemory<uint64_t>(Index + 8);
				if (NetId == Framework::Memory::ReadMemory<DWORD>(Index + 0x10))
					break;
			}
		}
		if (Index != EndAddress)
		{
			uint64_t StringLength = Framework::Memory::ReadMemory<uint64_t>(Index + 0x30);
			if (StringLength >= 16)
			{
				uint64_t StringPointer = Framework::Memory::ReadMemory<uint64_t>(Index + 0x18);
				if (StringPointer)
				{
					Result = Framework::Memory::ReadProcessMemoryString(StringPointer, 64).c_str();
				}
			}
			else
			{
				Result = Framework::Memory::ReadProcessMemoryString(Index + 0x18, 32).c_str();
			}
			if (!Result.empty() && Result.length() > 0)
			{
				g_NetToIdNames[GameNetId] = Result;
			}
		}
		return Result;
	}
	bool FivemSDK::IsOnScreen(ImVec2 Pos)
	{
		if (Pos.x < 0.1f || Pos.y < 0.1 || Pos.x > ImGui::GetIO().DisplaySize.x || Pos.y > ImGui::GetIO().DisplaySize.y)
			return false;
		return true;
	}
	void FivemSDK::SetVehicleExplodeOnImpact(uintptr_t VehicleAddress, bool Toggle)
	{
		if (!VehicleAddress) return;
		uintptr_t addr = VehicleAddress + 0x96D; 
		unsigned char flag = Framework::Memory::ReadMemory<unsigned char>(addr);
		if (Toggle)
			flag |= 0x01;
		else
			flag &= ~0x01;
		Framework::Memory::WriteMemory<unsigned char>(addr, flag);
	}
	void FivemSDK::SetVehicleCustomPrimaryColour(uintptr_t VehicleAddress, int R, int G, int B)
	{
		if (!VehicleAddress) return;
		uint64_t ColorPtr = Framework::Memory::ReadMemory<uint64_t>(Framework::Memory::ReadMemory<uint64_t>(VehicleAddress + 0x48) + 0x20);
		if (!ColorPtr) return;
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xA4, (uint8_t)R);
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xA5, (uint8_t)G);
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xA6, (uint8_t)B);
		unsigned char flag = Framework::Memory::ReadMemory<unsigned char>(ColorPtr + 0x16E);
		Framework::Memory::WriteMemory<unsigned char>(ColorPtr + 0x16E, flag | 0x10);
	}
	void FivemSDK::SetVehicleCustomSecondaryColour(uintptr_t VehicleAddress, int R, int G, int B)
	{
		if (!VehicleAddress) return;
		uint64_t ColorPtr = Framework::Memory::ReadMemory<uint64_t>(Framework::Memory::ReadMemory<uint64_t>(VehicleAddress + 0x48) + 0x20);
		if (!ColorPtr) return;
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xA8, (uint8_t)R);
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xA9, (uint8_t)G);
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xAA, (uint8_t)B);
		unsigned char flag = Framework::Memory::ReadMemory<unsigned char>(ColorPtr + 0x16E);
		Framework::Memory::WriteMemory<unsigned char>(ColorPtr + 0x16E, flag | 0x20);
	}
	void FivemSDK::SetVehicleCustomWheelColour(uintptr_t VehicleAddress, int R, int G, int B)
	{
		if (!VehicleAddress) return;
		uint64_t ColorPtr = Framework::Memory::ReadMemory<uint64_t>(Framework::Memory::ReadMemory<uint64_t>(VehicleAddress + 0x48) + 0x20);
		if (!ColorPtr) return;
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xB0, (uint8_t)R);
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xB1, (uint8_t)G);
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xB2, (uint8_t)B);
		unsigned char flag = Framework::Memory::ReadMemory<unsigned char>(ColorPtr + 0x16E);
		Framework::Memory::WriteMemory<unsigned char>(ColorPtr + 0x16E, flag | 0x80);
	}
	void FivemSDK::SetVehicleCustomInteriorColour(uintptr_t VehicleAddress, int R, int G, int B)
	{
		if (!VehicleAddress) return;
		uint64_t ColorPtr = Framework::Memory::ReadMemory<uint64_t>(Framework::Memory::ReadMemory<uint64_t>(VehicleAddress + 0x48) + 0x20);
		if (!ColorPtr) return;
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xB4, (uint8_t)R);
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xB5, (uint8_t)G);
		Framework::Memory::WriteMemory<uint8_t>(ColorPtr + 0xB6, (uint8_t)B);
	}
	void FivemSDK::SetEntityAsNoLongerNeeded(int EntityHandle)
	{
		Shellcode::SetEntityAsNoLongerNeeded(EntityHandle);
	}
	void PreventAnimationsFromStart(bool Toggle)
	{
		if (!Cheat::Offsets::EnableControlAction) return;
		static std::vector<uint8_t> OriginalBytes;
		if (OriginalBytes.empty()) {
			OriginalBytes.resize(5);
			Framework::Memory::ReadProcessMemoryImpl(Cheat::Offsets::EnableControlAction, OriginalBytes.data(), 5);
		}
		if (Toggle) {
			Framework::Memory::WriteBytes(Cheat::Offsets::EnableControlAction, { 0xC3, 0x90, 0x90, 0x90, 0x90 });
		}
		else {
			if (!OriginalBytes.empty()) {
				Framework::Memory::WriteBytes(Cheat::Offsets::EnableControlAction, OriginalBytes);
			}
		}
	}
	void FivemSDK::DisableKinematics(bool Toggle)
	{
		if (!Offsets::ArmsKinematics || !Offsets::LegsKinematics)
			return;
		static std::vector<uint8_t> OriginalArmsBytes;
		static std::vector<uint8_t> OriginalLegsBytes;
		static std::vector<uint8_t> NopTable =
		{
			0x90, 0x90, 0x90, 0x90, 0x90
		};
		if (OriginalArmsBytes.empty())
		{
			std::vector<uint8_t> CurrentArms;
			for (size_t i = 0; i < NopTable.size(); i++) {
				CurrentArms.push_back(Framework::Memory::ReadMemory<uint8_t>(Offsets::ArmsKinematics + i));
			}
			if (CurrentArms[0] == 0x90) {
				return;
			}
			OriginalArmsBytes = CurrentArms;
		}
		if (OriginalLegsBytes.empty())
		{
			std::vector<uint8_t> CurrentLegs;
			for (size_t i = 0; i < NopTable.size(); i++) {
				CurrentLegs.push_back(Framework::Memory::ReadMemory<uint8_t>(Offsets::LegsKinematics + i));
			}
			if (CurrentLegs[0] == 0x90) {
				return;
			}
			OriginalLegsBytes = CurrentLegs;
		}
		Framework::Memory::WriteProcessMemoryImpl(Offsets::ArmsKinematics, Toggle ? &NopTable[0] : &OriginalArmsBytes[0], NopTable.size());
		Framework::Memory::WriteProcessMemoryImpl(Offsets::LegsKinematics, Toggle ? &NopTable[0] : &OriginalLegsBytes[0], NopTable.size());
	}
}
