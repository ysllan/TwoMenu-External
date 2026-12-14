#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <mutex>
#include <unordered_map>
#include <regex>
#include <fstream>
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include "Classes.hpp"
#include <Framework/Framework.hpp>

namespace Cheat
{
	enum GAME_VERSION
	{
		GAME_VERSION_GAME_b2060, GAME_VERSION_GTA_b2060,
		GAME_VERSION_GAME_b2189, GAME_VERSION_GTA_b2189,
		GAME_VERSION_GAME_b2372, GAME_VERSION_GTA_b2372,
		GAME_VERSION_GAME_b2545, GAME_VERSION_GTA_b2545,
		GAME_VERSION_GAME_b2612, GAME_VERSION_GTA_b2612,
		GAME_VERSION_GAME_b2699, GAME_VERSION_GTA_b2699,
		GAME_VERSION_GAME_b2802, GAME_VERSION_GTA_b2802,
		GAME_VERSION_GAME_b2944, GAME_VERSION_GTA_b2944,
		GAME_VERSION_GAME_b3095, GAME_VERSION_GTA_b3095,
		GAME_VERSION_GAME_b3258, GAME_VERSION_GTA_b3258,
		GAME_VERSION_GAME_b3323, GAME_VERSION_GTA_b3323,
		GAME_VERSION_GAME_b3407, GAME_VERSION_GTA_b3407,
		GAME_VERSION_GAME_b3570, GAME_VERSION_GTA_b3570
	};

	struct PedStaticInfo
	{
		CPed* Ped;
		int iIndex = -1;
		int NetId;
		bool bIsLocalPlayer;
		bool bIsNPC;
		std::string Name;
		uint64_t crSkeletonData;
		bool bIsFriend = false;
		uint64_t last_time_seen = 0;
		std::unordered_map<unsigned int, unsigned> MaskToBoneId;
	};

	struct Entity
	{
		PedStaticInfo StaticInfo;
		Vector3D Cordinates;
		bool Visible;
		ImVec2 HeadPos;
	};

	struct LocalPEDInfo
	{
		CPed* Ped;
		int iIndex;
		ImVec2 ScreenPos;
		Vector3D WorldPos;
	};

	struct VehicleInfo
	{
		CVehicle* Vehicle;
		std::string Name;
		uint64_t ModelInfo;
		int iIndex = -1;
	};

	class FivemSDK
	{
	public:
		void Intialize();
		bool UpdateEntities();
		bool UpdateVehicles();

		void SetVehicleCustomPrimaryColour(uintptr_t VehicleAddress, int R, int G, int B);
		void SetVehicleCustomSecondaryColour(uintptr_t VehicleAddress, int R, int G, int B);
		void SetVehicleCustomWheelColour(uintptr_t VehicleAddress, int R, int G, int B);
		void SetVehicleCustomInteriorColour(uintptr_t VehicleAddress, int R, int G, int B);
		void SetVehicleExplodeOnImpact(uintptr_t VehicleAddress, bool Toggle);
		void SetInvisible(uintptr_t ObjectAddress, bool toggle);
		void SetEntityAsNoLongerNeeded(int EntityHandle);

		DWORD GetPid() { return Pid; }
		uint64_t GetModuleBase() { return ModuleBase; };
		uint64_t GetResquestRagdoll() { return RequestRagdoll; };
		LocalPEDInfo GetLocalPlayerInfo() { return LocalPlayerInfo; }
		CCamGameplayDirector* GetCamGameplayDirector() { return pCamGameplayDirector; }
		std::vector<Entity> GetEntitiyList() { return EntityList; }
		std::vector<VehicleInfo> GetVehicleList() { return VehicleList; }
		uint64_t GetHandleBulletAddress() { return HandleBullet; }
		uint64_t GetCanCombatRollAddress() { return CanCombatRoll; }
		uint64_t GetUpdateCamBasePositionAddress() { return UpdateCamBasePosition; }
		uint64_t GetBlipListAddress() { return BlipList; }
		uint64_t GetInvisibleAddress() { return Offsets::InvisibleAddress; }

