#include "Interface.hpp"
#include <Cheat/Config/Options.hpp>
#include <Cheat/Cheat.hpp>
#include <Cheat/Config/ConfigSystem.hpp>
#include <Cheat/SDK/Fivem.hpp>
#include <Cheat/Features/Misc/ResourceList.hpp>
#include <Cheat/Features/Misc/GiveWeapon.hpp>
#include <Cheat/Features/Misc/Exploits.hpp>
#include <Framework/Render/Assets/Custom.hpp>
#include <Framework/Render/Assets.hpp>
#include <Framework/Localization.hpp>
#include <Cheat/Shellcode/Shellcode.hpp>
#include "Assets/LoginImage.hpp"
#include <d3d11.h>
#include <thread>
#include <mutex>

enum eWeaponTypes { Melee, Handguns, SMGs, Shotguns, AssaultRifles, MachineGuns, SniperRifles, HeavyWeapons, Throwables, Misc };
struct WeaponSpawn_t { std::string Name; unsigned int WeaponHash; eWeaponTypes WeaponType; };

static std::vector<WeaponSpawn_t> WeaponList = {
	{ XorStr("Dagger"), 0x92A27487, Melee }, { XorStr("Bat"), 0x958A4A8F, Melee }, { XorStr("Bottle"), 0xF9E6AA4B, Melee }, { XorStr("Crowbar"), 0x84BD7BFD, Melee }, { XorStr("Unarmed"), 0xA2719263, Melee }, { XorStr("Flashlight"), 0x8BB05FD7, Melee }, { XorStr("GolfClub"), 0x440E4788, Melee }, { XorStr("Hammer"), 0x4E875F73, Melee }, { XorStr("Hatchet"), 0xF9DCBF2D, Melee }, { XorStr("Knuckle"), 0xD8DF3C3C, Melee }, { XorStr("Knife"), 0x99B507EA, Melee }, { XorStr("Machete"), 0xDD5DF8D9, Melee }, { XorStr("Switchblade"), 0xDFE37640, Melee }, { XorStr("Nightstick"), 0x678B81B1, Melee }, { XorStr("Wrench"), 0x19044EE0, Melee }, { XorStr("BattleAxe"), 0xCD274149, Melee }, { XorStr("PoolCue"), 0x94117305, Melee }, { XorStr("StoneHatchet"), 0x3813FC08, Melee },
	{ XorStr("Pistol"), 0x1B06D571, Handguns }, { XorStr("PistolMk2"), 0xBFE256D4, Handguns }, { XorStr("CombatPistol"), 0x5EF9FEC4, Handguns }, { XorStr("APPistol"), 0x22D8FE39, Handguns }, { XorStr("StunGun"), 0x3656C8C1, Handguns }, { XorStr("Pistol50"), 0x99AEEB3B, Handguns }, { XorStr("SNSPistol"), 0xBFD21232, Handguns }, { XorStr("SNSPistolMk2"), 0x88374054, Handguns }, { XorStr("HeavyPistol"), 0xD205520E, Handguns }, { XorStr("VintagePistol"), 0x83839C4, Handguns }, { XorStr("FlareGun"), 0x47757124, Handguns }, { XorStr("MarksmanPistol"), 0xDC4DB296, Handguns }, { XorStr("Revolver"), 0xC1B3C3D1, Handguns }, { XorStr("RevolverMk2"), 0xCB96392F, Handguns }, { XorStr("DoubleAction"), 0x97EA20B8, Handguns }, { XorStr("RayPistol"), 0xAF3696A1, Handguns }, { XorStr("CeramicPistol"), 0x2B5EF5EC, Handguns }, { XorStr("NavyRevolver"), 0x917F6C8C, Handguns },
	{ XorStr("MicroSMG"), 0x13532244, SMGs }, { XorStr("SMG"), 0x2BE6766B, SMGs }, { XorStr("SMGMk2"), 0x78A97CD0, SMGs }, { XorStr("AssaultSMG"), 0xEFE7E2DF, SMGs }, { XorStr("CombatPDW"), 0xA3D4D34, SMGs }, { XorStr("MachinePistol"), 0xDB1AA450, SMGs }, { XorStr("MiniSMG"), 0xBD248B55, SMGs }, { XorStr("RayCarbine"), 0x476BF155, SMGs },
	{ XorStr("PumpShotgun"), 0x1D073A89, Shotguns }, { XorStr("PumpShotgunMk2"), 0x555AF99A, Shotguns }, { XorStr("SawnoffShotgun"), 0x7846A318, Shotguns }, { XorStr("AssaultShotgun"), 0xE284C527, Shotguns }, { XorStr("BullpupShotgun"), 0x9D61E50F, Shotguns }, { XorStr("Musket"), 0xA89CB99E, Shotguns }, { XorStr("HeavyShotgun"), 0x3AABBBAA, Shotguns },
	{ XorStr("AssaultRifle"), 0xBFEFFF6D, AssaultRifles }, { XorStr("AssaultRifleMk2"), 0x394F415C, AssaultRifles }, { XorStr("CarbineRifle"), 0x83BF0278, AssaultRifles }, { XorStr("CarbineRifleMk2"), 0xFAD1F1C9, AssaultRifles }, { XorStr("AdvancedRifle"), 0xAF113F99, AssaultRifles }, { XorStr("SpecialCarbine"), 0xC0A3098D, AssaultRifles }, { XorStr("SpecialCarbineMk2"), 0x969C3D67, AssaultRifles }, { XorStr("BullpupRifle"), 0x7F229F94, AssaultRifles }, { XorStr("BullpupRifleMk2"), 0x84D6FAFD, AssaultRifles }, { XorStr("CompactRifle"), 0x624FE830, AssaultRifles },
	{ XorStr("MG"), 0x9D07F764, MachineGuns }, { XorStr("CombatMG"), 0x7FD62962, MachineGuns }, { XorStr("CombatMGMk2"), 0xDBBD7280, MachineGuns }, { XorStr("Gusenberg"), 0x61012683, MachineGuns },
	{ XorStr("SniperRifle"), 0x5FC3C11, SniperRifles }, { XorStr("HeavySniper"), 0xC472FE2, SniperRifles }, { XorStr("HeavySniperMk2"), 0xA914799, SniperRifles }, { XorStr("MarksmanRifle"), 0xC734385A, SniperRifles }, { XorStr("MarksmanRifleMk2"), 0x6A6C02E0, SniperRifles },
	{ XorStr("RPG"), 0xB1CA77B1, HeavyWeapons }, { XorStr("GrenadeLauncher"), 0xA284510B, HeavyWeapons }, { XorStr("GrenadeLauncherSmoke"), 0x4DD2DC56, HeavyWeapons }, { XorStr("Minigun"), 0x42BF8A85, HeavyWeapons }, { XorStr("Firework"), 0x7F7497E5, HeavyWeapons }, { XorStr("Railgun"), 0x6D544C99, HeavyWeapons }, { XorStr("HomingLauncher"), 0x63AB0442, HeavyWeapons }, { XorStr("CompactGrenadeLauncher"), 0x781FE4A, HeavyWeapons }, { XorStr("RayMinigun"), 0xB62D1F67, HeavyWeapons },
	{ XorStr("Grenade"), 0x93E220BD, Throwables }, { XorStr("BZGas"), 0xA0973D5E, Throwables }, { XorStr("Molotov"), 0x24B17070, Throwables }, { XorStr("StickyBomb"), 0x2C3731D9, Throwables }, { XorStr("ProximityMine"), 0xAB564B93, Throwables }, { XorStr("Snowball"), 0x787F0BB, Throwables }, { XorStr("PipeBomb"), 0xBA45E8B8, Throwables }, { XorStr("Ball"), 0x23C9F95C, Throwables }, { XorStr("SmokeGrenade"), 0xFDBC8A50, Throwables }, { XorStr("Flare"), 0x497FACC3, Throwables },
	{ XorStr("PetrolCan"), 0x34A67B97, Misc }, { XorStr("Parachute"), 0xFBAB5776, Misc }, { XorStr("FireExtinguisher"), 0x60EC506, Misc }
};

inline Cheat::ConfigManager ConfigManager;

struct MarkerT
{
	Vector3D Position;
	std::string Name;
};

int CurrentTab = 0;
std::vector<MarkerT> MarkerList;

