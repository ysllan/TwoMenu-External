#pragma once
#include <Windows.h>
#include <string>
#include <vector>
#include <Dependencies/ImGui/imgui.h>

namespace Cheat
{
	struct ClothingPreset
	{
		std::string name;
		int mask = 0, pants = 0, torso = 0, bag = 0, shoes = 0, accessory = 0, shirt = 0, body_armor = 0, decals = 0, jaqueta = 0;
		int mask_tex = 0, pants_tex = 0, torso_tex = 0, bag_tex = 0, shoes_tex = 0, accessory_tex = 0, shirt_tex = 0, body_armor_tex = 0, decals_tex = 0, jaqueta_tex = 0;
	};

	struct SavedLocation
	{
		std::string name;
		float x = 0.0f, y = 0.0f, z = 0.0f;
	};

	class Options
	{
	public:
		struct LegitBot
		{
			struct AimBotOptions
			{
				bool Enabled = false;
				bool ClosestFov = false;
				bool IgnoreDead = false;
				int KeyBind = 0;
				int KeyBindState = 0;
				bool TargetNPC = false;
				bool VisibleCheck = false;
				int HitBox = 0;
				int MaxDistance = 0;
				int FOV = 0;
				int SmoothHorizontal = 0;
				int SmoothVertical = 0;

				// Bypass Aim (Puxa a mira com configurações específicas)
				int ForcedAimFOV = 150;
				int ForcedAimMaxDistance = 250;
				int ForcedAimSpeed = 10;

				// Bypass Key
				int BypassAimbotKey = 0;
				int BypassAimbotKeyState = 0;
			} AimBot;

			struct MagicBulletOptions
			{
				bool Enabled = false;
			} MagicBullet;

			struct TriggerBotOptions
			{
				bool Enabled = false;
				bool AutoTrigger = false;
				bool IgnoreDead = false;
				int KeyBind = 0;
				int KeyBindState = 0;
				bool ShotNPC = false;
				bool VisibleCheck = false;
				int MaxDistance = 0;
				int ReactionTime = 0;
			} Trigger;

			struct SilentAimOptions
			{
				bool Enabled = false;
				bool ClosestFov = false;
				bool IgnoreDead = false;
				int Fov = 0;
				int KeyBind = 0;
				int KeyBindState = 0;
				int MissChance = 0;
				bool ShotNPC = false;
				bool VisibleCheck = false;
				int MaxDistance = 0;
				int HitBox = 0;

				// Bypass Aim (Puxa a mira com configurações específicas)
				int ForcedAimFOV = 150;
				int ForcedAimMaxDistance = 250;
			} SilentAim;
		} LegitBot;

		struct Visuals
		{
			struct ESP
			{
				struct Players
				{
					bool Enabled = false;
					bool AdminESP = false;
					bool ShowLocalPlayer = true;
					bool ShowNPCs = false;
					bool VisibleOnly = false;
					bool ExcludeDeads = false;
					int RenderDistance = 600.0f;
					bool Box = false;
					bool Skeleton = true;
					bool HeadPoint = true;
					bool Name = true;
					ImVec2 NameRawPos = { 0.f, 0.f };
					int NamePosNum = 0;
					bool HealthBar = false;
					ImVec2 HealthBarRawPos = { 0.f, 0.f };
					int HealthBarPosNum = 0;
					bool ArmorBar = false;
					ImVec2 ArmorBarRawPos = { 0.f, 0.f };
					int ArmorBarPosNum = 0;
					bool WeaponName = false;
					bool Distance = true;
					bool SnapLines = false;
					float FriendSkeletonColor[4] = { 0.f, 0.f, 0.f, 0.f };
					float TextColor[4] = { 0.f, 0.f, 0.f, 0.f };
					float BoxColor[4] = { 0.f, 0.f, 0.f, 0.f };
					float SkeletonColor[4] = { 0.f, 0.f, 0.f, 0.f };
					float HealthBarColor[4] = { 0.f, 0.f, 0.f, 0.f };
					float ArmorColor[4] = { 0.f, 0.f, 0.f, 0.f };
					float SnapLinesColor[4] = { 0.f, 0.f, 0.f, 0.f };
					float InvisibleColor[4] = { 1.f, 0.f, 0.f, 1.f };
					float FriendColor[4] = { 0.f, 0.5f, 1.f, 1.f };
					float LocalColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f }; // Added LocalColor