		CPed* GetAimingEntity();
		bool IsPlayerAiming();
		uint64_t SyncTreeGetter(std::string SyncName);
		Vector3D GetBonePosVec3(Entity Ped, unsigned int Mask);
		bool GetPedBoneIndex(Entity Ped, unsigned int Mask, unsigned int& newIdx);
		ImVec2 GetClosestHitBox(Entity Ped);
		bool FindClosestEntity(float Fov, int MaxDistance, bool NPC, bool ClosestFov, Entity* Output);
		void ProcessCameraMovement(Vector3D WorldPosition, int SmoothHorizontal, int SmoothVertical);
		void TeleportToObject(uintptr_t Object, uintptr_t Navigation, uintptr_t ModelInfo, Vector3D Position, Vector3D VisualPosition, bool Stop);
		void SpectatePed(uint64_t Ped, bool Toggle);
		void ForceWeaponWheel(bool toggle);
		void DisableKinematics(bool Toggle);
		void SetBlockInput(bool toggle);
		void SetPlayerAiming(bool toggle);
		void UpdatePlayerNamesHTTP(std::string ip, std::string port);
		ImVec2 WorldToScreen(Vector3D Pos);
		bool IsOnScreen(ImVec2 Pos);
		Vector3D GetWaypoint();
		std::string GetPlayerName(uint64_t PeerAddress, int GameNetId);
		GAME_VERSION GetGameVersion() { return GameVersion; }
		bool IsInitialized() { return bIsIntialized; }

		bool IsEntityVisible(uint64_t Address);
		bool IsVisibleToScript(uint64_t Address);

		std::unordered_map<CPed*, PedStaticInfo> FriendList;
		std::unordered_map<CPed*, PedStaticInfo> AllEntitesList;

	public:
		bool bIsIntialized = false;
		int BuildNumber = 0;
		uint64_t World = 0;
		uint64_t ReplayInterface = 0;
		uint64_t ViewPort = 0;
		uint64_t Camera = 0;
		uint64_t SwapChain = 0;
		uint64_t PointerToHandle = 0;
		uint64_t BoneMask = 0;
		uint64_t GetGameplayCamRot = 0;
		uint64_t GetFinalRenderedCamRot = 0;
		uint64_t GetGameplayCamCoord = 0;
		uint64_t GetPedBoneIndexAddr = 0;
		uint64_t GetScriptEntity = 0;
		uint64_t DeletePed = 0;
		uint64_t DeleteVehicle = 0;
		uint64_t DeleteObject = 0;
		uint64_t GetNetObjById = 0;
		uint64_t CreateObject = 0;
		uint64_t AttachEntityToEntity = 0;
		uint64_t HasEntityClearLosToEntity = 0;
		uint64_t ClearPedTasks = 0;
		uint64_t SetCurrentPedWeapon = 0;
		uint64_t ExplodeVehicle = 0;
		uint64_t AddWeapon = 0;
		uint64_t CreateVehicle = 0;
		uint64_t Room = 0;
		uint64_t bIsPlayerAiming = 0;
		uint64_t PlayerAimingAt = 0;
		uint64_t HandleBullet = 0;
		uint64_t GameplayCamHolder = 0;
		uint64_t GameplayCamTarget = 0;
		uint64_t CanCombatRoll = 0;
		uint64_t UpdateCamBasePosition = 0;
		uint64_t BlipList = 0;
		uint64_t NetIdToNamesPtr = 0;
		uint64_t CitizemPlayerNamesModule = 0;
		uint64_t ConHostModule = 0;
		uint64_t SetCursorModeAddr = 0;
		uint64_t RequestRagdoll = 0;
		uint64_t HasControlAddr = 0;

		DWORD Pid;
		uint64_t ModuleBase;
		uint64_t ModuleBaseSize;

		std::string ModuleName;
		std::string FivemFolder;
		std::string CrashoMetryLocation;
		std::string ServerIp;
		std::string ServerPort;
		nlohmann::json PlayersInfo;
		std::unordered_map<int, std::string> PlayerIdToName;
		bool LanGame;
		GAME_VERSION GameVersion;

	private:
		CWorld* pWorld;
		CPed* pLocalPlayer;
		CReplayInterface* pReplayInterface;
		CPedInterface* pPedInterface;
		CVehicleInterface* pVehicleInterface;
		CCamGameplayDirector* pCamGameplayDirector;
		uint64_t pViewPort;
		std::mutex LockLists;
		std::mutex LockLists2;
		std::vector<Entity> EntityList;
		LocalPEDInfo LocalPlayerInfo;
		std::vector<VehicleInfo> VehicleList;

		std::vector<uint8_t> m_OriginalDisableControlAction;
		std::vector<uint8_t> m_OriginalHideHudComponent;
	};

	inline FivemSDK g_Fivem;
}