void PopulateMarkers()
{
	MarkerList.clear();
	MarkerList.push_back({ Vector3D(212.6681f, -813.7118f, 30.7386f), Localization::Get(XorStr("Meeting Point")) });
	MarkerList.push_back({ Vector3D(99.7721f, -743.7130f, 45.7547f), Localization::Get(XorStr("FIB-Tower")) });
	MarkerList.push_back({ Vector3D(-1039.2391f, -2666.4702f, 13.8307f), Localization::Get(XorStr("Airport")) });
	MarkerList.push_back({ Vector3D(3627.5176f, 3754.3137f, 28.5157f), Localization::Get(XorStr("Humanlabs")) });
	MarkerList.push_back({ Vector3D(1404.8857f, 3162.1936f, 40.4341f), Localization::Get(XorStr("Sandyshores Airfield")) });
	MarkerList.push_back({ Vector3D(-2326.4241f, 3053.1711f, 32.8150f), Localization::Get(XorStr("Armybase")) });
	MarkerList.push_back({ Vector3D(501.6581f, 5604.9321f, 797.9105f), Localization::Get(XorStr("Mount Chiliad")) });
	MarkerList.push_back({ Vector3D(-1448.0753f, -766.6392f, 23.5332f), Localization::Get(XorStr("Del Perro Pier")) });
	MarkerList.push_back({ Vector3D(298.7408f, -581.9695f, 43.2608f), Localization::Get(XorStr("Pillbox")) });
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

#include <Framework/Render/Assets/WeaponImages.hpp>

namespace Framework {
	static ImTextureID GetWeaponTexture(const std::string& name) {
		using namespace Assets;
		if (name == XorStr("AdvancedRifle")) return (ImTextureID)weapon_advancedrifle_tex;
		if (name == XorStr("APPistol")) return (ImTextureID)weapon_appistol_tex;
		if (name == XorStr("AssaultRifle")) return (ImTextureID)weapon_assaultrifle_tex;
		if (name == XorStr("AssaultRifleMk2")) return (ImTextureID)weapon_assaultrifle_mk2_tex;
		if (name == XorStr("AssaultShotgun")) return (ImTextureID)weapon_assaultshotgun_tex;
		if (name == XorStr("AssaultSMG")) return (ImTextureID)weapon_assaultsmg_tex;
		if (name == XorStr("AutoShotgun")) return (ImTextureID)weapon_autoshotgun_tex;
		if (name == XorStr("Bat")) return (ImTextureID)weapon_bat_tex;
		if (name == XorStr("BattleAxe")) return (ImTextureID)weapon_battleaxe_tex;
		if (name == XorStr("Bottle")) return (ImTextureID)weapon_bottle_tex;
		if (name == XorStr("BullpupRifle")) return (ImTextureID)weapon_bullpuprifle_tex;
		if (name == XorStr("BullpupRifleMk2")) return (ImTextureID)weapon_bullpuprifle_mk2_tex;
		if (name == XorStr("BullpupShotgun")) return (ImTextureID)weapon_bullpupshotgun_tex;
		if (name == XorStr("BZGas")) return (ImTextureID)weapon_bzgas_tex;
		if (name == XorStr("CarbineRifle")) return (ImTextureID)weapon_carbinerifle_tex;
		if (name == XorStr("CarbineRifleMk2")) return (ImTextureID)weapon_carbinerifle_mk2_tex;
		if (name == XorStr("CeramicPistol")) return (ImTextureID)weapon_ceramicpistol_tex;
		if (name == XorStr("CombatMG")) return (ImTextureID)weapon_combatmg_tex;
		if (name == XorStr("CombatMGMk2")) return (ImTextureID)weapon_combatmg_mk2_tex;
		if (name == XorStr("CombatPDW")) return (ImTextureID)weapon_combatpdw_tex;
		if (name == XorStr("CombatPistol")) return (ImTextureID)weapon_combatpistol_tex;
		if (name == XorStr("CombatShotgun")) return (ImTextureID)weapon_combatshotgun_tex;
		if (name == XorStr("CompactGrenadeLauncher")) return (ImTextureID)weapon_compactlauncher_tex;
		if (name == XorStr("CompactRifle")) return (ImTextureID)weapon_compactrifle_tex;
		if (name == XorStr("Crowbar")) return (ImTextureID)weapon_crowbar_tex;
		if (name == XorStr("Dagger")) return (ImTextureID)weapon_dagger_tex;
		if (name == XorStr("DoubleAction")) return (ImTextureID)weapon_doubleaction_tex;
		if (name == XorStr("FireExtinguisher")) return (ImTextureID)weapon_fireextinguisher_tex;
		if (name == XorStr("Firework")) return (ImTextureID)weapon_firework_tex;
		if (name == XorStr("Flare")) return (ImTextureID)weapon_flare_tex;
		if (name == XorStr("FlareGun")) return (ImTextureID)weapon_flaregun_tex;
		if (name == XorStr("Flashlight")) return (ImTextureID)weapon_flashlight_tex;
		if (name == XorStr("GolfClub")) return (ImTextureID)weapon_golfclub_tex;
		if (name == XorStr("Grenade")) return (ImTextureID)weapon_grenade_tex;
		if (name == XorStr("GrenadeLauncher")) return (ImTextureID)weapon_grenadelauncher_tex;
		if (name == XorStr("GrenadeLauncherSmoke")) return (ImTextureID)weapon_grenadelauncher_smoke_tex;
		if (name == XorStr("Gusenberg")) return (ImTextureID)weapon_gusenberg_tex;
		if (name == XorStr("Hammer")) return (ImTextureID)weapon_hammer_tex;
		if (name == XorStr("Hatchet")) return (ImTextureID)weapon_hatchet_tex;
		if (name == XorStr("HeavyPistol")) return (ImTextureID)weapon_heavypistol_tex;
		if (name == XorStr("HeavyShotgun")) return (ImTextureID)weapon_heavyshotgun_tex;
		if (name == XorStr("HeavySniper")) return (ImTextureID)weapon_heavysniper_tex;
		if (name == XorStr("HeavySniperMk2")) return (ImTextureID)weapon_heavysniper_tex;
		if (name == XorStr("HomingLauncher")) return (ImTextureID)weapon_hominglauncher_tex;
		if (name == XorStr("Knife")) return (ImTextureID)weapon_knife_tex;
		if (name == XorStr("Knuckle")) return (ImTextureID)weapon_knuckle_tex;
		if (name == XorStr("Machete")) return (ImTextureID)weapon_machete_tex;
		if (name == XorStr("MachinePistol")) return (ImTextureID)weapon_machinepistol_tex;
		if (name == XorStr("MarksmanPistol")) return (ImTextureID)weapon_marksmanpistol_tex;
		if (name == XorStr("MarksmanRifle")) return (ImTextureID)weapon_marksmanrifle_tex;
		if (name == XorStr("MarksmanRifleMk2")) return (ImTextureID)weapon_marksmanrifle_mk2_tex;
		if (name == XorStr("MG")) return (ImTextureID)weapon_mg_tex;
		if (name == XorStr("MicroSMG")) return (ImTextureID)weapon_microsmg_tex;
		if (name == XorStr("Minigun")) return (ImTextureID)weapon_minigun_tex;
		if (name == XorStr("MiniSMG")) return (ImTextureID)weapon_minismg_tex;
		if (name == XorStr("Molotov")) return (ImTextureID)weapon_molotov_tex;
		if (name == XorStr("Musket")) return (ImTextureID)weapon_musket_tex;
		if (name == XorStr("NavyRevolver")) return (ImTextureID)weapon_navyrevolver_tex;
		if (name == XorStr("Nightstick")) return (ImTextureID)weapon_nightstick_tex;
		if (name == XorStr("PipeBomb")) return (ImTextureID)weapon_pipebomb_tex;
		if (name == XorStr("Pistol")) return (ImTextureID)weapon_pistol_tex;
		if (name == XorStr("PistolMk2")) return (ImTextureID)weapon_pistol_mk2_tex;
		if (name == XorStr("Pistol50")) return (ImTextureID)weapon_pistol50_tex;
		if (name == XorStr("PoolCue")) return (ImTextureID)weapon_poolcue_tex;
		if (name == XorStr("ProximityMine")) return (ImTextureID)weapon_proxmine_tex;
		if (name == XorStr("PumpShotgun")) return (ImTextureID)weapon_pumpshotgun_tex;
		if (name == XorStr("PumpShotgunMk2")) return (ImTextureID)weapon_pumpshotgun_mk2_tex;
		if (name == XorStr("Railgun")) return (ImTextureID)weapon_railgun_tex;
		if (name == XorStr("Revolver")) return (ImTextureID)weapon_revolver_tex;
		if (name == XorStr("RevolverMk2")) return (ImTextureID)weapon_revolver_mk2_tex;
		if (name == XorStr("RPG")) return (ImTextureID)weapon_rpg_tex;
		if (name == XorStr("SawnoffShotgun")) return (ImTextureID)weapon_sawnoffshotgun_tex;
		if (name == XorStr("SMG")) return (ImTextureID)weapon_smg_tex;
		if (name == XorStr("SMGMk2")) return (ImTextureID)weapon_smg_mk2_tex;
		if (name == XorStr("SniperRifle")) return (ImTextureID)weapon_sniperrifle_tex;
		if (name == XorStr("SNSPistol")) return (ImTextureID)weapon_snspistol_tex;
		if (name == XorStr("SNSPistolMk2")) return (ImTextureID)weapon_snspistol_mk2_tex;
		if (name == XorStr("SpecialCarbine")) return (ImTextureID)weapon_specialcarbine_tex;
		if (name == XorStr("SpecialCarbineMk2")) return (ImTextureID)weapon_specialcarbine_mk2_tex;
		if (name == XorStr("StunGun")) return (ImTextureID)weapon_stungun_tex;
		if (name == XorStr("Switchblade")) return (ImTextureID)weapon_switchblade_tex;
		if (name == XorStr("TearGas")) return (ImTextureID)weapon_bzgas_tex;
		if (name == XorStr("TripleAction")) return nullptr;
		if (name == XorStr("VintagePistol")) return (ImTextureID)weapon_vintagepistol_tex;
		if (name == XorStr("Wrench")) return (ImTextureID)weapon_wrench_tex;
		if (name == XorStr("Parachute")) return (ImTextureID)gadget_parachute_tex;
		if (name == XorStr("Ball")) return (ImTextureID)weapon_ball_tex;

		if (name == XorStr("StoneHatchet")) return (ImTextureID)weapon_stone_hatchet_tex;
		if (name == XorStr("RayPistol")) return (ImTextureID)weapon_raypistol_tex;
		if (name == XorStr("RayCarbine")) return (ImTextureID)weapon_raycarbine_tex;
		if (name == XorStr("RayMinigun")) return (ImTextureID)weapon_rayminigun_tex;
		if (name == XorStr("SmokeGrenade")) return (ImTextureID)weapon_smokegrenade_tex;
		if (name == XorStr("Snowball")) return (ImTextureID)weapon_snowball_tex;
		if (name == XorStr("Unarmed")) return (ImTextureID)weapon_unarmed_tex;
		if (name == XorStr("MilitaryRifle")) return (ImTextureID)weapon_militaryrifle_tex;
		if (name == XorStr("PetrolCan")) return (ImTextureID)weapon_petrolcan_tex;
		if (name == XorStr("StickyBomb")) return (ImTextureID)weapon_stickybomb_tex;

		return nullptr;
	}
}

namespace Framework
{
	void Interface::Initialize(HWND Window, HWND TargetWindow, ID3D11Device* Device, ID3D11DeviceContext* DeviceContext)
	{
		hWindow = Window;
		hTargetWindow = TargetWindow;
		IDevice = Device;

		ImGui::CreateContext();
		ImGui_ImplWin32_Init(hWindow);
		ImGui_ImplDX11_Init(Device, DeviceContext);

		if (g_Options.General.Language == 0)
			Localization::LoadLanguage(XorStr("pt-br"));
		else
			Localization::LoadLanguage(XorStr("en"));

		PopulateMarkers();

		Assets::Initialize(IDevice);
		UpdateStyle();
	}

	void Interface::UpdateStyle()
	{
		ImGuiIO& io = ImGui::GetIO();
		ImGuiStyle* Style = &ImGui::GetStyle();

		Style->WindowRounding = 10.0f;
		Style->WindowBorderSize = 0;
		Style->WindowPadding = ImVec2(0, 0);
		Style->WindowShadowSize = 0;
		Style->ScrollbarSize = 8;

		Style->Colors[ImGuiCol_WindowBg] = ImColor(0, 0, 0, 0);
		Style->Colors[ImGuiCol_Border] = ImColor(0, 0, 0, 0);
		Style->Colors[ImGuiCol_Separator] = ImColor(0, 0, 0, 0);
		Style->Colors[ImGuiCol_SeparatorActive] = ImColor(0, 0, 0, 0);
		Style->Colors[ImGuiCol_SeparatorHovered] = ImColor(0, 0, 0, 0);
		Style->Colors[ImGuiCol_ResizeGrip] = ImColor(0, 0, 0, 0);
		Style->Colors[ImGuiCol_ResizeGripActive] = ImColor(0, 0, 0, 0);
		Style->Colors[ImGuiCol_ResizeGripHovered] = ImColor(0, 0, 0, 0);
		Style->Colors[ImGuiCol_ChildBg] = ImColor(0, 0, 0, 0);
		Style->Colors[ImGuiCol_Text] = ImColor(1.f, 1.f, 1.f, 0.8f);
		Style->Colors[ImGuiCol_TextSelectedBg] = ImColor(255, 56, 56, 100);

		// TWO MENU: identidade visual vermelha #FF3838.
		// O tema compartilhado no Custom.hpp usa o mesmo Accent.
		// Mantem o layout, os atalhos e a logica das funcoes existentes.
		Custom::Style.Accent[0] = 1.0f;       // R = 255
		Custom::Style.Accent[1] = 56.0f / 255.0f; // G = 56
		Custom::Style.Accent[2] = 56.0f / 255.0f; // B = 56

		g_Options.General.UserName = "Local";
		g_Options.General.UserRole = "Menu On";
	}

	void Interface::RenderLogin()
	{
		// Sem formulario de login nesta copia.
	}

	void Interface::RenderGui()
	{
		static float MenuAnimation = 0.0f;
		float AnimationSpeed = 5.0f * ImGui::GetIO().DeltaTime; // Aumentado para ser mais rápido (de 2.0 para 5.0)

		if (bIsMenuOpen)
			MenuAnimation = ImLerp(MenuAnimation, 1.0f, AnimationSpeed);
		else
			MenuAnimation = ImLerp(MenuAnimation, 0.0f, AnimationSpeed);

		if (MenuAnimation <= 0.001f && !bIsMenuOpen)
			return;

		ImVec2 ScreenSize = ImGui::GetIO().DisplaySize;
		ImVec2 TargetSize = Custom::MenuSize;
		ImVec2 CenterPos = ImVec2((ScreenSize.x - TargetSize.x) * 0.5f, (ScreenSize.y - TargetSize.y) * 0.5f);

		// Ease Out Cubic para abertura do menu
		float EasedValue = 1.0f - powf(1.0f - MenuAnimation, 3.0f);

		// Além do tamanho, vamos animar o Alpha do estilo para um fade-in suave
		ImGui::GetStyle().Alpha = EasedValue;

		ImVec2 AnimatedSize = ImVec2(TargetSize.x * EasedValue, TargetSize.y * EasedValue);
		ImVec2 AnimatedPos = ImVec2(
			CenterPos.x + (TargetSize.x - AnimatedSize.x) * 0.5f,
			CenterPos.y + (TargetSize.y - AnimatedSize.y) * 0.5f
		);

		ImGui::SetNextWindowSize(AnimatedSize);

		// Centraliza apenas na primeira vez que o menu abre após o login
		static bool firstOpenCentered = false;
		if (!firstOpenCentered) {
			ImGui::SetNextWindowPos(CenterPos, ImGuiCond_Appearing);
			if (MenuAnimation > 0.99f) {
				firstOpenCentered = true;
			}
		}

		ImGui::PushStyleVar(ImGuiStyleVar_Alpha, EasedValue);
		if (ImGui::Begin((Localization::Get(XorStr("Menu")) + XorStr("###MainMenu")).c_str(), &bIsMenuOpen, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground))
		{
			// Permite arrastar o menu clicando em qualquer lugar vazio
			if (ImGui::IsWindowHovered() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
				ImVec2 delta = ImGui::GetIO().MouseDelta;
				ImVec2 pos = ImGui::GetWindowPos();
				ImGui::SetWindowPos(ImVec2(pos.x + delta.x, pos.y + delta.y));
			}

			static bool lastMenuState = false;
			if (bIsMenuOpen && !lastMenuState) {
				ImGui::SetWindowFocus();
			}
			lastMenuState = bIsMenuOpen;

			Custom::DrawBackground(AnimatedSize);

			ImVec2 Size = AnimatedSize; // Use the animated size for internal calculations
			float SideBarWidth = 190.0f * (Size.x / Custom::MenuSize.x);
			float TopBarHeight = 60.0f * (Size.y / Custom::MenuSize.y);

			ImGui::SetCursorPos(ImVec2(0, 0));
			ImGui::BeginChild(Localization::Get(XorStr("LeftChild")).c_str(), ImVec2(SideBarWidth, Size.y), false, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar);
			{
				const float sidebarScale = Size.y / Custom::MenuSize.y;
				const float sidebarTopReserved = 120.0f * sidebarScale;
				const float sidebarBottomReserved = 85.0f * sidebarScale;
				const float sidebarContentHeight = 340.0f * sidebarScale;
				const float sidebarListY = sidebarTopReserved + ImMax(0.0f,
					(Size.y - sidebarTopReserved - sidebarBottomReserved - sidebarContentHeight) * 0.5f);
				ImGui::SetCursorPosY(sidebarListY);
				ImGui::SetCursorPosX(10);
				ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f, 2.0f));
				ImGui::BeginGroup();
				{
					ImGui::PushFont(Framework::Assets::InterBold);
					ImGui::TextColored(ImColor(1.f, 1.f, 1.f, 0.55f), Localization::Get(XorStr("AIMBOT")).c_str());
					ImGui::PopFont();
					if (ImGui::Tab(Localization::Get(XorStr("LegitBot")).c_str(), ICON_FA_CROSSHAIRS, CurrentTab == 0)) CurrentTab = 0;

					ImGui::Dummy(ImVec2(0, 3));

					ImGui::PushFont(Framework::Assets::InterBold);
					ImGui::TextColored(ImColor(1.f, 1.f, 1.f, 0.55f), Localization::Get(XorStr("VISUALS")).c_str());
					ImGui::PopFont();
					if (ImGui::Tab(Localization::Get(XorStr("Visuals")).c_str(), ICON_FA_EYE, CurrentTab == 1)) CurrentTab = 1;

					ImGui::Dummy(ImVec2(0, 3));

					ImGui::PushFont(Framework::Assets::InterBold);
					ImGui::TextColored(ImColor(1.f, 1.f, 1.f, 0.55f), Localization::Get(XorStr("PLAYER")).c_str());
					ImGui::PopFont();
					if (ImGui::Tab(Localization::Get(XorStr("Local")).c_str(), ICON_FA_USER, CurrentTab == 2)) CurrentTab = 2;
					if (ImGui::Tab(Localization::Get(XorStr("Vehicle")).c_str(), ICON_FA_CAR, CurrentTab == 3)) CurrentTab = 3;

					ImGui::Dummy(ImVec2(0, 3));

					ImGui::PushFont(Framework::Assets::InterBold);
					ImGui::TextColored(ImColor(1.f, 1.f, 1.f, 0.55f), Localization::Get(XorStr("WORLD")).c_str());
					ImGui::PopFont();
					if (ImGui::Tab(Localization::Get(XorStr("World")).c_str(), ICON_FA_GLOBE, CurrentTab == 4)) CurrentTab = 4;

					ImGui::Dummy(ImVec2(0, 3));

					ImGui::PushFont(Framework::Assets::InterBold);
					ImGui::TextColored(ImColor(1.f, 1.f, 1.f, 0.55f), Localization::Get(XorStr("MISC")).c_str());
					ImGui::PopFont();
					if (ImGui::Tab(Localization::Get(XorStr("Misc")).c_str(), ICON_FA_BOX, CurrentTab == 5)) CurrentTab = 5;
					if (ImGui::Tab(Localization::Get(XorStr("Resource")).c_str(), ICON_FA_LIST, CurrentTab == 6)) CurrentTab = 6;
					if (ImGui::Tab(Localization::Get(XorStr("Configs")).c_str(), ICON_FA_GEAR, CurrentTab == 7)) CurrentTab = 7;
				}
				ImGui::EndGroup();
				ImGui::PopStyleVar();
			}
			ImGui::EndChild();

			static float AnimaTab = 0.f;
			static int LastCurrentTab = 0;
			if (LastCurrentTab > CurrentTab) { AnimaTab = -50.f; LastCurrentTab = CurrentTab; }
			else if (LastCurrentTab < CurrentTab) { AnimaTab = 50.f; LastCurrentTab = CurrentTab; }
			AnimaTab = ImLerp(AnimaTab, 0.f, 0.1f);

			static int CurrentSub0 = 0;
			static int CurrentSub1 = 0;
			static int CurrentSub2 = 0;
			static int CurrentSub3 = 0;
			static int CurrentSub4 = 0;
			static int CurrentSub5 = 0;
			static int CurrentSub6 = 0;
			static int CurrentSub7 = 0;

			ImGui::SetCursorPos(ImVec2(SideBarWidth, 0));
			ImGui::BeginChild(XorStr("TopBarArea"), ImVec2(Size.x - SideBarWidth, TopBarHeight), false, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
			{
				if (CurrentTab == 0) {
					ImGui::SetCursorPosY(10);
					{
						static std::string th0, th1, th2;
						th0 = std::string(ICON_FA_BULLSEYE " ") + Localization::Get(XorStr("Aim"));
						th1 = std::string(ICON_FA_USER_SECRET " ") + Localization::Get(XorStr("Silent"));
						th2 = std::string(ICON_FA_BOLT " ") + Localization::Get(XorStr("Trigger"));
						ImGui::TabHeader(XorStr("LegitBotHeader"), &CurrentSub0, { th0.c_str(), th1.c_str(), th2.c_str() }, CurrentTab);
					}
				}
				else if (CurrentTab == 1) {
					ImGui::SetCursorPosY(10);
					{
						static std::string th0, th1, th2;
						th0 = std::string(ICON_FA_USERS " ") + Localization::Get(XorStr("Players"));
						th1 = std::string(ICON_FA_CAR_SIDE " ") + Localization::Get(XorStr("Vehicle"));
						th2 = std::string(ICON_FA_PALETTE " ") + Localization::Get(XorStr("Colors"));
						ImGui::TabHeader(XorStr("VisualsHeader"), &CurrentSub1, { th0.c_str(), th1.c_str(), th2.c_str() }, CurrentTab);
					}
				}
				else if (CurrentTab == 2) {
					ImGui::SetCursorPosY(10);
					{
						static std::string th0, th1;
						th0 = std::string(ICON_FA_USER_GEAR " ") + Localization::Get(XorStr("Player"));
						th1 = std::string(ICON_FA_WAND_MAGIC_SPARKLES " ") + Localization::Get(XorStr("Trolls"));
						ImGui::TabHeader(XorStr("PlayerHeader"), &CurrentSub2, { th0.c_str(), th1.c_str() }, CurrentTab);
					}
				}
				else if (CurrentTab == 3) {
					ImGui::SetCursorPosY(10);
					{
						static std::string th0, th1;
						th0 = std::string(ICON_FA_TRUCK_FRONT " ") + Localization::Get(XorStr("Vehicle"));
						th1 = std::string(ICON_FA_WRENCH " ") + Localization::Get(XorStr("Handling"));
						ImGui::TabHeader(XorStr("VehicleHeader"), &CurrentSub3, { th0.c_str(), th1.c_str() }, CurrentTab);
					}
				}
				else if (CurrentTab == 4) {
					ImGui::SetCursorPosY(10);
					{
						static std::string th0, th1;
						th0 = std::string(ICON_FA_ADDRESS_BOOK " ") + Localization::Get(XorStr("Player"));
						th1 = std::string(ICON_FA_TRUCK_PICKUP " ") + Localization::Get(XorStr("Vehicle"));
						ImGui::TabHeader(XorStr("WorldHeader"), &CurrentSub4, { th0.c_str(), th1.c_str() }, CurrentTab);
					}
				}
				else if (CurrentTab == 5) {
					ImGui::SetCursorPosY(10);
					{
						static std::string th0, th1, th2;
						th0 = std::string(ICON_FA_SHIRT " ") + Localization::Get(XorStr("Roupas"));
						th1 = std::string(ICON_FA_FLOPPY_DISK " ") + Localization::Get(XorStr("Presets"));
						th2 = std::string(ICON_FA_LOCATION_DOT " ") + Localization::Get(XorStr("Save Points"));
						ImGui::TabHeader(XorStr("MiscTabHeader"), &CurrentSub5, { th0.c_str(), th1.c_str(), th2.c_str() }, CurrentTab);
					}
				}
				else if (CurrentTab == 6) {
					ImGui::SetCursorPosY(10);
					{
						static std::string th0, th1;
						th0 = std::string(ICON_FA_FOLDER_TREE " ") + Localization::Get(XorStr("Resources"));
						th1 = std::string(ICON_FA_GUN " ") + Localization::Get(XorStr("Weapons"));
						ImGui::TabHeader(XorStr("ResourceHeader"), &CurrentSub6, { th0.c_str(), th1.c_str() }, CurrentTab);
					}
				}
				else if (CurrentTab == 7) {
					ImGui::SetCursorPosY(10);
					{
						static std::string th0;
						th0 = std::string(ICON_FA_FLOPPY_DISK " ") + Localization::Get(XorStr("Config"));
						ImGui::TabHeader(XorStr("ConfigTabHeader"), &CurrentSub7, { th0.c_str() }, CurrentTab);
					}
				}
			}
			ImGui::EndChild();

			ImGui::SetCursorPos(ImVec2(SideBarWidth, TopBarHeight + AnimaTab));
			ImGui::BeginChild(Localization::Get(XorStr("MainChild")).c_str(), ImVec2(Size.x - SideBarWidth, Size.y - TopBarHeight), false, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground);
			{
				if (CurrentTab == 0)
				{
					if (CurrentSub0 == 0)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							{
								static std::string ch;
								ch = std::string(ICON_FA_BULLSEYE " ") + Localization::Get(XorStr("General"));
								ImGui::CustomChild(ch.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
							}
							{
								ImGui::Checkbox(Localization::Get(XorStr("Enabled")).c_str(), &g_Options.LegitBot.AimBot.Enabled);
								ImGui::Checkbox(Localization::Get(XorStr("Closest In Fov")).c_str(), &g_Options.LegitBot.AimBot.ClosestFov);
								ImGui::KeyBind(Localization::Get(XorStr("Hold Key")).c_str(), &g_Options.LegitBot.AimBot.KeyBind, &g_Options.LegitBot.AimBot.KeyBindState);
								ImGui::Checkbox(Localization::Get(XorStr("Target NPC")).c_str(), &g_Options.LegitBot.AimBot.TargetNPC);
								ImGui::Checkbox(Localization::Get(XorStr("Visible Check")).c_str(), &g_Options.LegitBot.AimBot.VisibleCheck);
								ImGui::Checkbox(Localization::Get(XorStr("Ignore Dead")).c_str(), &g_Options.LegitBot.AimBot.IgnoreDead);
								ImGui::Checkbox(Localization::Get(XorStr("Show Fov")).c_str(), &g_Options.Misc.Screen.ShowAimbotFov);
								ImGui::Combo(Localization::Get(XorStr("HitBox")).c_str(), &g_Options.LegitBot.AimBot.HitBox, Localization::Get(XorStr("HitBoxList")).c_str());
							}
							ImGui::EndCustomChild();

							ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
							ImGui::BeginGroup();
							{
								{
									static std::string sh;
									sh = std::string(ICON_FA_SLIDERS " ") + Localization::Get(XorStr("Settings"));
									ImGui::CustomChild(sh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
								}
								{
									ImGui::SliderInt(Localization::Get(XorStr("Fov")).c_str(), &g_Options.LegitBot.AimBot.FOV, 0, 1000, "%dpx");
									ImGui::SliderInt(Localization::Get(XorStr("Max Distance")).c_str(), &g_Options.LegitBot.AimBot.MaxDistance, 0, 600, "%dm");
									ImGui::SliderInt(Localization::Get(XorStr("Smooth X")).c_str(), &g_Options.LegitBot.AimBot.SmoothHorizontal, 0, 100, "%d%%");
									ImGui::SliderInt(Localization::Get(XorStr("Smooth Y")).c_str(), &g_Options.LegitBot.AimBot.SmoothVertical, 0, 100, "%d%%");
								}
								ImGui::EndCustomChild();
							}
							ImGui::EndGroup();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub0 == 1)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string sgh;
							sgh = std::string(ICON_FA_USER_SECRET " ") + Localization::Get(XorStr("General"));
							ImGui::CustomChild(sgh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
							{
								ImGui::Checkbox(Localization::Get(XorStr("Enabled")).c_str(), &g_Options.LegitBot.SilentAim.Enabled);
								ImGui::Checkbox(Localization::Get(XorStr("Closest In Fov")).c_str(), &g_Options.LegitBot.SilentAim.ClosestFov);
								ImGui::KeyBind(Localization::Get(XorStr("Hold Key")).c_str(), &g_Options.LegitBot.SilentAim.KeyBind, &g_Options.LegitBot.SilentAim.KeyBindState);
								ImGui::Checkbox(Localization::Get(XorStr("Shot NPC")).c_str(), &g_Options.LegitBot.SilentAim.ShotNPC);
								ImGui::Checkbox(Localization::Get(XorStr("Visible Check")).c_str(), &g_Options.LegitBot.SilentAim.VisibleCheck);
								ImGui::Checkbox(Localization::Get(XorStr("Ignore Dead")).c_str(), &g_Options.LegitBot.SilentAim.IgnoreDead);
								ImGui::Checkbox(Localization::Get(XorStr("Show Fov")).c_str(), &g_Options.Misc.Screen.ShowSilentAimFov);
								ImGui::Combo(Localization::Get(XorStr("HitBox")).c_str(), &g_Options.LegitBot.SilentAim.HitBox, Localization::Get(XorStr("HitBoxListSilent")).c_str());
							}
							ImGui::EndCustomChild();

							ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
							ImGui::BeginGroup();
							{
								static std::string ssh;
								ssh = std::string(ICON_FA_SLIDERS " ") + Localization::Get(XorStr("Settings"));
								ImGui::CustomChild(ssh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
								{
									ImGui::SliderInt(Localization::Get(XorStr("Fov")).c_str(), &g_Options.LegitBot.SilentAim.Fov, 0, 1000, "%dpx");
									ImGui::SliderInt(Localization::Get(XorStr("Max Distance")).c_str(), &g_Options.LegitBot.SilentAim.MaxDistance, 0, 600, "%dm");
									ImGui::SliderInt(Localization::Get(XorStr("Miss Chance")).c_str(), &g_Options.LegitBot.SilentAim.MissChance, 1, 100, "%d");
									ImGui::Checkbox(Localization::Get(XorStr("Magic Bullet")).c_str(), &g_Options.LegitBot.MagicBullet.Enabled);
								}
								ImGui::EndCustomChild();
							}
							ImGui::EndGroup();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub0 == 2)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string tgh;
							tgh = std::string(ICON_FA_BOLT " ") + Localization::Get(XorStr("General"));
							ImGui::CustomChild(tgh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
							{
								ImGui::Checkbox(Localization::Get(XorStr("Enabled")).c_str(), &g_Options.LegitBot.Trigger.Enabled);
								ImGui::KeyBind(Localization::Get(XorStr("Key")).c_str(), &g_Options.LegitBot.Trigger.KeyBind, &g_Options.LegitBot.Trigger.KeyBindState);
								ImGui::Checkbox(Localization::Get(XorStr("Shot NPC")).c_str(), &g_Options.LegitBot.Trigger.ShotNPC);
								ImGui::Checkbox(Localization::Get(XorStr("Visible Check")).c_str(), &g_Options.LegitBot.Trigger.VisibleCheck);
								ImGui::Checkbox(Localization::Get(XorStr("Ignore Dead")).c_str(), &g_Options.LegitBot.Trigger.IgnoreDead);
							}
							ImGui::EndCustomChild();

							ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
							ImGui::BeginGroup();
							{
								static std::string tsh;
								tsh = std::string(ICON_FA_SLIDERS " ") + Localization::Get(XorStr("Settings"));
								ImGui::CustomChild(tsh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
								{
									ImGui::Checkbox(Localization::Get(XorStr("Double Shot")).c_str(), &g_Options.Misc.Exploits.Weapon.DoubleShot);
									ImGui::SliderInt(Localization::Get(XorStr("Max Distance")).c_str(), &g_Options.LegitBot.Trigger.MaxDistance, 0, 600, "%dm");
									ImGui::SliderInt(Localization::Get(XorStr("Reaction Time")).c_str(), &g_Options.LegitBot.Trigger.ReactionTime, 0, 300, "%dms");
								}
								ImGui::EndCustomChild();
							}
							ImGui::EndGroup();
						}
						ImGui::EndGroup();
					}
				}
				else if (CurrentTab == 1)
				{
					if (CurrentSub1 == 0)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string pgh;
							pgh = std::string(ICON_FA_USERS " ") + Localization::Get(XorStr("Players"));
							ImGui::CustomChild(pgh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							{
								ImGui::Checkbox(Localization::Get(XorStr("Enabled")).c_str(), &g_Options.Visuals.ESP.Players.Enabled);
								ImGui::Checkbox(Localization::Get(XorStr("Show Local Player")).c_str(), &g_Options.Visuals.ESP.Players.ShowLocalPlayer);
								ImGui::Checkbox(Localization::Get(XorStr("Show NPCs")).c_str(), &g_Options.Visuals.ESP.Players.ShowNPCs);
								ImGui::Checkbox(Localization::Get(XorStr("Distance")).c_str(), &g_Options.Visuals.ESP.Players.Distance);
								ImGui::Checkbox(Localization::Get(XorStr("Name")).c_str(), &g_Options.Visuals.ESP.Players.Name);
								ImGui::Checkbox(Localization::Get(XorStr("Visible Only")).c_str(), &g_Options.Visuals.ESP.Players.VisibleOnly);
								ImGui::Checkbox(Localization::Get(XorStr("Exclude Dead")).c_str(), &g_Options.Visuals.ESP.Players.ExcludeDeads);
								ImGui::Checkbox(Localization::Get(XorStr("Admin ESP (Only Invis)")).c_str(), &g_Options.Visuals.ESP.Players.AdminESP);
								ImGui::Checkbox(Localization::Get(XorStr("Show Bind List")).c_str(), &g_Options.General.BindList);
								ImGui::Checkbox(Localization::Get(XorStr("Show Admin List")).c_str(), &g_Options.General.AdminList);
								ImGui::SliderInt(Localization::Get(XorStr("Max Dist")).c_str(), &g_Options.Visuals.ESP.Players.RenderDistance, 0, 1000, "%dm");
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();

						ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
						ImGui::BeginGroup();
						{
							static std::string peh;
							peh = std::string(ICON_FA_LIST " ") + Localization::Get(XorStr("Visual Elements"));
							ImGui::CustomChild(peh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 200));
							{
								ImGui::Checkbox(Localization::Get(XorStr("Box")).c_str(), &g_Options.Visuals.ESP.Players.Box);
								ImGui::Checkbox(Localization::Get(XorStr("Skeleton")).c_str(), &g_Options.Visuals.ESP.Players.Skeleton);
								ImGui::Checkbox(Localization::Get(XorStr("Head Point")).c_str(), &g_Options.Visuals.ESP.Players.HeadPoint);
								ImGui::Checkbox(Localization::Get(XorStr("Health Bar")).c_str(), &g_Options.Visuals.ESP.Players.HealthBar);
								ImGui::Checkbox(Localization::Get(XorStr("Armor Bar")).c_str(), &g_Options.Visuals.ESP.Players.ArmorBar);
								ImGui::Checkbox(Localization::Get(XorStr("Weapon")).c_str(), &g_Options.Visuals.ESP.Players.WeaponName);
								ImGui::Checkbox(Localization::Get(XorStr("Distance")).c_str(), &g_Options.Visuals.ESP.Players.Distance);
								ImGui::Checkbox(Localization::Get(XorStr("Snaplines")).c_str(), &g_Options.Visuals.ESP.Players.SnapLines);
							}
							ImGui::EndCustomChild();

							ImGui::Spacing();

							static std::string psh;
							psh = std::string(ICON_FA_CIRCLE_INFO " ") + Localization::Get(XorStr("Radar & Info"));
							ImGui::CustomChild(psh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 200));
							{
								ImGui::Checkbox(Localization::Get(XorStr("Radar ESP")).c_str(), &g_Options.Visuals.ESP.Players.Radar.Enabled);
								ImGui::Checkbox(Localization::Get(XorStr("Radar Players")).c_str(), &g_Options.Visuals.ESP.Players.Radar.ShowPlayers);
								ImGui::Checkbox(Localization::Get(XorStr("Radar NPCs")).c_str(), &g_Options.Visuals.ESP.Players.Radar.ShowNPCs);
								ImGui::Checkbox(Localization::Get(XorStr("Radar Vehicles")).c_str(), &g_Options.Visuals.ESP.Players.Radar.ShowVehicles);
								ImGui::Checkbox(Localization::Get(XorStr("Radar Names")).c_str(), &g_Options.Visuals.ESP.Players.Radar.ShowNames);
								ImGui::Checkbox(Localization::Get(XorStr("Circle Style")).c_str(), &g_Options.Visuals.ESP.Players.Radar.CircleStyle);
								ImGui::Checkbox(Localization::Get(XorStr("Show Waves")).c_str(), &g_Options.Visuals.ESP.Players.Radar.ShowWaves);
								ImGui::Checkbox(Localization::Get(XorStr("Animate Waves")).c_str(), &g_Options.Visuals.ESP.Players.Radar.AnimateWaves);
								ImGui::SliderInt(Localization::Get(XorStr("Radar Size")).c_str(), &g_Options.Visuals.ESP.Players.Radar.Size, 100, 400);
								ImGui::SliderInt(Localization::Get(XorStr("Radar Range")).c_str(), &g_Options.Visuals.ESP.Players.Radar.Range, 50, 500);
								ImGui::TextColored(ImColor(Custom::Style.Accent[0], Custom::Style.Accent[1], Custom::Style.Accent[2], 1.0f), Localization::Get(XorStr("Aura 3D Radar")).c_str());
								ImGui::Checkbox(Localization::Get(XorStr("Aura Enabled")).c_str(), &g_Options.Visuals.ESP.Players.Aura.Enabled);
								ImGui::Combo(Localization::Get(XorStr("Aura Hitbox")).c_str(), &g_Options.Visuals.ESP.Players.Aura.Hitbox, Localization::Get(XorStr("AuraHitboxList")).c_str());
								ImGui::SliderFloat(Localization::Get(XorStr("Aura Radius")).c_str(), &g_Options.Visuals.ESP.Players.Aura.Radius, 10.0f, 500.0f, "%.0fm");
								ImGui::SliderFloat(Localization::Get(XorStr("Aura Size")).c_str(), &g_Options.Visuals.ESP.Players.Aura.RingSize, 0.1f, 0.8f, "%.1fm");
								ImGui::SliderFloat(Localization::Get(XorStr("Arrow Size")).c_str(), &g_Options.Visuals.ESP.Players.Aura.ArrowSize, 0.05f, 0.10f, "%.2f");
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub1 == 1)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string vgh;
							vgh = std::string(ICON_FA_CAR_SIDE " ") + Localization::Get(XorStr("Vehicle"));
							ImGui::CustomChild(vgh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
							{
								ImGui::Checkbox(Localization::Get(XorStr("Enabled")).c_str(), &g_Options.Visuals.ESP.Vehicles.Enabled);
								ImGui::Checkbox(Localization::Get(XorStr("Ignore Occupied")).c_str(), &g_Options.Visuals.ESP.Vehicles.IgnoreOccupiedVehicles);
								ImGui::Checkbox(Localization::Get(XorStr("Box")).c_str(), &g_Options.Visuals.ESP.Vehicles.Box);
								ImGui::Checkbox(Localization::Get(XorStr("Health Bar")).c_str(), &g_Options.Visuals.ESP.Vehicles.HealthBar);
								ImGui::Checkbox(Localization::Get(XorStr("Snaplines")).c_str(), &g_Options.Visuals.ESP.Vehicles.SnapLines);
								ImGui::Checkbox(Localization::Get(XorStr("Marker")).c_str(), &g_Options.Visuals.ESP.Vehicles.Marker);
								ImGui::Checkbox(Localization::Get(XorStr("Name")).c_str(), &g_Options.Visuals.ESP.Vehicles.Model);
								ImGui::Checkbox(Localization::Get(XorStr("Distance")).c_str(), &g_Options.Visuals.ESP.Vehicles.Distance);
								ImGui::SliderInt(Localization::Get(XorStr("Max Dist")).c_str(), &g_Options.Visuals.ESP.Vehicles.RenderDistance, 0, 1000, "%dm");
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();

						ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));

						ImGui::BeginGroup();
						{
							static std::string veh_esp_h;
							veh_esp_h = std::string(ICON_FA_CAR_SIDE " ") + Localization::Get(XorStr("ESP Vehicle Interaction"));
							ImGui::CustomChild(veh_esp_h.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 200));
							{
								ImGui::Checkbox(Localization::Get(XorStr("Look to Unlock")).c_str(), &g_Options.Misc.Exploits.Vehicle.LookToUnlock);
								ImGui::Checkbox(Localization::Get(XorStr("Pull Vehicle (M)")).c_str(), &g_Options.Misc.Exploits.Vehicle.PullVehicle);
								ImGui::Checkbox(Localization::Get(XorStr("Show Lock/Unlock Overlay")).c_str(), &g_Options.Misc.Exploits.Vehicle.ShowLockUnlock);
								ImGui::Checkbox(Localization::Get(XorStr("Box 3D")).c_str(), &g_Options.Visuals.ESP.Vehicles.Box3D);
								ImGui::Checkbox(Localization::Get(XorStr("Vehicle Interaction Wheel")).c_str(), &g_Options.Misc.Exploits.Vehicle.VehicleInteractionWheel);
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub1 == 2)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string pcoh;
							pcoh = std::string(ICON_FA_USER " ") + Localization::Get(XorStr("Player Colors"));
							ImGui::CustomChild(pcoh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 280));
							{
								ImGui::PushFont(Framework::Assets::InterBold12);
								static ImGuiColorEditFlags colorFlags = ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaBar;

								if (ImGui::ColorEdit4(jmXorStr("##SkeletonColor"), g_Options.Visuals.ESP.Players.SkeletonColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Skeleton Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##BoxColor"), g_Options.Visuals.ESP.Players.BoxColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Box Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##TextColor"), g_Options.Visuals.ESP.Players.TextColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Text Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##HealthBarColor"), g_Options.Visuals.ESP.Players.HealthBarColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Health Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##ArmorColor"), g_Options.Visuals.ESP.Players.ArmorColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Armor Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##SnapLinesColor"), g_Options.Visuals.ESP.Players.SnapLinesColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Snaplines Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##InvColor"), g_Options.Visuals.ESP.Players.InvisibleColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Invisible Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##FrndColor"), g_Options.Visuals.ESP.Players.FriendColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Friend Color")).c_str());
								ImGui::PopFont();
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();

						ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
						ImGui::BeginGroup();
						{
							static std::string rch;
							rch = std::string(ICON_FA_CIRCLE_INFO " ") + Localization::Get(XorStr("Radar & Aura Colors"));
							ImGui::CustomChild(rch.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 160));
							{
								ImGui::PushFont(Framework::Assets::InterBold12);
								static ImGuiColorEditFlags colorFlags = ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaBar;

								if (ImGui::ColorEdit4(jmXorStr("##AuraColor"), g_Options.Visuals.ESP.Players.Aura.Color, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Aura Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##RadarEnemyColor"), g_Options.Visuals.ESP.Players.Radar.EnemyColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Enemy Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##RadarFriendColor"), g_Options.Visuals.ESP.Players.Radar.FriendColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Friend Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##RadarVehicleColor"), g_Options.Visuals.ESP.Players.Radar.VehicleColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Vehicle Color")).c_str());
								ImGui::PopFont();
							}
							ImGui::EndCustomChild();

							ImGui::Spacing();

							static std::string vch;
							vch = std::string(ICON_FA_CAR_SIDE " ") + Localization::Get(XorStr("Vehicle Colors"));
							ImGui::CustomChild(vch.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 160));
							{
								ImGui::PushFont(Framework::Assets::InterBold12);
								static ImGuiColorEditFlags colorFlags = ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaBar;

								if (ImGui::ColorEdit4(jmXorStr("##VehMarkerColor"), g_Options.Visuals.ESP.Vehicles.MarkerColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Marker Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##VehTextColor"), g_Options.Visuals.ESP.Vehicles.TextColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Text Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##VehBoxColor"), g_Options.Visuals.ESP.Vehicles.BoxColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Box Color")).c_str());

								if (ImGui::ColorEdit4(jmXorStr("##VehSnaplinesColor"), g_Options.Visuals.ESP.Vehicles.SnapLinesColor, colorFlags)) {}
								ImGui::SameLine(); ImGui::Text(Localization::Get(XorStr("Snaplines Color")).c_str());
								ImGui::PopFont();
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
				}
				else if (CurrentTab == 2)
				{
					if (CurrentSub2 == 0)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string lp;
							lp = std::string(ICON_FA_USER " ") + Localization::Get(XorStr("Player"));
							ImGui::CustomChild(lp.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							{
								auto LocalPed = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
								if (LocalPed)
								{
									float curHealth = LocalPed->GetHealth();
									if (ImGui::SliderFloat(Localization::Get(XorStr("Health")).c_str(), &curHealth, 0.f, LocalPed->GetMaxHealth(), "%.0f"))
									{
										LocalPed->SetHealth(curHealth);
									}
									float curArmor = LocalPed->GetArmor();
									if (ImGui::SliderFloat(Localization::Get(XorStr("Armor")).c_str(), &curArmor, 0.f, 100.f, "%.0f"))
									{
										LocalPed->SetArmor(curArmor);
									}
								}
								ImGui::Checkbox(Localization::Get(XorStr("God Mode")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.Invencible);
								ImGui::Checkbox(Localization::Get(XorStr("Semi God Mode")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.SemiGodmode);
								ImGui::Checkbox(Localization::Get(XorStr("Absorption")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.Absorption);
								if (g_Options.Misc.Exploits.LocalPlayer.Absorption)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("Abs. Percent")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.AbsorptionAmount, 0.f, 100.f, "%.0f%%");
								}
								ImGui::Checkbox(Localization::Get(XorStr("Anti-Aim")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.Antiaim);
								ImGui::Checkbox(Localization::Get(XorStr("NoClip")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.Noclip);
								ImGui::Checkbox(Localization::Get(XorStr("No Collision")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.RemoveCollisions);
								ImGui::Checkbox(Localization::Get(XorStr("Speed Hack")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.SpeedHack);
								if (g_Options.Misc.Exploits.LocalPlayer.SpeedHack)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("Run Speed")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.ModifySpeed, 1.f, 2.5f, "%.1f");
								}
								ImGui::Checkbox(Localization::Get(XorStr("Swim Speed")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.ModifySwimSpeed);
								if (g_Options.Misc.Exploits.LocalPlayer.ModifySwimSpeed)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("SW Speed")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.SwimSpeed, 0.1f, 10.0f, "%.1f");
								}
								ImGui::Checkbox(Localization::Get(XorStr("Infinite Roll")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.InfiniteCombatRoll);
								ImGui::Checkbox(Localization::Get(XorStr("Infinite Stamina")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.InfiniteStamina);
  
  							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();

						ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));

						ImGui::BeginGroup();
						{
							static std::string lf;
							lf = std::string(ICON_FA_LIST " ") + Localization::Get(XorStr("Features"));
							ImGui::CustomChild(lf.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							{
								ImGui::SliderFloat(Localization::Get(XorStr("NC Speed")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.NoClipSpeed, 0.f, 300.0f, "%.1f");
								ImGui::KeyBind(Localization::Get(XorStr("NoClip Key")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.NoclipKey, &g_Options.Misc.Exploits.LocalPlayer.NoclipKeyState);
								static int GodModeKeyState = 0;
								ImGui::KeyBind(Localization::Get(XorStr("God Key")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.InvencibleBind, &GodModeKeyState);
								const char* noclipModifiers[] = { Localization::Get(XorStr("None")).c_str(), Localization::Get(XorStr("Solo Session")).c_str() };
								g_Options.Misc.Exploits.LocalPlayer.NoclipModifier = ImClamp(g_Options.Misc.Exploits.LocalPlayer.NoclipModifier, 0, (int)IM_ARRAYSIZE(noclipModifiers) - 1);
								ImGui::Combo(Localization::Get(XorStr("Modifier")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.NoclipModifier, noclipModifiers, IM_ARRAYSIZE(noclipModifiers));
								if (ImGui::Checkbox(Localization::Get(XorStr("Solo Session")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.SoloSession))
								{
									Cheat::Exploits::SetSoloSession(g_Options.Misc.Exploits.LocalPlayer.SoloSession);
								}
								ImGui::Checkbox(Localization::Get(XorStr("No Ragdoll")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.NoRagdoll);
								ImGui::Checkbox(Localization::Get(XorStr("Invisible")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.Invisible);
								ImGui::Checkbox(Localization::Get(XorStr("Super Jump")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.SuperJump);
								ImGui::Checkbox(Localization::Get(XorStr("Beast Jump")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.BeastJump);
								ImGui::Checkbox(Localization::Get(XorStr("Explosive Melee")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.BoomFist);
								ImGui::Checkbox(Localization::Get(XorStr("Fire Ammo")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.FireAmmo);
								ImGui::Checkbox(Localization::Get(XorStr("Explosive Ammo")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.ExplosiveAmmo);

							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub2 == 1)
					{
						float windowWidth = ImGui::GetWindowSize().x;
						float columnWidth = (windowWidth / 2) - 25;

						ImGui::SetCursorPos(ImVec2(20, 20));

						ImGui::BeginGroup();
						{
							static std::string efh;
							efh = std::string(ICON_FA_LIST " ") + Localization::Get(XorStr("Exploits Features"));
							ImGui::CustomChild(efh.c_str(), ImVec2(columnWidth, 396));
							{
								auto LocalPed = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
								auto WeaponManager = LocalPed ? LocalPed->GetWeaponManager() : nullptr;
								auto WeaponInfo = WeaponManager ? WeaponManager->GetWeaponInfo() : nullptr;

								ImGui::Checkbox(Localization::Get(XorStr("Double Shot")).c_str(), &g_Options.Misc.Exploits.Weapon.DoubleShot);
								ImGui::Checkbox(Localization::Get(XorStr("No Reload")).c_str(), &g_Options.Misc.Exploits.Weapon.NoReload);
								ImGui::Checkbox(Localization::Get(XorStr("Infinite Ammo")).c_str(), &g_Options.Misc.Exploits.Weapon.InfiniteAmmo);
								ImGui::Checkbox(Localization::Get(XorStr("No Recoil")).c_str(), &g_Options.Misc.Exploits.Weapon.RemoveRecoil);
								ImGui::Checkbox(Localization::Get(XorStr("No Spread")).c_str(), &g_Options.Misc.Exploits.Weapon.RemoveSpread);
								ImGui::Checkbox(Localization::Get(XorStr("Weapon Size")).c_str(), &g_Options.Misc.Exploits.Weapon.EnableWeaponSize);
								if (g_Options.Misc.Exploits.Weapon.EnableWeaponSize)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("Size Multiplier")).c_str(), &g_Options.Misc.Exploits.Weapon.WeaponSize, 0.1f, 30.0f, "%.1f");
								}

								ImGui::Checkbox(Localization::Get(XorStr("Damage Boost")).c_str(), &g_Options.Misc.Exploits.Weapon.DamageBoost);
								if (g_Options.Misc.Exploits.Weapon.DamageBoost)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("Multiplier")).c_str(), &g_Options.Misc.Exploits.Weapon.DamageBoostAmount, 1.0f, 100.0f, "%.1f");
								}

								ImGui::Checkbox(Localization::Get(XorStr("Safe Damage Boost")).c_str(), &g_Options.Misc.Exploits.Weapon.SafeDamageBoost);
								if (g_Options.Misc.Exploits.Weapon.SafeDamageBoost)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("S Multiplier")).c_str(), &g_Options.Misc.Exploits.Weapon.SafeDamageBoostAmount, 1.0f, 100.0f, "%.1f");
								}

								ImGui::Checkbox(Localization::Get(XorStr("Range")).c_str(), &g_Options.Misc.Exploits.Weapon.EnableRange);
								if (g_Options.Misc.Exploits.Weapon.EnableRange)
								{
									ImGui::PushID(XorStr("RangeSlider"));
									ImGui::SliderFloat(Localization::Get(XorStr("Range")).c_str(), &g_Options.Misc.Exploits.Weapon.Range, 0.0f, 5000.0f, "%.0fm");
									ImGui::PopID();
								}

								ImGui::Checkbox(Localization::Get(XorStr("Bullet Speed")).c_str(), &g_Options.Misc.Exploits.Weapon.EnableBulletSpeed);
								if (g_Options.Misc.Exploits.Weapon.EnableBulletSpeed)
								{
									ImGui::PushID(XorStr("BulletSpeedSlider"));
									ImGui::SliderFloat(Localization::Get(XorStr("Bullet Speed")).c_str(), &g_Options.Misc.Exploits.Weapon.BulletSpeed, 0.0f, 2000.0f, "%.0f");
									ImGui::PopID();
								}


								ImGui::Checkbox(Localization::Get(XorStr("Weapon FOV")).c_str(), &g_Options.Misc.Exploits.Weapon.EnableWeaponFov);
								if (g_Options.Misc.Exploits.Weapon.EnableWeaponFov)
								{
									ImGui::PushID(XorStr("WeaponFovSlider"));
									ImGui::SliderFloat(Localization::Get(XorStr("Weapon FOV")).c_str(), &g_Options.Misc.Exploits.Weapon.WeaponFov, 0.0f, 140.0f, "%.1f");
									ImGui::PopID();
								}
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();

						ImGui::SameLine(columnWidth + 35);

						ImGui::BeginGroup();
						{
							static std::string tph;
							tph = std::string(ICON_FA_LOCATION_DOT " ") + Localization::Get(XorStr("Teleport Points"));
							ImGui::CustomChild(tph.c_str(), ImVec2(columnWidth, 180));
							{
								static int SelectedPlace = 0;
								ImGui::Combo(Localization::Get(XorStr("Location")).c_str(), &SelectedPlace, Localization::Get(XorStr("LocationList")).c_str());

								if (ImGui::Button(Localization::Get(XorStr("Teleport To Location")).c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 25)))
								{
									Cheat::g_Fivem.TeleportToObject((uintptr_t)Cheat::g_Fivem.GetLocalPlayerInfo().Ped,
										Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetNavigation(),
										Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetModelInfo(),
										MarkerList.at(SelectedPlace).Position,
										MarkerList.at(SelectedPlace).Position,
										true);
								}

								if (ImGui::Button(Localization::Get(XorStr("Teleport To Waypoint")).c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 25)))
								{
									Cheat::Exploits::TeleportToWaypoint();
								}
								ImGui::KeyBind(Localization::Get(XorStr("TpWay Bind")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.TpWayKey, &g_Options.Misc.Exploits.LocalPlayer.TpWayKeyState);

								ImGui::Separator();

								ImGui::Checkbox(Localization::Get(XorStr("Enable Peek Assist")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.PeekAssistEnabled);
								ImGui::KeyBind(Localization::Get(XorStr("Save Peek Key")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.SavePeekPositionKey, &g_Options.Misc.Exploits.LocalPlayer.SavePeekPositionKeyState);
								ImGui::KeyBind(Localization::Get(XorStr("Teleport Peek Key")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.TeleportToPeekPositionKey, &g_Options.Misc.Exploits.LocalPlayer.TeleportToPeekPositionKeyState);
							}
							ImGui::EndCustomChild();

							ImGui::Spacing();

							static std::string ooh;
							ooh = std::string(ICON_FA_GEAR " ") + Localization::Get(XorStr("Other Options"));
							ImGui::CustomChild(ooh.c_str(), ImVec2(columnWidth, 195));
							{

								ImGui::Checkbox(Localization::Get(XorStr("Enable Wheel")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.PlayerInteractionWheel.Enabled);

								if (ImGui::Checkbox(Localization::Get(XorStr("Unlock Wheel")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.ForceWeaponWheel))
								{
									Cheat::g_Fivem.ForceWeaponWheel(g_Options.Misc.Exploits.LocalPlayer.ForceWeaponWheel);
								}
								ImGui::Checkbox(Localization::Get(XorStr("Unlock All")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.PreventAnimations);
								ImGui::Checkbox(Localization::Get(XorStr("Run In Handcuffs")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.CorrerAlgemado);
								ImGui::Checkbox(Localization::Get(XorStr("Enable Freecam")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.Freecam);

								if (g_Options.Misc.Exploits.LocalPlayer.Freecam)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("Freecam Speed")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.FreecamSpeed, 0.1f, 10.0f, "%.1f");
								}
								ImGui::Checkbox(Localization::Get(XorStr("Change FOV")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.OverrideFov);

								if (g_Options.Misc.Exploits.LocalPlayer.OverrideFov)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("FOV Value")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.FovValue, 10.0f, 150.0f, "%.1f");
								}
								static int h = 12, m = 0, s = 0;
								if (ImGui::Checkbox(Localization::Get(XorStr("Freeze Time System")).c_str(), &g_Options.Misc.Exploits.World.FreezeTime))
								{
									Cheat::Exploits::SetFreezeTimePatch(g_Options.Misc.Exploits.World.FreezeTime);
								}

								if (g_Options.Misc.Exploits.World.FreezeTime)
								{
									ImGui::SetNextItemWidth(70.f);
									ImGui::InputInt(Localization::Get(XorStr("Hours")).c_str(), &h, 0, 0);

									ImGui::SameLine();

									ImGui::SetNextItemWidth(70.f);
									ImGui::InputInt(Localization::Get(XorStr("Minutes")).c_str(), &m, 0, 0);

									if (ImGui::Button(Localization::Get(XorStr("Apply Time & Freeze")).c_str(), ImVec2(170, 0)))
									{
										Cheat::Exploits::ApplyTimeAndFreeze(h, m, s);
									}
								}
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
				}
				else if (CurrentTab == 3)
				{
					if (CurrentSub3 == 0)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string vch;
							vch = std::string(ICON_FA_CAR_SIDE " ") + Localization::Get(XorStr("Vehicle"));
							ImGui::CustomChild(vch.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 360));
							{
								if (ImGui::Button(Localization::Get(XorStr("Engine Fix")).c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									auto pVehicle = Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetLastVehicle();
									if (pVehicle) pVehicle->SetEngineHealth(1000.0f);
								}
								if (ImGui::Button(Localization::Get(XorStr("Petrol Tank Fix")).c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									auto pVehicle = Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetLastVehicle();
									if (pVehicle) pVehicle->SetPetrolTankHealth(1000.0f);
								}
								if (ImGui::Button(Localization::Get(XorStr("Oil Tank Fix")).c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									auto pVehicle = Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetLastVehicle();
									if (pVehicle) pVehicle->SetOilTankHealth(1000.0f);
								}
								ImGui::Checkbox(Localization::Get(XorStr("Jumping Car")).c_str(), &g_Options.Misc.Exploits.Vehicle.JumpingCar);
								ImGui::Checkbox(Localization::Get(XorStr("Rocket Boost")).c_str(), &g_Options.Misc.Exploits.Vehicle.RocketBoost);
								ImGui::Checkbox(Localization::Get(XorStr("Ramp")).c_str(), &g_Options.Misc.Exploits.Vehicle.Ramp);
								ImGui::Checkbox(Localization::Get(XorStr("Parachute")).c_str(), &g_Options.Misc.Exploits.Vehicle.Parachute);
								ImGui::Checkbox(Localization::Get(XorStr("Seatbelt")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.SeatBelt);
								ImGui::Checkbox(Localization::Get(XorStr("Steal Car")).c_str(), &g_Options.Misc.Exploits.LocalPlayer.StealVehicle);
								ImGui::Checkbox(Localization::Get(XorStr("Unlock Car (F)")).c_str(), &g_Options.Misc.Exploits.Vehicle.UnlockCar);
								ImGui::Checkbox(Localization::Get(XorStr("Never Explode")).c_str(), &g_Options.Misc.Exploits.Vehicle.NeverExplode);
								ImGui::Checkbox(XorStr("Super Handling"), &g_Options.Misc.Exploits.Vehicle.ModifyGravity);
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();

						ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));

						ImGui::BeginGroup();
						{
							static std::string hdh;
							hdh = std::string(ICON_FA_GAUGE_HIGH " ") + Localization::Get(XorStr("Handling"));
							ImGui::CustomChild(hdh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 340));
							{
								if (ImGui::Button(Localization::Get(XorStr("Fix Vehicle")).c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 25)))
								{
									auto pVehicle = Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetLastVehicle();
									if (pVehicle)
									{
										pVehicle->FixVehicle();
									}
								}
								static bool isExplodeActive = false;

								if (ImGui::Checkbox(Localization::Get(XorStr("Explode on Impact")).c_str(), &isExplodeActive))
								{
									Cheat::Exploits::SetExplodeOnImpact(isExplodeActive);
								}
								ImGui::Checkbox(Localization::Get(XorStr("Vehicle God Mode")).c_str(), &g_Options.Misc.Exploits.Vehicle.GodMode);
								ImGui::Checkbox(Localization::Get(XorStr("Magnet Vehicle")).c_str(), &g_Options.Misc.Exploits.Vehicle.MagnetVehicle);
								ImGui::Checkbox(Localization::Get(XorStr("Modify Acceleration")).c_str(), &g_Options.Misc.Exploits.Vehicle.ModifyAcceleration);
								if (g_Options.Misc.Exploits.Vehicle.ModifyAcceleration)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("Power")).c_str(), &g_Options.Misc.Exploits.Vehicle.AccelerationValue, 0.f, 50.f, "%.1f");
								}
								ImGui::Checkbox(Localization::Get(XorStr("Modify Traction")).c_str(), &g_Options.Misc.Exploits.Vehicle.ModifyMinTraction);
								if (g_Options.Misc.Exploits.Vehicle.ModifyMinTraction)
								{
									ImGui::SliderFloat(Localization::Get(XorStr("Grip Value")).c_str(), &g_Options.Misc.Exploits.Vehicle.MinTractionValue, 0.f, 50.f, "%.1f");
								}
								static float colPrimary[3] = { 1.0f, 1.0f, 1.0f };
								static float colSecondary[3] = { 1.0f, 1.0f, 1.0f };
								static float colPearlescent[3] = { 1.0f, 1.0f, 1.0f };
								static float colWheels[3] = { 1.0f, 1.0f, 1.0f };
								static float colInterior[3] = { 1.0f, 1.0f, 1.0f };
								static float colDashboard[3] = { 1.0f, 1.0f, 1.0f };

								auto pVehicle = Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetLastVehicle();

								if (pVehicle)
								{
									if (ImGui::ColorEdit3(Localization::Get(XorStr("Primary Color")).c_str(), colPrimary))
									{
										int r = static_cast<int>(colPrimary[0] * 255.0f);
										int g = static_cast<int>(colPrimary[1] * 255.0f);
										int b = static_cast<int>(colPrimary[2] * 255.0f);
										Cheat::g_Fivem.SetVehicleCustomPrimaryColour((uintptr_t)pVehicle, r, g, b);
									}

									if (ImGui::ColorEdit3(Localization::Get(XorStr("Secondary Color")).c_str(), colSecondary))
									{
										int r = static_cast<int>(colSecondary[0] * 255.0f);
										int g = static_cast<int>(colSecondary[1] * 255.0f);
										int b = static_cast<int>(colSecondary[2] * 255.0f);
										Cheat::g_Fivem.SetVehicleCustomSecondaryColour((uintptr_t)pVehicle, r, g, b);
									}

									if (ImGui::ColorEdit3(Localization::Get(XorStr("Wheels Color")).c_str(), colWheels))
									{
										int r = static_cast<int>(colWheels[0] * 255.0f);
										int g = static_cast<int>(colWheels[1] * 255.0f);
										int b = static_cast<int>(colWheels[2] * 255.0f);
										Cheat::g_Fivem.SetVehicleCustomWheelColour((uintptr_t)pVehicle, r, g, b);
									}

									ImGui::Separator();

									if (ImGui::ColorEdit3(Localization::Get(XorStr("Interior Color")).c_str(), colInterior))
									{
										int r = static_cast<int>(colInterior[0] * 255.0f);
										int g = static_cast<int>(colInterior[1] * 255.0f);
										int b = static_cast<int>(colInterior[2] * 255.0f);
										Cheat::g_Fivem.SetVehicleCustomInteriorColour((uintptr_t)pVehicle, r, g, b);
									}
								}
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub3 == 1)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));

						auto localPed = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
						Cheat::CVehicle* pVehicle = localPed ? localPed->GetLastVehicle() : nullptr;

						uint64_t pHandlingPtr = pVehicle ? pVehicle->GetHandlingData() : 0;

						static uint64_t lastHandlingPtr = 0;
						static Cheat::CHandlingData handling = {};

						if (pHandlingPtr && pHandlingPtr != lastHandlingPtr)
						{
							handling = Framework::Memory::ReadMemory<Cheat::CHandlingData>(pHandlingPtr);
							lastHandlingPtr = pHandlingPtr;
						}

						bool hasHandling = pHandlingPtr != 0;
						if (!hasHandling)
							ImGui::BeginDisabled(true);

						ImGui::BeginGroup();
						{
							static std::string engTitle = std::string(ICON_FA_WRENCH " ") + Localization::Get(XorStr("Physics & Engine"));
							ImGui::CustomChild(engTitle.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							{
								ImGui::TextColored(ImVec4(0.5f, 0.5f, 1.0f, 1.0f), Localization::Get(XorStr("Mass & Aerodynamics")).c_str());
								if (ImGui::SliderFloat(Localization::Get(XorStr("Mass")).c_str(), &handling.m_mass, 100.f, 10000.f, "%.1f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_mass), handling.m_mass);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Drag Coeff")).c_str(), &handling.m_initial_drag_coeff, 0.f, 100.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_initial_drag_coeff), handling.m_initial_drag_coeff);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Downforce")).c_str(), &handling.m_downforce_multiplier, 0.f, 100.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_downforce_multiplier), handling.m_downforce_multiplier);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Buoyancy")).c_str(), &handling.m_buoyancy, 0.f, 100.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_buoyancy), handling.m_buoyancy);

								ImGui::Separator();
								ImGui::TextColored(ImVec4(0.5f, 0.5f, 1.0f, 1.0f), Localization::Get(XorStr("Engine & Transmission")).c_str());
								if (ImGui::SliderFloat(Localization::Get(XorStr("Acceleration")).c_str(), &handling.m_acceleration, 0.f, 10.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_acceleration), handling.m_acceleration);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Initial Drive Force")).c_str(), &handling.m_initial_drive_force, 0.f, 10.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_initial_drive_force), handling.m_initial_drive_force);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Drive Inertia")).c_str(), &handling.m_drive_inertia, 0.f, 10.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_drive_inertia), handling.m_drive_inertia);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Max Flat Velocity")).c_str(), &handling.m_drive_max_flat_velocity, 0.f, 500.f, "%.1f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_drive_max_flat_velocity), handling.m_drive_max_flat_velocity);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Drive Bias Front")).c_str(), &handling.m_drive_bias_front, 0.f, 1.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_drive_bias_front), handling.m_drive_bias_front);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Drive Bias Rear")).c_str(), &handling.m_drive_bias_rear, 0.f, 1.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_drive_bias_rear), handling.m_drive_bias_rear);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Upshift")).c_str(), &handling.m_upshift, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_upshift), handling.m_upshift);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Downshift")).c_str(), &handling.m_downshift, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_downshift), handling.m_downshift);

								int gears = handling.m_initial_drive_gears;
								if (ImGui::SliderInt(Localization::Get(XorStr("Drive Gears")).c_str(), &gears, 1, 10))
								{
									handling.m_initial_drive_gears = static_cast<uint8_t>(gears);
									if (hasHandling)
										Framework::Memory::WriteMemory<uint8_t>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_initial_drive_gears), handling.m_initial_drive_gears);
								}

								ImGui::Separator();
								ImGui::TextColored(ImVec4(0.5f, 0.5f, 1.0f, 1.0f), Localization::Get(XorStr("Brakes & Steering")).c_str());
								if (ImGui::SliderFloat(Localization::Get(XorStr("Brake Force")).c_str(), &handling.m_brake_force, 0.f, 10.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_brake_force), handling.m_brake_force);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Handbrake Force")).c_str(), &handling.m_handbrake_force, 0.f, 10.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_handbrake_force), handling.m_handbrake_force);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Brake Bias Front")).c_str(), &handling.m_brake_bias_front, 0.f, 1.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_brake_bias_front), handling.m_brake_bias_front);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Steering Lock")).c_str(), &handling.m_steering_lock, 0.f, 2.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_steering_lock), handling.m_steering_lock);
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();

						ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));

						ImGui::BeginGroup();
						{
							static std::string trcTitle = std::string(ICON_FA_CAR " ") + Localization::Get(XorStr("Traction & Suspension"));
							ImGui::CustomChild(trcTitle.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							{
								ImGui::TextColored(ImVec4(0.5f, 0.5f, 1.0f, 1.0f), Localization::Get(XorStr("Traction")).c_str());
								if (ImGui::SliderFloat(Localization::Get(XorStr("Traction Curve Max")).c_str(), &handling.m_traction_curve_max, 0.f, 10.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_traction_curve_max), handling.m_traction_curve_max);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Traction Curve Min")).c_str(), &handling.m_traction_curve_min, 0.f, 10.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_traction_curve_min), handling.m_traction_curve_min);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Traction Curve Lateral")).c_str(), &handling.m_traction_curve_lateral, 0.f, 120.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_traction_curve_lateral), handling.m_traction_curve_lateral);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Traction Bias Front")).c_str(), &handling.m_traction_bias_front, 0.f, 1.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_traction_bias_front), handling.m_traction_bias_front);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Traction Bias Rear")).c_str(), &handling.m_traction_bias_rear, 0.f, 1.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_traction_bias_rear), handling.m_traction_bias_rear);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Traction Loss Mult")).c_str(), &handling.m_traction_loss_mult, 0.f, 5.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_traction_loss_mult), handling.m_traction_loss_mult);

								ImGui::Separator();
								ImGui::TextColored(ImVec4(0.5f, 0.5f, 1.0f, 1.0f), Localization::Get(XorStr("Suspension & Rollbar")).c_str());
								if (ImGui::SliderFloat(Localization::Get(XorStr("Suspension Force")).c_str(), &handling.m_suspension_force, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_suspension_force), handling.m_suspension_force);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Susp. Comp Damp")).c_str(), &handling.m_suspension_comp_damp, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_suspension_comp_damp), handling.m_suspension_comp_damp);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Susp. Rebound Damp")).c_str(), &handling.m_suspension_rebound_damp, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_suspension_rebound_damp), handling.m_suspension_rebound_damp);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Susp. Upper Limit")).c_str(), &handling.m_suspension_upper_limit, -1.f, 1.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_suspension_upper_limit), handling.m_suspension_upper_limit);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Susp. Lower Limit")).c_str(), &handling.m_suspension_lower_limit, -1.f, 1.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_suspension_lower_limit), handling.m_suspension_lower_limit);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Susp. Raise")).c_str(), &handling.m_suspension_raise, -1.f, 1.f, "%.3f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_suspension_raise), handling.m_suspension_raise);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Anti-Rollbar Force")).c_str(), &handling.m_anti_rollbar_force, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_anti_rollbar_force), handling.m_anti_rollbar_force);

								ImGui::Separator();
								ImGui::TextColored(ImVec4(0.5f, 0.5f, 1.0f, 1.0f), Localization::Get(XorStr("Damage Multipliers")).c_str());
								if (ImGui::SliderFloat(Localization::Get(XorStr("Collision Damage")).c_str(), &handling.m_collision_damage_mult, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_collision_damage_mult), handling.m_collision_damage_mult);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Weapon Damage")).c_str(), &handling.m_weapon_damamge_mult, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_weapon_damamge_mult), handling.m_weapon_damamge_mult);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Deformation")).c_str(), &handling.m_deformation_mult, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_deformation_mult), handling.m_deformation_mult);
								if (ImGui::SliderFloat(Localization::Get(XorStr("Engine Damage")).c_str(), &handling.m_engine_damage_mult, 0.f, 10.f, "%.2f") && hasHandling)
									Framework::Memory::WriteMemory<float>(pHandlingPtr + offsetof(Cheat::CHandlingData, m_engine_damage_mult), handling.m_engine_damage_mult);
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();

						if (!hasHandling)
							ImGui::EndDisabled();
					}
				}
				else if (CurrentTab == 4)
				{
					if (CurrentSub4 == 0)
					{
						static Cheat::Entity SelectedEntity = Cheat::Entity();
						static ImGuiTextFilter mFilter;
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string lsh;
							lsh = std::string(ICON_FA_LIST " ") + Localization::Get(XorStr("List"));
							ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 0);
							ImGui::CustomChild(lsh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							ImGui::PopStyleVar();
							ImGui::SetCursorPos(ImVec2(0.0f, 32.0f));
							{
								if (Cheat::g_Fivem.GetLocalPlayerInfo().Ped)
								{
									std::vector<std::pair<Cheat::Entity, float>> SortedPlayers;
									for (Cheat::Entity Current : Cheat::g_Fivem.GetEntitiyList())
									{
										if (Current.StaticInfo.bIsNPC || !Current.StaticInfo.Ped || Current.StaticInfo.bIsLocalPlayer)
											continue;

										if (mFilter.PassFilter(Current.StaticInfo.Name.c_str()))
										{
											float Distance = Current.Cordinates.DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos);
											SortedPlayers.push_back({ Current, Distance });
										}
									}

									std::sort(SortedPlayers.begin(), SortedPlayers.end(), [](const auto& a, const auto& b) {
										return a.second < b.second;
										});

									float list_hue = (float)(ImGui::GetTime() * 0.6f);
									for (const auto& [Current, Distance] : SortedPlayers)
									{
										ImGui::PushID(Current.StaticInfo.NetId);
										{
											std::string VisualText = Current.StaticInfo.Name + " (" + std::to_string((int)Distance) + "m)";
											if (Current.StaticInfo.bIsFriend)
												VisualText += " (" + Localization::Get(XorStr("friend")) + ")";

											std::string FinalLabel = VisualText + "###" + std::to_string(Current.StaticInfo.NetId);

											bool isInvisible = !Cheat::g_Fivem.IsVisibleToScript((uintptr_t)Current.StaticInfo.Ped);
											bool isAdmin = (isInvisible && g_Options.Visuals.ESP.Players.AdminESP);

											if (isAdmin)
											{
												float h = fmodf(list_hue, 1.0f);
												float r, g, b;
												ImGui::ColorConvertHSVtoRGB(h, 1.0f, 1.0f, r, g, b);
												ImGui::PushStyleColor(ImGuiCol_Text, (ImVec4)ImColor(r, g, b, 1.0f));
												list_hue += 0.05f;
											}

											bool Selected = (Current.StaticInfo.Ped == SelectedEntity.StaticInfo.Ped);
											if (ImGui::Selectable(FinalLabel.c_str(), &Selected))
											{
												SelectedEntity = Current;
											}

											if (isAdmin)
											{
												ImGui::PopStyleColor();
											}

											if (Selected)
												ImGui::SetItemDefaultFocus();
										}
										ImGui::PopID();
									}
								}
							}
							ImGui::EndCustomChild();

							ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
							ImGui::BeginGroup();
							{
								static std::string ifh;
								ifh = std::string(ICON_FA_CIRCLE_INFO " ") + Localization::Get(XorStr("Information"));
								ImGui::CustomChild(ifh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330 / 2));
								{
									if (SelectedEntity.StaticInfo.iIndex != -1)
									{
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), Localization::Get(XorStr("Name: ")).c_str()); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), SelectedEntity.StaticInfo.Name.c_str());
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), Localization::Get(XorStr("Distance: ")).c_str()); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), (std::to_string((int)(SelectedEntity.Cordinates.DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos))) + "m").c_str());
										Cheat::CWeaponManager* WeaponManager = SelectedEntity.StaticInfo.Ped->GetWeaponManager();
										if (WeaponManager)
										{
											Cheat::CWeaponInfo* WeaponInfo = WeaponManager->GetWeaponInfo();
											if (WeaponInfo)
											{
												ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), Localization::Get(XorStr("Weapon: ")).c_str()); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), WeaponInfo->GetWeaponName().c_str());
											}
										}
									}
									else
									{
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), Localization::Get(XorStr("Select Player First.")).c_str());
									}
								}
								ImGui::EndCustomChild();

								static std::string act;
								act = std::string(ICON_FA_BOLT " ") + Localization::Get(XorStr("Actions"));
								ImGui::CustomChild(act.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 370 / 2));
								{
									if (SelectedEntity.StaticInfo.iIndex != -1)
									{
										if (ImGui::Button(Localization::Get(XorStr("Teleport To")).c_str()))
										{
											Cheat::CPed* LocalPLayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
											Cheat::g_Fivem.TeleportToObject((uint64_t)LocalPLayer, LocalPLayer->GetNavigation(), LocalPLayer->GetModelInfo(), SelectedEntity.StaticInfo.Ped->GetCoordinate(), SelectedEntity.StaticInfo.Ped->GetCoordinate(), true);
										}
										if (ImGui::Button(Localization::Get(XorStr("Clone Player")).c_str()))
										{
											Cheat::Exploits::CopyPlayerAppearance(SelectedEntity.StaticInfo.Ped);
										}
										bool IsSpectatingThis = (g_Options.CheatGlobalUsage.bIsSpectatingEntity && g_Options.CheatGlobalUsage.SpectatingEntity == (uint64_t)SelectedEntity.StaticInfo.Ped);
										if (ImGui::Button(IsSpectatingThis ? Localization::Get(XorStr("Stop Spectate")).c_str() : Localization::Get(XorStr("Spectate")).c_str()))
										{
											if (IsSpectatingThis)
											{
												Cheat::g_Fivem.SpectatePed(0, false);
												g_Options.CheatGlobalUsage.bIsSpectatingEntity = false;
												g_Options.CheatGlobalUsage.SpectatingEntity = 0;
											}
											else
											{
												Cheat::g_Fivem.SpectatePed((uint64_t)SelectedEntity.StaticInfo.Ped, true);
												g_Options.CheatGlobalUsage.bIsSpectatingEntity = true;
												g_Options.CheatGlobalUsage.SpectatingEntity = (uint64_t)SelectedEntity.StaticInfo.Ped;
											}
										}
										if (!SelectedEntity.StaticInfo.bIsFriend)
										{
											if (ImGui::Button(Localization::Get(XorStr("Add Friend")).c_str()))
											{
												if (!Cheat::g_Fivem.AllEntitesList[SelectedEntity.StaticInfo.Ped].bIsFriend || !SelectedEntity.StaticInfo.bIsFriend)
													Cheat::g_Fivem.FriendList[SelectedEntity.StaticInfo.Ped] = SelectedEntity.StaticInfo;
												Cheat::g_Fivem.AllEntitesList[SelectedEntity.StaticInfo.Ped].bIsFriend = true;
												SelectedEntity.StaticInfo.bIsFriend = true;
											}
										}
										else
										{
											if (ImGui::Button(Localization::Get(XorStr("Remove Friend")).c_str()))
											{
												if (Cheat::g_Fivem.AllEntitesList[SelectedEntity.StaticInfo.Ped].bIsFriend || SelectedEntity.StaticInfo.bIsFriend)
													Cheat::g_Fivem.FriendList.erase(SelectedEntity.StaticInfo.Ped);
												Cheat::g_Fivem.AllEntitesList[SelectedEntity.StaticInfo.Ped].bIsFriend = false;
												SelectedEntity.StaticInfo.bIsFriend = false;
											}
										}
									}
									else
									{
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), Localization::Get(XorStr("Select Player First.")).c_str());
									}
								}
								ImGui::EndCustomChild();
							}
							ImGui::EndGroup();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub4 == 1)
					{
						static Cheat::VehicleInfo SelectedVehicle = Cheat::VehicleInfo();
						static ImGuiTextFilter mFilter;
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string vlh;
							vlh = std::string(ICON_FA_LIST " ") + Localization::Get(XorStr("List"));
							ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 0);
							ImGui::CustomChild(vlh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							ImGui::PopStyleVar();
							ImGui::SetCursorPos(ImVec2(0.0f, 32.0f));
							{
								if (Cheat::g_Fivem.GetLocalPlayerInfo().Ped)
								{
									std::vector<std::pair<Cheat::VehicleInfo, float>> VehiclesWithDistance;
									for (Cheat::VehicleInfo Current : Cheat::g_Fivem.GetVehicleList())
									{
										if (mFilter.PassFilter(Current.Name.c_str()))
										{
											float Distance = Current.Vehicle->GetCoordinate().DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos);
											VehiclesWithDistance.push_back({ Current, Distance });
										}
									}
									std::sort(VehiclesWithDistance.begin(), VehiclesWithDistance.end(), [](const auto& a, const auto& b) {
										return a.second < b.second;
										});
									for (const auto& [Current, Distance] : VehiclesWithDistance)
									{
										ImGui::PushID(Current.iIndex);
										{
											std::string VisualText = Current.Name + " (" + std::to_string((int)Distance) + "m)";
											std::string FinalLabel = VisualText + "###Vehicle" + std::to_string(Current.iIndex);

											bool Selected = (Current.Vehicle == SelectedVehicle.Vehicle);
											if (ImGui::Selectable(FinalLabel.c_str(), &Selected))
											{
												SelectedVehicle = Current;
											}
											if (Selected)
												ImGui::SetItemDefaultFocus();
										}
										ImGui::PopID();
									}
								}
							}
							ImGui::EndCustomChild();

							ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
							ImGui::BeginGroup();
							{
								static std::string vih;
								vih = std::string(ICON_FA_CIRCLE_INFO " ") + Localization::Get(XorStr("Information"));
								ImGui::CustomChild(vih.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330 / 2));
								{
									if (SelectedVehicle.iIndex != -1 && SelectedVehicle.Vehicle)
									{
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), Localization::Get(XorStr("Name: ")).c_str()); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), SelectedVehicle.Name.c_str());
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), Localization::Get(XorStr("Distance: ")).c_str()); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), (std::to_string((int)(SelectedVehicle.Vehicle->GetCoordinate().DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos))) + "m").c_str());
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), Localization::Get(XorStr("Driver: ")).c_str());

										std::string DriverName = Localization::Get(XorStr("None"));
										uint64_t DriverAddr = SelectedVehicle.Vehicle->GetDriver();

										if (DriverAddr && DriverAddr > 0x1000)
										{
											Cheat::CPed* pDriverPed = (Cheat::CPed*)DriverAddr;
											auto pPlayerInfo = pDriverPed->GetPlayerInfo();

											if (pPlayerInfo)
											{
												int netId = pPlayerInfo->GetPlayerID();
												DriverName = Cheat::g_Fivem.GetPlayerName((uint64_t)pPlayerInfo + 0x20, netId);

												if (DriverName == XorStr("** Invalid **") || DriverName.empty())
												{
													if (Cheat::g_Fivem.PlayerIdToName.count(netId))
														DriverName = Cheat::g_Fivem.PlayerIdToName[netId];
													else
														DriverName = Localization::Get(XorStr("Player (ID: ")) + std::to_string(netId) + ")";
												}
											}
										}
										ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), DriverName.c_str());

										int OccupantCount = 0;
										auto seatMgr = SelectedVehicle.Vehicle->GetSeatManager();
										if (seatMgr) {
											for (int i = 0; i < 8; i++) {
												uint64_t pedPtr = seatMgr->GetPedInSeat(i);
												if (pedPtr && pedPtr > 0x1000) {
													Cheat::CPed* pPed = (Cheat::CPed*)pedPtr;
													// Filtro: Verifica se o Ped tem vida e um NetObject válido (offset 0xD0)
													if (pPed->GetHealth() > 0.0f && pPed->pNetObject() != nullptr) {
														OccupantCount++;
													}
												}
											}
										}
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), Localization::Get(XorStr("Occupants: ")).c_str()); ImGui::SameLine();
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), std::to_string(OccupantCount).c_str());
									}
									else
									{
										ImGui::Text(Localization::Get(XorStr("Select a vehicle first!")).c_str());
									}
								}
								ImGui::EndCustomChild();

								static std::string voh;
								voh = std::string(ICON_FA_GEARS " ") + Localization::Get(XorStr("Options"));
								ImGui::CustomChild(voh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 370 / 2));
								{
									if (SelectedVehicle.iIndex != -1)
									{
										if (ImGui::Button(Localization::Get(XorStr("Teleport to")).c_str()))
										{
											Cheat::g_Fivem.TeleportToObject((uintptr_t)Cheat::g_Fivem.GetLocalPlayerInfo().Ped,
												Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetNavigation(),
												Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetModelInfo(),
												SelectedVehicle.Vehicle->GetCoordinate(),
												SelectedVehicle.Vehicle->GetCoordinate(),
												true);
										}

										if (ImGui::Button(SelectedVehicle.Vehicle->GetLockState() == Cheat::CARLOCK_UNLOCKED ? Localization::Get(XorStr("Lock door")).c_str() : Localization::Get(XorStr("Unlock door")).c_str()))
										{
											if (SelectedVehicle.Vehicle->GetLockState() == Cheat::CARLOCK_UNLOCKED)
												SelectedVehicle.Vehicle->SetLockState(Cheat::CARLOCK_LOCKED);
											else
												SelectedVehicle.Vehicle->SetLockState(Cheat::CARLOCK_UNLOCKED);
										}
										if (ImGui::Button(Localization::Get(XorStr("Teleport In Vehicle")).c_str()))
										{
											if (SelectedVehicle.Vehicle) {
												Cheat::CVehicle* pVehicle = (Cheat::CVehicle*)SelectedVehicle.Vehicle;
												Cheat::Exploits::TeleportInVehicle(pVehicle);
											}
										}
										if (ImGui::Button(Localization::Get(XorStr("Teleport To me")).c_str()))
										{
											if (SelectedVehicle.Vehicle) {
												Cheat::CVehicle* pVehicle = (Cheat::CVehicle*)SelectedVehicle.Vehicle;
												Cheat::Exploits::TeleportVehicleToMe(pVehicle);
											}
										}
									}
									else
									{
										ImGui::Text(Localization::Get(XorStr("Select a vehicle first!")).c_str());
									}
								}
								ImGui::EndCustomChild();
							}
							ImGui::EndGroup();
						}
						ImGui::EndGroup();
					}
				}
				else if (CurrentTab == 5)
				{
					if (CurrentSub5 == 0)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string clh;
							clh = std::string(ICON_FA_SHIRT " ") + Localization::Get(XorStr("Closet"));
							ImGui::CustomChild(clh.c_str(), ImVec2(ImGui::GetWindowSize().x - 40, 400));
							{
								auto& c = g_Options.Misc.Exploits.Misc.Clothing;
								bool changed = false;

								auto DrawComp = [&](const char* label, int* val, int* tex) {
									ImGui::Text(label);
									ImGui::PushID(label);
									if (ImGui::SliderInt(XorStr("ID"), val, 0, 200)) changed = true;
									if (ImGui::SliderInt(XorStr("Texture"), tex, 0, 50)) changed = true;
									ImGui::PopID();
									ImGui::Separator();
									};

								DrawComp(XorStr("Mask"), &c.mask, &c.mask_tex);
								DrawComp(XorStr("Torso"), &c.torso, &c.torso_tex);
								DrawComp(XorStr("Pants"), &c.pants, &c.pants_tex);
								DrawComp(XorStr("Shoes"), &c.shoes, &c.shoes_tex);
								DrawComp(XorStr("Shirt"), &c.shirt, &c.shirt_tex);
								DrawComp(XorStr("Jaqueta"), &c.jaqueta, &c.jaqueta_tex);
								DrawComp(XorStr("Body Armor"), &c.body_armor, &c.body_armor_tex);
								DrawComp(XorStr("Bag"), &c.bag, &c.bag_tex);
								DrawComp(XorStr("Accessory"), &c.accessory, &c.accessory_tex);
								DrawComp(XorStr("Decals"), &c.decals, &c.decals_tex);

								if (changed) {
									Cheat::Exploits::UpdatePlayerClothing();
								}
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub5 == 1)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string psh;
							psh = std::string(ICON_FA_FLOPPY_DISK " ") + Localization::Get(XorStr("Presets"));
							ImGui::CustomChild(psh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 200));
							{
								if (ImGui::Button(Localization::Get(XorStr("Read Current Clothing")).c_str(), ImVec2(-1, 25))) {
									Cheat::Exploits::ReadPlayerClothing();
								}
								ImGui::Spacing();
								if (ImGui::Button(Localization::Get(XorStr("Force Refresh")).c_str(), ImVec2(-1, 25))) {
									Cheat::Exploits::UpdatePlayerClothing();
								}
								ImGui::Separator();
								static char presetName[32] = "";
								ImGui::InputTextWithHint(XorStr("##preset_name"), Localization::Get(XorStr("Preset Name")).c_str(), presetName, IM_ARRAYSIZE(presetName));
								if (ImGui::Button(Localization::Get(XorStr("Save Preset")).c_str(), ImVec2(-1, 25))) {
									if (strlen(presetName) > 0) {
										auto& c = g_Options.Misc.Exploits.Misc.Clothing;
										Cheat::ClothingPreset newPreset;
										newPreset.name = presetName;
										newPreset.mask = c.mask; newPreset.mask_tex = c.mask_tex;
										newPreset.torso = c.torso; newPreset.torso_tex = c.torso_tex;
										newPreset.pants = c.pants; newPreset.pants_tex = c.pants_tex;
										newPreset.shoes = c.shoes; newPreset.shoes_tex = c.shoes_tex;
										newPreset.shirt = c.shirt; newPreset.shirt_tex = c.shirt_tex;
										newPreset.jaqueta = c.jaqueta; newPreset.jaqueta_tex = c.jaqueta_tex;
										newPreset.body_armor = c.body_armor; newPreset.body_armor_tex = c.body_armor_tex;
										newPreset.bag = c.bag; newPreset.bag_tex = c.bag_tex;
										newPreset.accessory = c.accessory; newPreset.accessory_tex = c.accessory_tex;
										newPreset.decals = c.decals; newPreset.decals_tex = c.decals_tex;
										g_Options.Misc.Exploits.Misc.Presets.push_back(newPreset);
										memset(presetName, 0, sizeof(presetName));
									}
								}
							}
							ImGui::EndCustomChild();

							ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
							static std::string savedPsh;
							savedPsh = std::string(ICON_FA_LIST " ") + Localization::Get(XorStr("Saved Presets"));
							ImGui::CustomChild(savedPsh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							{
								auto& presets = g_Options.Misc.Exploits.Misc.Presets;
								if (presets.empty()) {
									ImGui::Text(Localization::Get(XorStr("No presets saved.")).c_str());
								}
								else {
									for (int i = 0; i < presets.size(); i++) {
										ImGui::PushID(i);
										if (ImGui::Button(presets[i].name.c_str(), ImVec2(ImGui::GetContentRegionAvail().x - 30, 25))) {
											auto& c = g_Options.Misc.Exploits.Misc.Clothing;
											c.mask = presets[i].mask; c.mask_tex = presets[i].mask_tex;
											c.torso = presets[i].torso; c.torso_tex = presets[i].torso_tex;
											c.pants = presets[i].pants; c.pants_tex = presets[i].pants_tex;
											c.shoes = presets[i].shoes; c.shoes_tex = presets[i].shoes_tex;
											c.shirt = presets[i].shirt; c.shirt_tex = presets[i].shirt_tex;
											c.jaqueta = presets[i].jaqueta; c.jaqueta_tex = presets[i].jaqueta_tex;
											c.body_armor = presets[i].body_armor; c.body_armor_tex = presets[i].body_armor_tex;
											c.bag = presets[i].bag; c.bag_tex = presets[i].bag_tex;
											c.accessory = presets[i].accessory; c.accessory_tex = presets[i].accessory_tex;
											c.decals = presets[i].decals; c.decals_tex = presets[i].decals_tex;
											Cheat::Exploits::UpdatePlayerClothing();
										}
										ImGui::SameLine();
										if (ImGui::Button(XorStr(ICON_FA_TRASH "##del"), ImVec2(25, 25))) {
											presets.erase(presets.begin() + i);
										}
										ImGui::PopID();
									}
								}
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub5 == 2)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string slh;
							slh = std::string(ICON_FA_LOCATION_DOT " ") + Localization::Get(XorStr("Save Location"));
							ImGui::CustomChild(slh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 120));
							{
								static char locationName[32] = "";
								ImGui::InputTextWithHint(XorStr("##location_name"), Localization::Get(XorStr("Location Name")).c_str(), locationName, IM_ARRAYSIZE(locationName));
								if (ImGui::Button(Localization::Get(XorStr("Save Current Location")).c_str(), ImVec2(-1, 25))) {
									if (strlen(locationName) > 0) {
										auto localPos = Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos;
										Cheat::SavedLocation newLoc;
										newLoc.name = locationName;
										newLoc.x = localPos.x;
										newLoc.y = localPos.y;
										newLoc.z = localPos.z;
										g_Options.Misc.Exploits.Misc.SavedLocations.push_back(newLoc);
										memset(locationName, 0, sizeof(locationName));
									}
								}
							}
							ImGui::EndCustomChild();

							ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
							static std::string savedLocsH;
							savedLocsH = std::string(ICON_FA_LIST " ") + Localization::Get(XorStr("Saved Locations"));
							ImGui::CustomChild(savedLocsH.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							{
								auto& locations = g_Options.Misc.Exploits.Misc.SavedLocations;
								if (locations.empty()) {
									ImGui::Text(Localization::Get(XorStr("No locations saved.")).c_str());
								}
								else {
									for (int i = 0; i < locations.size(); i++) {
										ImGui::PushID(i);
										if (ImGui::Button(locations[i].name.c_str(), ImVec2(ImGui::GetContentRegionAvail().x - 30, 25))) {
											Vector3D targetPos(locations[i].x, locations[i].y, locations[i].z);
											auto localPed = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
											if (localPed) {
												Cheat::g_Fivem.TeleportToObject((uint64_t)localPed, localPed->GetNavigation(), localPed->GetModelInfo(), targetPos, targetPos, true);
											}
										}
										ImGui::SameLine();
										if (ImGui::Button(XorStr(ICON_FA_TRASH "##del_loc"), ImVec2(25, 25))) {
											locations.erase(locations.begin() + i);
										}
										ImGui::PopID();
									}
								}
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
				}
				else if (CurrentTab == 6)
				{
					if (CurrentSub6 == 0)
					{
						static ImGuiTextFilter resFilter;
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string rsh;
							size_t resCount = 0;
							{
								std::lock_guard<std::recursive_mutex> lock(Cheat::Features::Exploits::ResourceMutex);
								resCount = Cheat::Features::Exploits::vResources.size();
							}
							rsh = std::string(ICON_FA_FOLDER_OPEN " ") + Localization::Get(XorStr("Resources")) + " [" + std::to_string(resCount) + "]";
							ImGui::CustomChild(rsh.c_str(), ImVec2(ImGui::GetWindowSize().x - 40, 400));
							{
								// Atualiza a lista apenas a cada 2 segundos ou se estiver vazia
								static float lastUpdate = 0.0f;
								auto& resList = Cheat::Features::Exploits::vResources;
								if (ImGui::GetTime() - lastUpdate > 1.0f || resList.empty()) {
									Cheat::Features::Exploits::g_ResourceList.List();
									lastUpdate = (float)ImGui::GetTime();
								}

								resFilter.Draw(Localization::Get(XorStr("Search resources...")).c_str(), ImGui::GetContentRegionAvail().x - 10.0f);
								ImGui::Spacing();

								std::lock_guard<std::recursive_mutex> lock(Cheat::Features::Exploits::ResourceMutex);

								if (resList.empty())
								{
									ImGui::Text(Localization::Get(XorStr("No resources found or list not updated.")).c_str());
								}
								else
								{
									static std::map<std::string, float> entryAnims;
									float deltaTime = ImGui::GetIO().DeltaTime;

									for (size_t i = 0; i < resList.size(); i++)
									{
										auto& res = resList[i];

										// Verificação extra de segurança para a string
										if (res.Path.empty()) continue;

										std::string cleanName = res.Path;
										std::string pattern = "resources:/";
										if (cleanName.find(pattern) != std::string::npos) {
											cleanName.replace(cleanName.find(pattern), pattern.length(), "");
										}

										if (!resFilter.PassFilter(cleanName.c_str())) continue;

										// Lógica de animação de entrada
										if (entryAnims.find(res.Path) == entryAnims.end()) {
											entryAnims[res.Path] = 0.0f;
										}
										entryAnims[res.Path] = ImLerp(entryAnims[res.Path], 1.0f, deltaTime * 8.0f);
										float anim = entryAnims[res.Path];

										// Offset da direita para a esquerda baseado na animação
										float offsetX = (1.0f - anim) * 100.0f;
										ImGui::SetCursorPosX(ImGui::GetCursorPosX() + offsetX);
										ImGui::PushStyleVar(ImGuiStyleVar_Alpha, anim);

										if (Custom::ResourceListButton(cleanName.c_str(), (uint32_t)res.State, ImVec2(-1, 25), 0))
										{
											std::thread(&Cheat::Features::Exploits::cResourceList::Stop, &Cheat::Features::Exploits::g_ResourceList, res.Pointer).detach();
											res.State = Cheat::Features::Exploits::eResourceState::Stopping;
										}

										ImGui::PopStyleVar();
									}
								}
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
					else if (CurrentSub6 == 1)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string wsh;
							wsh = std::string(ICON_FA_GUN " ") + Localization::Get(XorStr("Weapon Arsenal"));
							ImGui::CustomChild(wsh.c_str(), ImVec2(ImGui::GetWindowSize().x - 40, 400));
							{
								static int SelectedIndex = 0;
								static int AmmoCount = 250;

								ImGui::BeginChild(XorStr("WeaponCarouselChild"), ImVec2(0, 0), false, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoMove);
								{
									ImVec2 child_size = ImGui::GetContentRegionAvail();
									float menuScale = ImGui::GetWindowSize().x / Custom::MenuSize.x;

									// Centralizado e aumentado para ocupar melhor o espaço
									ImVec2 carousel_center = ImGui::GetCursorScreenPos() + ImVec2(child_size.x * 0.5f, child_size.y * 0.38f);

									// Aumentado item_size e spacing para ficar proporcional
									ImVec2 item_size = ImVec2(280.0f, 240.0f) * menuScale;
									float spacing = 200.0f * menuScale;

									int total_weapons = (int)WeaponList.size();

									if (total_weapons > 0)
									{
										static float s_animated_idx = 0.0f;
										static bool was_dragging = false;

										bool is_hovering_carousel = ImGui::IsWindowHovered();
										bool is_dragging = ImGui::IsMouseDragging(0) && (is_hovering_carousel || was_dragging);

										float wheel = ImGui::GetIO().MouseWheel;
										if (is_hovering_carousel && std::abs(wheel) > 0.1f) {
											SelectedIndex -= (int)wheel;
											if (SelectedIndex < 0) SelectedIndex = total_weapons - 1;
											if (SelectedIndex >= total_weapons) SelectedIndex = 0;
										}

										if (is_dragging) {
											was_dragging = true;

											s_animated_idx -= ImGui::GetIO().MouseDelta.x / spacing;

											if (s_animated_idx < 0.0f) s_animated_idx += total_weapons;
											if (s_animated_idx >= total_weapons) s_animated_idx -= total_weapons;

											SelectedIndex = (int)(s_animated_idx + 0.5f) % total_weapons;
										}
										else {
											was_dragging = false;

											float diff = SelectedIndex - s_animated_idx;

											if (diff > total_weapons * 0.5f) diff -= total_weapons;
											if (diff < -total_weapons * 0.5f) diff += total_weapons;

											s_animated_idx += diff * ImGui::GetIO().DeltaTime * 12.0f;

											if (s_animated_idx < 0.0f) s_animated_idx += total_weapons;
											if (s_animated_idx >= total_weapons) s_animated_idx -= total_weapons;
										}

										struct CarouselItem { int index; float distance; };
										std::vector<CarouselItem> items_to_draw;

										for (int i = 0; i < total_weapons; ++i) {
											float dist = i - s_animated_idx;
											if (dist > total_weapons * 0.5f) dist -= total_weapons;
											if (dist < -total_weapons * 0.5f) dist += total_weapons;

											// Aumentado de 3.0f para 4.0f para garantir que 2 armas de cada lado fiquem visíveis
											if (std::abs(dist) <= 4.0f) {
												items_to_draw.push_back({ i, dist });
											}
										}

										std::sort(items_to_draw.begin(), items_to_draw.end(), [](const CarouselItem& a, const CarouselItem& b) {
											return std::abs(a.distance) > std::abs(b.distance);
											});

										for (const auto& item : items_to_draw) {
											float dist = item.distance;

											ImVec2 current_pos = carousel_center + ImVec2(dist * spacing, 0.0f);

											float focus_factor = 1.0f - std::clamp(std::abs(dist) / 2.0f, 0.0f, 1.0f);
											float scale = 0.70f + (0.30f * focus_factor); // Ajustado scale base
											float alpha = std::clamp(1.0f - (std::abs(dist) / 2.5f), 0.0f, 1.0f); // Ajustado alpha falloff

											bool is_center = (std::abs(dist) < 0.1f);

											float rotation = 0.0f;
											bool mirror = false;

											if (is_center) {
												rotation = 0.0f;
												mirror = false;
											}
											else if (dist > 0.1f) {
												rotation = 1.570796f;
												mirror = true;
											}
											else {
												rotation = -1.570796f;
												mirror = false;
											}

											if (Custom::WeaponCarouselItem(GetWeaponTexture(WeaponList[item.index].Name), Localization::Get(WeaponList[item.index].Name).c_str(),
												current_pos, item_size, scale, alpha, is_center, rotation, mirror))
											{
												if (ImGui::GetIO().MouseDragMaxDistanceSqr[0] < 20.0f) {
													if (is_center) {
														Cheat::Features::Exploits::g_WeaponSpawn.Spawn(WeaponList[item.index].WeaponHash, 999);
													}
													else {
														SelectedIndex = item.index;
													}
												}
											}
										}

										ImGui::PushFont(Framework::Assets::InterBold);
										std::string weaponName = Localization::Get(WeaponList[SelectedIndex].Name);
										ImVec2 text_size = ImGui::CalcTextSize(weaponName.c_str());

										// Ajustado namePos para o novo item_size maior
										ImVec2 namePos = carousel_center + ImVec2(-text_size.x * 0.5f, item_size.y * 0.5f + 65.0f * menuScale);

										ImGui::GetWindowDrawList()->AddText(namePos + ImVec2(1, 1), ImColor(0, 0, 0, (int)(150 * ImGui::GetStyle().Alpha)), weaponName.c_str());
										ImGui::GetWindowDrawList()->AddText(namePos, ImColor(255, 255, 255, (int)(255 * ImGui::GetStyle().Alpha)), weaponName.c_str());

										ImVec4 accent = ImVec4(Custom::Style.Accent[0], Custom::Style.Accent[1], Custom::Style.Accent[2], ImGui::GetStyle().Alpha);
										ImGui::GetWindowDrawList()->AddRectFilled(namePos + ImVec2(0, text_size.y + 5 * menuScale), namePos + ImVec2(text_size.x, text_size.y + 7 * menuScale), ImGui::GetColorU32(accent), 2.0f);
										ImGui::PopFont();
									}
								}
								ImGui::EndChild();
							}
							ImGui::EndCustomChild();
						}
						ImGui::EndGroup();
					}
				}
				else if (CurrentTab == 7)
				{
					if (CurrentSub7 == 0)
					{
						ImGui::SetCursorPos(ImVec2(20, 20));
						ImGui::BeginGroup();
						{
							static std::string csh;
							csh = std::string(ICON_FA_FLOPPY_DISK " ") + Localization::Get(XorStr("Config System"));
							ImGui::CustomChild(csh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
							{
								static char ConfigNameBuffer[64] = "";
								ImGui::Text(Localization::Get(XorStr("Config Name")).c_str());
								ImGui::SetNextItemWidth(200.0f);
								ImGui::InputText(XorStr("##ConfigName"), ConfigNameBuffer, 64);
								if (ImGui::Button(Localization::Get(XorStr("Create Config")).c_str(), ImVec2(-1, 25)))
								{
									ConfigManager.CreateConfig(ConfigNameBuffer);
								}

								ImGui::Spacing();
								ImGui::Separator();
								ImGui::Spacing();

								static int SelectedConfig = -1;
								if (SelectedConfig < -1 || SelectedConfig >= (int)ConfigManager.ConfigList.size())
									SelectedConfig = -1;
								if (SelectedConfig == -1 && !ConfigManager.AutoLoadConfigName.empty())
								{
									for (int i = 0; i < (int)ConfigManager.ConfigList.size(); i++)
									{
										if (ConfigManager.ConfigList[i] == ConfigManager.AutoLoadConfigName)
										{
											SelectedConfig = i;
											break;
										}
									}
								}

								if (ImGui::Checkbox(XorStr("Auto Load"), &ConfigManager.AutoLoadEnabled))
								{
									if (ConfigManager.AutoLoadEnabled && SelectedConfig >= 0 && SelectedConfig < (int)ConfigManager.ConfigList.size())
									{
										ConfigManager.AutoLoadConfigName = ConfigManager.ConfigList[SelectedConfig];
										ConfigManager.SaveAutoConfigSettings();
										ConfigManager.LoadConfig(ConfigManager.AutoLoadConfigName);
									}
									else
									{
										ConfigManager.SaveAutoConfigSettings();
									}
								}

								if (ConfigManager.ConfigList.empty())
								{
									ImGui::Text(Localization::Get(XorStr("No configs found.")).c_str());
								}
								else
								{
									for (int i = 0; i < (int)ConfigManager.ConfigList.size(); i++)
									{
										bool isSelected = (SelectedConfig == i);
										if (ImGui::Selectable(ConfigManager.ConfigList[i].c_str(), isSelected))
										{
											SelectedConfig = i;
											if (ConfigManager.AutoLoadEnabled)
											{
												ConfigManager.AutoLoadConfigName = ConfigManager.ConfigList[SelectedConfig];
												ConfigManager.SaveAutoConfigSettings();
												ConfigManager.LoadConfig(ConfigManager.AutoLoadConfigName);
											}
										}
										if (isSelected)
											ImGui::SetItemDefaultFocus();
									}
								}

								ImGui::Spacing();
								ImGui::Separator();
								ImGui::Spacing();

								if (ImGui::Button(Localization::Get(XorStr("Save Selected")).c_str(), ImVec2(-1, 25)))
								{
									if (SelectedConfig >= 0 && SelectedConfig < (int)ConfigManager.ConfigList.size())
										ConfigManager.SaveConfig(ConfigManager.ConfigList[SelectedConfig]);
								}
								if (ImGui::Button(Localization::Get(XorStr("Delete Selected")).c_str(), ImVec2(-1, 25)))
								{
									if (SelectedConfig >= 0 && SelectedConfig < (int)ConfigManager.ConfigList.size())
									{
										const std::string deletingName = ConfigManager.ConfigList[SelectedConfig];
										ConfigManager.DeleteConfig(ConfigManager.ConfigList[SelectedConfig]);
										if (deletingName == ConfigManager.AutoLoadConfigName)
										{
											ConfigManager.AutoLoadConfigName.clear();
											ConfigManager.AutoLoadEnabled = false;
											ConfigManager.SaveAutoConfigSettings();
										}
										SelectedConfig = -1;
									}
								}
							}
							ImGui::EndCustomChild();

							ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 20));
							ImGui::BeginGroup();
							{
								static std::string msh;
								msh = std::string(ICON_FA_GEAR " ") + Localization::Get(XorStr("Misc"));
								ImGui::CustomChild(msh.c_str(), ImVec2(ImGui::GetWindowSize().x / 2 - 25, 400));
								{
									ImGui::KeyBind(Localization::Get(XorStr("Menu Key")).c_str(), &g_Options.General.MenuKey, &g_Options.General.MenuKeyState);
									ImGui::Checkbox(Localization::Get(XorStr("Stream Proof")).c_str(), &g_Options.General.CaptureBypass);
									ImGui::Checkbox(Localization::Get(XorStr("WaterMark")).c_str(), &g_Options.General.WaterMark);

									static const char* languages[] = { XorStr("Português (pt-br)"), XorStr("English (en)") };
									g_Options.General.Language = (std::max)(0, (std::min)(g_Options.General.Language, 1));
									if (ImGui::Combo(Localization::Get(XorStr("Language")).c_str(), &g_Options.General.Language, languages, IM_ARRAYSIZE(languages)))
									{
										Localization::LoadLanguage(g_Options.General.Language == 0 ? XorStr("pt-br") : XorStr("en"));
										PopulateMarkers();
									}

									if (ImGui::Button(Localization::Get(XorStr("Unload")).c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 25)))
									{
										if (Cheat::g_Fivem.IsInitialized()) {
											Cheat::g_Fivem.DisableKinematics(false);
										}

										g_Options.General.ShutDown = true;
										PostQuitMessage(0);
									}
								}
								ImGui::EndCustomChild();
							}
							ImGui::EndGroup();
						}
						ImGui::EndGroup();
					}
				}
			}
			ImGui::PopStyleVar();
			ImGui::EndChild();
		}
		ImGui::End();
		ImGui::PopStyleVar();
	}

	void Interface::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		switch (uMsg)
		{
		case WM_SIZE:
			if (wParam != SIZE_MINIMIZED)
			{
				ResizeWidth = (UINT)LOWORD(lParam);
				ResizeHeight = (UINT)HIWORD(lParam);
			}
			break;
		case WM_CLOSE:
		case WM_DESTROY:
			g_Options.General.ShutDown = true;
			PostQuitMessage(0);
			break;
		}
		bool is_interaction_wheel = g_Options.Misc.Exploits.Vehicle.VehicleInteractionWheel && (GetAsyncKeyState(VK_MENU) & 0x8000);
		if (bIsMenuOpen || is_interaction_wheel)
		{
			ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
		}
	}

	void Interface::HandleMenuKey()
	{
		static bool MenuKeyDown = false;
		int key = g_Options.General.MenuKey;
		if (key == 0) key = VK_INSERT; // Fallback se a tecla for 0

		if (GetAsyncKeyState(key) & 0x8000)
		{
			if (!MenuKeyDown)
			{
				MenuKeyDown = true;

				// Se estiver digitando em um campo de texto do ImGui, não fecha o menu
				if (bIsMenuOpen && ImGui::GetCurrentContext() != NULL && ImGui::GetIO().WantTextInput)
					return;

				bIsMenuOpen = !bIsMenuOpen;
			}
		}
		else
		{
			MenuKeyDown = false;
		}
	}

	void Interface::ShutDown()
	{
		if (Cheat::g_Fivem.IsInitialized()) {
			Cheat::g_Fivem.DisableKinematics(false);
		}

		if (ImGui::GetCurrentContext())
		{
			ImGui_ImplDX11_Shutdown();
			ImGui_ImplWin32_Shutdown();
			ImGui::DestroyContext();
		}
	}
}

