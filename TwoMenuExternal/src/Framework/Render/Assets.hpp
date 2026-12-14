#pragma once

#include <Dependencies/ImGui/imgui.h>

#include "Assets/FontInter.hpp"
#include "Assets/FontAwesome.hpp"

#include <d3d11.h>
#include <d3dx11.h>

namespace Framework
{
	namespace Assets
	{
		inline ImFont* InterBlack14 = nullptr;
		inline ImFont* InterBold12 = nullptr;
		inline ImFont* InterMedium12 = nullptr;
		inline ImFont* InterMedium14 = nullptr;
		inline ImFont* InterMedium16 = nullptr;
		inline ImFont* FontAwesomeRegular = nullptr;
		inline ImFont* FontAwesomeSolid = nullptr;
		inline ImFont* FontAwesomeSolid14 = nullptr;
		inline ImFont* FontAwesomeBrands = nullptr;

		inline ImFont* InterBlack = nullptr;
		inline ImFont* InterBold = nullptr;
		inline ImFont* InterBold28 = nullptr;
		inline ImFont* InterExtraBold = nullptr;
		inline ImFont* InterExtraLight = nullptr;
		inline ImFont* InterLight = nullptr;
		inline ImFont* InterMedium = nullptr;
		inline ImFont* InterRegular = nullptr;
		inline ImFont* InterSemiBold = nullptr;
		inline ImFont* InterThin = nullptr;

		inline ImFont* DefaultESPFont = nullptr;
		inline ImFont* SmallFonts = nullptr;
		inline ImFont* EspFont = nullptr;

		inline ID3D11ShaderResourceView* LogoAimlock;
		inline ID3D11ShaderResourceView* ProfileAvatar = nullptr;
		inline ID3D11ShaderResourceView* SidebarLogo = nullptr;

		// Weapon Textures
		inline ID3D11ShaderResourceView* weapon_advancedrifle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_appistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_assaultrifle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_assaultrifle_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_assaultshotgun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_assaultsmg_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_autoshotgun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_bat_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_battleaxe_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_bottle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_bullpuprifle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_bullpuprifle_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_bullpupshotgun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_bzgas_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_carbinerifle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_carbinerifle_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_ceramicpistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_combatmg_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_combatmg_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_combatpdw_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_combatpistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_combatshotgun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_compactlauncher_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_compactrifle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_crowbar_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_dagger_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_dbshotgun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_doubleaction_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_fireextinguisher_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_firework_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_flare_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_flaregun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_flashlight_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_gadgetpistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_golfclub_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_grenade_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_grenadelauncher_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_grenadelauncher_smoke_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_gusenberg_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_hammer_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_hatchet_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_hazardcan_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_heavypistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_heavyshotgun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_heavysniper_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_hominglauncher_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_knife_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_knuckle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_machete_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_machinepistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_marksmanpistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_marksmanrifle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_marksmanrifle_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_mg_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_microsmg_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_minigun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_minismg_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_molotov_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_musket_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_navyrevolver_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_nightstick_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_pipebomb_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_pistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_pistol_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_pistol50_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_poolcue_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_proxmine_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_pumpshotgun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_pumpshotgun_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_railgun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_revolver_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_revolver_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_rpg_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_sawnoffshotgun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_smg_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_smg_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_sniperrifle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_snspistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_snspistol_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_specialcarbine_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_specialcarbine_mk2_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_stungun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_switchblade_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_vintagepistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_wrench_tex = nullptr;
		inline ID3D11ShaderResourceView* gadget_parachute_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_ball_tex = nullptr;

		inline ID3D11ShaderResourceView* weapon_stone_hatchet_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_raypistol_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_raycarbine_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_rayminigun_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_smokegrenade_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_snowball_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_unarmed_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_militaryrifle_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_petrolcan_tex = nullptr;
		inline ID3D11ShaderResourceView* weapon_stickybomb_tex = nullptr;

		void Initialize(ID3D11Device* Device);
	}
}