					struct RadarOptions
					{
						bool Enabled = false;
						bool ShowPlayers = true;
						bool ShowNPCs = false;
						bool ShowVehicles = false;
						bool ShowNames = false;
						bool CircleStyle = true;
						bool ShowWaves = true;
						bool AnimateWaves = true;
						int Size = 200;
						int Range = 150;
						float PosX = 20.0f;
						float PosY = 20.0f;
						float BackgroundColor[4] = { 0.07f, 0.07f, 0.08f, 0.8f };
						float BorderColor[4] = { 0.7f, 0.0f, 1.0f, 1.0f };
						float EnemyColor[4] = { 1.0f, 0.0f, 0.0f, 1.0f };
						float FriendColor[4] = { 0.0f, 1.0f, 0.0f, 1.0f };
						float VehicleColor[4] = { 0.0f, 0.5f, 1.0f, 1.0f };
						bool IsDragging = false;
					} Radar;

					struct AuraRadarOptions
					{
						bool Enabled = false;
						int Hitbox = 1; // 0: Head, 1: Pelvis, 2: Foot
						float Radius = 100.0f;
						float RingSize = 0.8f;
						float ArrowSize = 0.10f;
						float Color[4] = { 0.7f, 0.0f, 1.0f, 1.0f };
					} Aura;
				} Players;

				struct Vehicles
				{
					bool Enabled = false;
					bool IgnoreOccupiedVehicles = false;
					float TextColor[4] = { 1.f, 1.f, 1.f, 1.f };
					float MarkerColor[4] = { 1.f, 0.f, 0.f, 1.f };
					float BoxColor[4] = { 1.f, 1.f, 1.f, 1.f };
					float SnapLinesColor[4] = { 1.f, 1.f, 1.f, 1.f };
					bool Marker = false;
					bool Distance = false;
					bool Model = false;
					bool Box = false;
						bool Box3D = false;
						bool HealthBar = false;
					bool SnapLines = false;
					int RenderDistance = 600;
				} Vehicles;
			} ESP;
		} Visuals;

		struct Misc
		{
			struct Screen
			{
				bool ShowAimbotFov = false;
				float AimbotFovColor[4] = { 0.f, 0.f, 0.f, 0.f };
				bool ShowSilentAimFov = false;
				float SilentFovColor[4] = { 0.f, 0.f, 0.f, 0.f };
			} Screen;

			struct Exploits
			{
				struct LocalPlayerOptions
				{
					bool Shrink = false;
					bool Invencible = false;
					int InvencibleBind = 0;
					float ModifySpeed = 0.0f;
					bool InfiniteCombatRoll = false;
					bool InfiniteStamina = false;
					bool RemoveCollisions = false;
					bool SeatBelt = false;
					bool NoRagdoll = false;
					bool OverrideCamDistance = false;
					float CamDistance = 0.f;
					bool SuperJump = false;
					bool BoomFist = false;
					bool Noclip = true;
					bool CorrerAlgemado = false;
					int NoclipKey = 0;
					int NoclipKeyState = 0;
					int NoclipModifier = 2;
					bool SoloSession = false;
					bool SemiSoloSession = false;
					bool SemiGodmode = false;
					bool Absorption = false;
					float AbsorptionAmount = 50.0f;
					float NoClipSpeed = 150.0f;
					int TpWayKey = 0;
					int TpWayKeyState = 0;
					bool ForceWeaponWheel = false;
					bool Freecam = false;
					float FreecamSpeed = 0.0f;
					bool OverrideFov = false;
					float FovValue = 0.0f;
					bool SpeedHack = false;
					bool ModifySwimSpeed = false;
					float SwimSpeed = 1.0f;
					bool Antiaim = false;
					bool Invisible = false;
					bool ForcedAim = false;
					int ForcedAimKey = 0;
					int ForcedAimKeyState = 0;
					bool BeastJump = false;
					bool FireAmmo = false;
					bool ExplosiveAmmo = false;
					bool PreventAnimations = false;
					bool StealVehicle = false;
					bool PeekAssistEnabled = false;
					int SavePeekPositionKey = 0;
					int SavePeekPositionKeyState = 0;
					int TeleportToPeekPositionKey = 0;
					int TeleportToPeekPositionKeyState = 0;

					struct PlayerInteractionWheelOptions
					{
						bool Enabled = false;
					} PlayerInteractionWheel;
				} LocalPlayer;

				struct VehicleOptions
				{
					bool JumpingCar = false;
					bool RocketBoost = false;
					bool Ramp = false;
					bool Parachute = false;
					bool Tank = false;
					bool ExplodeOnImpact = false;
					bool GodMode = false;
					bool MagnetVehicle = false;
					bool SuperHandling = false;
					bool ModifyAcceleration = false;
					float AccelerationValue = 0.f;
					bool ModifyMinTraction = false;
					float MinTractionValue = 0.f;
					bool ModifyMaxTraction = false;
					float MaxTractionValue = 0.f;
					bool ModifyCameraDistance = false;
					float CameraDistanceValue = 0.f;
					bool ModifyGravity = false;
					float GravityValue = 9.8f;
					bool RemoveDeformation = false;
					bool CustomColor = false;
					float PrimaryColor[3] = { 0.f, 0.f, 0.f };
					float SecondaryColor[3] = { 0.f, 0.f, 0.f };
					bool Fly = false;
					float FlySpeed = 0.f;
					bool Jump = false;
					bool Rocket = false;
					bool AutoFix = false;
					bool EngineFix = false;
					bool PetrolTankFix = false;
					bool OilTankFix = false;
					bool WaterTankFix = false;
					bool NeverExplode = false;
					bool TankMode = false;
					bool UnlockCar = false;
					bool LookToUnlock = false;
					bool PullVehicle = false;
					bool ShowLockUnlock = false;
					bool VehicleInteractionWheel = false;
				} Vehicle;

				struct WeaponOptions
				{
					bool ExplosiveAmmo = false;
					bool NoReload = false;
					bool InfiniteAmmo = false;
					bool RemoveRecoil = false;
					bool RemoveSpread = false;
					bool RapidFire = false;
					bool DoubleShot = false;
					bool DamageBoost = false;
					float DamageBoostAmount = 1.0f;
					bool SafeDamageBoost = false;
					float SafeDamageBoostAmount = 1.0f;
					bool EnableWeaponSize = false;
					float WeaponSize = 1.0f;
					bool EnableRange = false;
					float Range = 250.0f;
					bool EnableBulletSpeed = false;
					float BulletSpeed = 1.0f;
					bool EnableBulletsBatch = false;
					int BulletsBatch = 1;
					bool EnableWeaponFov = false;
					float WeaponFov = 1.0f;
				} Weapon;

				struct WorldOptions
				{
					bool FreezeTime = false;
				} World;

				struct ClothingOptions
				{
					struct Clothing
					{
						int mask = 0, pants = 0, torso = 0, bag = 0, shoes = 0, accessory = 0, shirt = 0, body_armor = 0, decals = 0, jaqueta = 0;
						int mask_tex = 0, pants_tex = 0, torso_tex = 0, bag_tex = 0, shoes_tex = 0, accessory_tex = 0, shirt_tex = 0, body_armor_tex = 0, decals_tex = 0, jaqueta_tex = 0;
					} Clothing;
					std::vector<ClothingPreset> Presets;
					std::vector<SavedLocation> SavedLocations;
				} Misc;
			} Exploits;

			struct Teleport
			{
				int Location = 0;
			} Teleport;
		} Misc;

		struct General
		{
			std::string UserName;
			std::string UserExpires;
			std::string UserRole;
			bool BindList = false;
			bool AdminList = false;
			int Language = 0;
			int ThreadDelay = 1;

			int FontEspStyle = 0;
			int FontLetterCase = 0;
			int FontHighlight = 0;
			float FontHeight = 0.f;

			int MenuKey = VK_INSERT;
			int MenuKeyState = 0;
			bool CaptureBypass = false;
			bool WaterMark = true;
			bool ShutDown = false;

			struct Login
			{
				bool RememberMe = false;
				char Username[64] = "";
				char Password[64] = "";
				char License[64] = "";
			} Login;
		} General;

		struct CheatGlobalUsage
		{
			bool bIsSpectatingEntity = false;
			bool bIsRemoteControllingVehicle = false;
			uint64_t SpectatingEntity = 0;
			uint64_t ControllingVehicle = 0;
		} CheatGlobalUsage;
	};
}

inline Cheat::Options g_Options;
