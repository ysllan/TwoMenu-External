#include "ConfigSystem.hpp"
#include <fstream>
#include <shlobj.h>

namespace Cheat
{
	ConfigManager::ConfigManager()
	{
		char MyDocuments[MAX_PATH];
		if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_PERSONAL, NULL, 0, MyDocuments)))
		{
			ConfigPath = std::string(MyDocuments) + XorStr("\\TwoMenuExternal\\Configs\\");
		}
		else
		{
			ConfigPath = XorStr("C:\\TwoMenuExternal\\Configs\\");
		}

		if (!std::filesystem::exists(ConfigPath))
			std::filesystem::create_directories(ConfigPath);

		Setup();
		RefreshConfigs();
		LoadAutoConfigSettings();
		if (AutoLoadEnabled && !AutoLoadConfigName.empty())
			LoadConfig(AutoLoadConfigName);
	}

	void ConfigManager::SaveLoginData()
	{
		// Sem login: nao gravar usuario, senha ou licenca em login.json.
	}

	void ConfigManager::LoadLoginData()
	{
		// Sem login: nao recuperar credenciais anteriores.
	}

	void ConfigManager::AddItem(void* Pointer, const char* Name, const std::string& Type)
	{
		Items.push_back(new CConfigItem(std::string(Name), Pointer, Type));
	}

	void ConfigManager::SetupItem(int* Pointer, float Value, const std::string& Name)
	{
		AddItem(Pointer, Name.c_str(), XorStr("int"));
		*Pointer = Value;
	}

	void ConfigManager::SetupItem(float* Pointer, float Value, const std::string& Name)
	{
		AddItem(Pointer, Name.c_str(), XorStr("float"));
		*Pointer = Value;
	}

	void ConfigManager::SetupItem(bool* Pointer, float Value, const std::string& Name)
	{
		AddItem(Pointer, Name.c_str(), XorStr("bool"));
		*Pointer = Value;
	}

	void ConfigManager::Setup()
	{
		SetupItem(&g_Options.LegitBot.AimBot.Enabled, false, XorStr("abt_enabled"));
		SetupItem(&g_Options.LegitBot.AimBot.ClosestFov, false, XorStr("abt_clstsfov"));
		SetupItem(&g_Options.LegitBot.AimBot.IgnoreDead, false, XorStr("abt_ignoredead"));
		SetupItem(&g_Options.LegitBot.AimBot.KeyBind, 0, XorStr("abt_keybind"));
		SetupItem(&g_Options.LegitBot.AimBot.KeyBindState, 0, XorStr("abt_keybindstate"));
		SetupItem(&g_Options.LegitBot.AimBot.TargetNPC, false, XorStr("abt_targetnpc"));
		SetupItem(&g_Options.LegitBot.AimBot.ForcedAimFOV, 150, XorStr("abt_forceaimfov"));
		SetupItem(&g_Options.LegitBot.AimBot.ForcedAimSpeed, 10, XorStr("abt_forceaimspeed"));
		SetupItem(&g_Options.LegitBot.AimBot.ForcedAimMaxDistance, 250, XorStr("abt_forceaimmaxdist"));
		SetupItem(&g_Options.LegitBot.AimBot.VisibleCheck, false, XorStr("abt_vischeck"));
		SetupItem(&g_Options.LegitBot.AimBot.HitBox, 0, XorStr("abt_hitbox"));
		SetupItem(&g_Options.LegitBot.AimBot.MaxDistance, 300, XorStr("abt_maxdistance"));
		SetupItem(&g_Options.LegitBot.AimBot.FOV, 250, XorStr("abt_fov"));
		SetupItem(&g_Options.LegitBot.AimBot.SmoothVertical, 15, XorStr("abt_smoothvertical"));
		SetupItem(&g_Options.LegitBot.AimBot.SmoothHorizontal, 20, XorStr("abt_smoothhorizontal"));
		SetupItem(&g_Options.LegitBot.AimBot.BypassAimbotKey, 0, XorStr("abt_bypasskey"));
		SetupItem(&g_Options.LegitBot.AimBot.BypassAimbotKeyState, 0, XorStr("abt_bypasskeystate"));

		SetupItem(&g_Options.LegitBot.MagicBullet.Enabled, false, XorStr("mb_enabled"));

		SetupItem(&g_Options.LegitBot.Trigger.Enabled, false, XorStr("trgg_enabled"));
		SetupItem(&g_Options.LegitBot.Trigger.AutoTrigger, false, XorStr("trgg_autotrigger"));
		SetupItem(&g_Options.LegitBot.Trigger.IgnoreDead, false, XorStr("trgg_ignoredead"));
		SetupItem(&g_Options.LegitBot.Trigger.KeyBind, 0, XorStr("trgg_kbinf"));
		SetupItem(&g_Options.LegitBot.Trigger.KeyBindState, 0, XorStr("trgg_kbinfstate"));
		SetupItem(&g_Options.LegitBot.Trigger.ShotNPC, false, XorStr("trgg_shotnpc"));
		SetupItem(&g_Options.LegitBot.Trigger.VisibleCheck, false, XorStr("trgg_bischecl"));
		SetupItem(&g_Options.LegitBot.Trigger.MaxDistance, 300, XorStr("trgg_maxdis"));
		SetupItem(&g_Options.LegitBot.Trigger.ReactionTime, 5.0f, XorStr("trgg_treactoionditme"));

		SetupItem(&g_Options.LegitBot.SilentAim.Enabled, false, XorStr("slt_enabled"));
		SetupItem(&g_Options.LegitBot.SilentAim.ClosestFov, false, XorStr("slt_clstsfov"));
		SetupItem(&g_Options.LegitBot.SilentAim.IgnoreDead, false, XorStr("slt_ignoredead"));
		SetupItem(&g_Options.LegitBot.SilentAim.Fov, 250, XorStr("slt_fov"));
		SetupItem(&g_Options.LegitBot.SilentAim.KeyBind, 0, XorStr("slt_kbind"));
		SetupItem(&g_Options.LegitBot.SilentAim.KeyBindState, 0, XorStr("slt_kbindstate"));
		SetupItem(&g_Options.LegitBot.SilentAim.MissChance, 0, XorStr("slt_misschance"));
		SetupItem(&g_Options.LegitBot.SilentAim.ShotNPC, false, XorStr("slt_shotnpc"));
		SetupItem(&g_Options.LegitBot.SilentAim.VisibleCheck, false, XorStr("slt_vischeck"));
		SetupItem(&g_Options.LegitBot.SilentAim.ForcedAimFOV, 150, XorStr("slt_forceaimfov"));
		SetupItem(&g_Options.LegitBot.SilentAim.ForcedAimMaxDistance, 250, XorStr("slt_forceaimmaxdist"));
		SetupItem(&g_Options.LegitBot.SilentAim.MaxDistance, 200, XorStr("slt_maxdist"));
		SetupItem(&g_Options.LegitBot.SilentAim.HitBox, 0, XorStr("slt_hitnboc"));

		SetupItem(&g_Options.Visuals.ESP.Players.Enabled, true, XorStr("esp_player_enabled"));
		SetupItem(&g_Options.Visuals.ESP.Players.AdminESP, true, XorStr("esp_player_admin"));
		SetupItem(&g_Options.Visuals.ESP.Players.ExcludeDeads, false, XorStr("esp_player_excludemrt"));
		SetupItem(&g_Options.Visuals.ESP.Players.ShowLocalPlayer, true, XorStr("esp_player_sjowlocalplayer"));
		SetupItem(&g_Options.Visuals.ESP.Players.ShowNPCs, false, XorStr("esp_player_shownpcs"));
		SetupItem(&g_Options.Visuals.ESP.Players.VisibleOnly, false, XorStr("esp_player_visonly"));
		SetupItem(&g_Options.Visuals.ESP.Players.RenderDistance, 1000.0f, XorStr("esp_player_renderdist"));
		SetupItem(&g_Options.Visuals.ESP.Players.Box, false, XorStr("esp_player_box"));
		SetupItem(&g_Options.Visuals.ESP.Players.Skeleton, true, XorStr("esp_player_skel"));
		SetupItem(&g_Options.Visuals.ESP.Players.HeadPoint, false, XorStr("esp_headpoint"));
		SetupItem(&g_Options.Visuals.ESP.Players.Name, true, XorStr("esp_player_name"));
		SetupItem(&g_Options.Visuals.ESP.Players.HealthBar, false, XorStr("esp_player_health"));
		SetupItem(&g_Options.Visuals.ESP.Players.ArmorBar, false, XorStr("esp_player_armbar"));
		SetupItem(&g_Options.Visuals.ESP.Players.WeaponName, false, XorStr("esp_player_weaponanme"));
		SetupItem(&g_Options.Visuals.ESP.Players.Distance, true, XorStr("esp_player_distance"));
		SetupItem(&g_Options.Visuals.ESP.Players.SnapLines, false, XorStr("esp_player_snaplines"));

		SetupItem(&g_Options.Visuals.ESP.Players.NameRawPos.x, 0.f, XorStr("esp_player_namerawx"));
		SetupItem(&g_Options.Visuals.ESP.Players.NameRawPos.y, 0.f, XorStr("esp_player_namerawy"));
		SetupItem(&g_Options.Visuals.ESP.Players.NamePosNum, 0, XorStr("esp_player_nameposn"));
		SetupItem(&g_Options.Visuals.ESP.Players.HealthBarRawPos.x, 0.f, XorStr("esp_player_hbarrawx"));
		SetupItem(&g_Options.Visuals.ESP.Players.HealthBarRawPos.y, 0.f, XorStr("esp_player_hbarrawy"));
		SetupItem(&g_Options.Visuals.ESP.Players.HealthBarPosNum, 0, XorStr("esp_player_hbarposn"));
		SetupItem(&g_Options.Visuals.ESP.Players.ArmorBarRawPos.x, 0.f, XorStr("esp_player_armrawx"));
		SetupItem(&g_Options.Visuals.ESP.Players.ArmorBarRawPos.y, 0.f, XorStr("esp_player_armrawy"));
		SetupItem(&g_Options.Visuals.ESP.Players.ArmorBarPosNum, 0, XorStr("esp_player_armposn"));

		SetupItem(&g_Options.Visuals.ESP.Players.FriendSkeletonColor[0], 1.f, XorStr("esp_players_freindskelco0"));
		SetupItem(&g_Options.Visuals.ESP.Players.FriendSkeletonColor[1], 1.f, XorStr("esp_players_freindskelco1"));
		SetupItem(&g_Options.Visuals.ESP.Players.FriendSkeletonColor[2], 1.f, XorStr("esp_players_freindskelco2"));
		SetupItem(&g_Options.Visuals.ESP.Players.FriendSkeletonColor[3], 1.f, XorStr("esp_players_freindskelco3"));
		SetupItem(&g_Options.Visuals.ESP.Players.TextColor[0], 1.f, XorStr("esp_players_textco0"));
		SetupItem(&g_Options.Visuals.ESP.Players.TextColor[1], 1.f, XorStr("esp_players_textco1"));
		SetupItem(&g_Options.Visuals.ESP.Players.TextColor[2], 1.f, XorStr("esp_players_textco2"));
		SetupItem(&g_Options.Visuals.ESP.Players.TextColor[3], 1.f, XorStr("esp_players_textco3"));
		SetupItem(&g_Options.Visuals.ESP.Players.BoxColor[0], 1.f, XorStr("esp_players_boxco0"));
		SetupItem(&g_Options.Visuals.ESP.Players.BoxColor[1], 1.f, XorStr("esp_players_boxco1"));
		SetupItem(&g_Options.Visuals.ESP.Players.BoxColor[2], 1.f, XorStr("esp_players_boxco2"));
		SetupItem(&g_Options.Visuals.ESP.Players.BoxColor[3], 1.f, XorStr("esp_players_boxco3"));
		SetupItem(&g_Options.Visuals.ESP.Players.SkeletonColor[0], 1.f, XorStr("esp_players_sjelco0"));
		SetupItem(&g_Options.Visuals.ESP.Players.SkeletonColor[1], 1.f, XorStr("esp_players_sjelco1"));
		SetupItem(&g_Options.Visuals.ESP.Players.SkeletonColor[2], 1.f, XorStr("esp_players_sjelco2"));
		SetupItem(&g_Options.Visuals.ESP.Players.SkeletonColor[3], 1.f, XorStr("esp_players_sjelco3"));
		SetupItem(&g_Options.Visuals.ESP.Players.HealthBarColor[0], 1.f, XorStr("esp_players_heatlhbarco0"));
		SetupItem(&g_Options.Visuals.ESP.Players.HealthBarColor[1], 1.f, XorStr("esp_players_heatlhbarco1"));
		SetupItem(&g_Options.Visuals.ESP.Players.HealthBarColor[2], 1.f, XorStr("esp_players_heatlhbarco2"));
		SetupItem(&g_Options.Visuals.ESP.Players.HealthBarColor[3], 1.f, XorStr("esp_players_heatlhbarco3"));
		SetupItem(&g_Options.Visuals.ESP.Players.ArmorColor[0], 1.f, XorStr("esp_players_armorco0"));
		SetupItem(&g_Options.Visuals.ESP.Players.ArmorColor[1], 1.f, XorStr("esp_players_armorco1"));
		SetupItem(&g_Options.Visuals.ESP.Players.ArmorColor[2], 1.f, XorStr("esp_players_armorco2"));
		SetupItem(&g_Options.Visuals.ESP.Players.ArmorColor[3], 1.f, XorStr("esp_players_armorco3"));
		SetupItem(&g_Options.Visuals.ESP.Players.SnapLinesColor[0], 1.f, XorStr("esp_players_snapco0"));
		SetupItem(&g_Options.Visuals.ESP.Players.SnapLinesColor[1], 1.f, XorStr("esp_players_snapco1"));
		SetupItem(&g_Options.Visuals.ESP.Players.SnapLinesColor[2], 1.f, XorStr("esp_players_snapco2"));
		SetupItem(&g_Options.Visuals.ESP.Players.SnapLinesColor[3], 1.f, XorStr("esp_players_snapco3"));

		SetupItem(&g_Options.Visuals.ESP.Players.InvisibleColor[0], 1.f, XorStr("esp_players_invco0"));
		SetupItem(&g_Options.Visuals.ESP.Players.InvisibleColor[1], 0.f, XorStr("esp_players_invco1"));
		SetupItem(&g_Options.Visuals.ESP.Players.InvisibleColor[2], 0.f, XorStr("esp_players_invco2"));
		SetupItem(&g_Options.Visuals.ESP.Players.InvisibleColor[3], 1.f, XorStr("esp_players_invco3"));

		SetupItem(&g_Options.Visuals.ESP.Players.FriendColor[0], 0.f, XorStr("esp_players_frndco0"));
		SetupItem(&g_Options.Visuals.ESP.Players.FriendColor[1], 0.5f, XorStr("esp_players_frndco1"));
		SetupItem(&g_Options.Visuals.ESP.Players.FriendColor[2], 1.f, XorStr("esp_players_frndco2"));
		SetupItem(&g_Options.Visuals.ESP.Players.FriendColor[3], 1.f, XorStr("esp_players_frndco3"));

		SetupItem(&g_Options.Visuals.ESP.Players.Radar.Enabled, false, XorStr("esp_radar_enabled"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.ShowPlayers, true, XorStr("esp_radar_showplayers"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.ShowNPCs, false, XorStr("esp_radar_shownpcs"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.ShowVehicles, false, XorStr("esp_radar_showvehicles"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.ShowNames, false, XorStr("esp_radar_shownames"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.CircleStyle, true, XorStr("esp_radar_circlestyle"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.ShowWaves, true, XorStr("esp_radar_showwaves"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.AnimateWaves, true, XorStr("esp_radar_animatewaves"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.Size, 200, XorStr("esp_radar_size"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.Range, 150, XorStr("esp_radar_range"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.PosX, 20.0f, XorStr("esp_radar_posx"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.PosY, 20.0f, XorStr("esp_radar_posy"));

		SetupItem(&g_Options.Visuals.ESP.Players.Radar.BackgroundColor[0], 0.07f, XorStr("esp_radar_bgcol0"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.BackgroundColor[1], 0.07f, XorStr("esp_radar_bgcol1"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.BackgroundColor[2], 0.08f, XorStr("esp_radar_bgcol2"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.BackgroundColor[3], 0.8f, XorStr("esp_radar_bgcol3"));

		SetupItem(&g_Options.Visuals.ESP.Players.Radar.BorderColor[0], 0.7f, XorStr("esp_radar_brdcol0"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.BorderColor[1], 0.0f, XorStr("esp_radar_brdcol1"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.BorderColor[2], 1.0f, XorStr("esp_radar_brdcol2"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.BorderColor[3], 1.0f, XorStr("esp_radar_brdcol3"));

		SetupItem(&g_Options.Visuals.ESP.Players.Radar.EnemyColor[0], 1.0f, XorStr("esp_radar_enmycol0"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.EnemyColor[1], 0.0f, XorStr("esp_radar_enmycol1"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.EnemyColor[2], 0.0f, XorStr("esp_radar_enmycol2"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.EnemyColor[3], 1.0f, XorStr("esp_radar_enmycol3"));

		SetupItem(&g_Options.Visuals.ESP.Players.Radar.FriendColor[0], 0.0f, XorStr("esp_radar_frndcol0"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.FriendColor[1], 1.0f, XorStr("esp_radar_frndcol1"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.FriendColor[2], 0.0f, XorStr("esp_radar_frndcol2"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.FriendColor[3], 1.0f, XorStr("esp_radar_frndcol3"));

		SetupItem(&g_Options.Visuals.ESP.Players.Radar.VehicleColor[0], 0.0f, XorStr("esp_radar_vehcol0"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.VehicleColor[1], 0.5f, XorStr("esp_radar_vehcol1"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.VehicleColor[2], 1.0f, XorStr("esp_radar_vehcol2"));
		SetupItem(&g_Options.Visuals.ESP.Players.Radar.VehicleColor[3], 1.0f, XorStr("esp_radar_vehcol3"));

		SetupItem(&g_Options.Visuals.ESP.Players.Aura.Enabled, false, XorStr("esp_aura_enabled"));
		SetupItem(&g_Options.Visuals.ESP.Players.Aura.Hitbox, 1, XorStr("esp_aura_hitbox"));
		SetupItem(&g_Options.Visuals.ESP.Players.Aura.Radius, 100.0f, XorStr("esp_aura_radius"));
		SetupItem(&g_Options.Visuals.ESP.Players.Aura.RingSize, 0.8f, XorStr("esp_aura_ringsize"));
		SetupItem(&g_Options.Visuals.ESP.Players.Aura.ArrowSize, 0.10f, XorStr("esp_aura_arrowsize"));
		SetupItem(&g_Options.Visuals.ESP.Players.Aura.Color[0], 0.7f, XorStr("esp_aura_col0"));
		SetupItem(&g_Options.Visuals.ESP.Players.Aura.Color[1], 0.0f, XorStr("esp_aura_col1"));
		SetupItem(&g_Options.Visuals.ESP.Players.Aura.Color[2], 1.0f, XorStr("esp_aura_col2"));
		SetupItem(&g_Options.Visuals.ESP.Players.Aura.Color[3], 1.0f, XorStr("esp_aura_col3"));

		SetupItem(&g_Options.Visuals.ESP.Vehicles.Enabled, false, XorStr("esp_veh_enabled"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.IgnoreOccupiedVehicles, false, XorStr("esp_veh_ignoreoccupied"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.Marker, false, XorStr("esp_veh_marker"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.Distance, false, XorStr("esp_veh_dist"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.Model, false, XorStr("esp_veh_model"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.Box, false, XorStr("esp_veh_box"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.Box3D, false, XorStr("esp_veh_box3d"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.HealthBar, false, XorStr("esp_veh_health"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.SnapLines, false, XorStr("esp_veh_snap"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.RenderDistance, 600, XorStr("esp_veh_renderdist"));

		SetupItem(&g_Options.Visuals.ESP.Vehicles.TextColor[0], 1.f, XorStr("esp_veh_textcol0"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.TextColor[1], 1.f, XorStr("esp_veh_textcol1"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.TextColor[2], 1.f, XorStr("esp_veh_textcol2"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.TextColor[3], 1.f, XorStr("esp_veh_textcol3"));

		SetupItem(&g_Options.Visuals.ESP.Vehicles.MarkerColor[0], 1.f, XorStr("esp_veh_markercol0"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.MarkerColor[1], 0.f, XorStr("esp_veh_markercol1"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.MarkerColor[2], 0.f, XorStr("esp_veh_markercol2"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.MarkerColor[3], 1.f, XorStr("esp_veh_markercol3"));

		SetupItem(&g_Options.Visuals.ESP.Vehicles.BoxColor[0], 1.f, XorStr("esp_veh_boxcol0"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.BoxColor[1], 1.f, XorStr("esp_veh_boxcol1"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.BoxColor[2], 1.f, XorStr("esp_veh_boxcol2"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.BoxColor[3], 1.f, XorStr("esp_veh_boxcol3"));

		SetupItem(&g_Options.Visuals.ESP.Vehicles.SnapLinesColor[0], 1.f, XorStr("esp_veh_snapcol0"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.SnapLinesColor[1], 1.f, XorStr("esp_veh_snapcol1"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.SnapLinesColor[2], 1.f, XorStr("esp_veh_snapcol2"));
		SetupItem(&g_Options.Visuals.ESP.Vehicles.SnapLinesColor[3], 1.f, XorStr("esp_veh_snapcol3"));

		SetupItem(&g_Options.Misc.Screen.ShowAimbotFov, false, XorStr("misc_screen_showabtfov"));
		SetupItem(&g_Options.Misc.Screen.ShowSilentAimFov, false, XorStr("misc_screen_showslitfov"));
		SetupItem(&g_Options.Misc.Screen.AimbotFovColor[0], 1.f, XorStr("misc_screen_abtfovcol0"));
		SetupItem(&g_Options.Misc.Screen.AimbotFovColor[1], 1.f, XorStr("misc_screen_abtfovcol1"));
		SetupItem(&g_Options.Misc.Screen.AimbotFovColor[2], 1.f, XorStr("misc_screen_abtfovcol2"));
		SetupItem(&g_Options.Misc.Screen.AimbotFovColor[3], 1.f, XorStr("misc_screen_abtfovcol3"));
		SetupItem(&g_Options.Misc.Screen.SilentFovColor[0], 1.f, XorStr("misc_screen_sltfovcol0"));
		SetupItem(&g_Options.Misc.Screen.SilentFovColor[1], 1.f, XorStr("misc_screen_sltfovcol1"));
		SetupItem(&g_Options.Misc.Screen.SilentFovColor[2], 1.f, XorStr("misc_screen_sltfovcol2"));
		SetupItem(&g_Options.Misc.Screen.SilentFovColor[3], 1.f, XorStr("misc_screen_sltfovcol3"));

		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.Shrink, false, XorStr("explit_localpl_shrink"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.Invencible, false, XorStr("explit_localpl_invencible"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.InvencibleBind, 0, XorStr("explit_localpl_invenciblebind"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.ModifySpeed, 1.f, XorStr("explit_localpl_modsped"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.InfiniteCombatRoll, false, XorStr("explit_localpl_infcombatrol"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.InfiniteStamina, false, XorStr("explit_localpl_infstamina"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.RemoveCollisions, false, XorStr("explit_localpl_remcolis"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.SeatBelt, false, XorStr("explit_localpl_seatbelt"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.NoRagdoll, false, XorStr("explit_localpl_noragdoll"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.OverrideCamDistance, false, XorStr("explit_localpl_orcamdist"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.CamDistance, 0.f, XorStr("explit_localpl_camdist"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.SuperJump, false, XorStr("explit_localpl_superj"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.BoomFist, false, XorStr("explit_localpl_boomfist"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.Noclip, false, XorStr("explit_localpl_noclip"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.NoclipKey, 0, XorStr("explit_localpl_noclipk"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.NoclipKeyState, 0, XorStr("explit_localpl_noclipks"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.NoclipModifier, 0, XorStr("explit_localpl_noclipmod"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.SoloSession, false, XorStr("explit_localpl_solosess"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.SemiSoloSession, false, XorStr("explit_localpl_semisolosess"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.SemiGodmode, false, XorStr("explit_localpl_semigodmode"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.Absorption, false, XorStr("explit_localpl_absorption"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.AbsorptionAmount, 50.0f, XorStr("explit_localpl_absorptionamount"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.NoClipSpeed, 150.f, XorStr("explit_localpl_noclipspeed"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.Freecam, false, XorStr("explit_localpl_freecam"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.FreecamSpeed, 1.f, XorStr("explit_localpl_freecamspd"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.ForceWeaponWheel, false, XorStr("explit_localpl_forcewepwheel"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.ModifySwimSpeed, false, XorStr("explit_localpl_modswim"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.SwimSpeed, 1.f, XorStr("explit_localpl_swmsped"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.OverrideFov, false, XorStr("explit_localpl_overridefov"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.FovValue, 0.f, XorStr("explit_localpl_fovval"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.SpeedHack, false, XorStr("explit_localpl_speedhack"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.PreventAnimations, false, XorStr("explit_localpl_prevanim"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.Invisible, false, XorStr("explit_localpl_invis"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.ForcedAim, false, XorStr("explit_localpl_forcedaim"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.ForcedAimKey, 0, XorStr("explit_localpl_forcedaimk"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.ForcedAimKeyState, 0, XorStr("explit_localpl_forcedaimks"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.BeastJump, false, XorStr("explit_localpl_beastjump"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.FireAmmo, false, XorStr("explit_localpl_fireammo"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.ExplosiveAmmo, false, XorStr("explit_localpl_explammo"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.StealVehicle, false, XorStr("explit_localpl_stealveh"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.Antiaim, false, XorStr("explit_localpl_antiaim"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.TpWayKey, 0, XorStr("explit_localpl_tpwayk"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.TpWayKeyState, 0, XorStr("explit_localpl_tpwayks"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.CorrerAlgemado, false, XorStr("explit_localpl_coralgem"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.PeekAssistEnabled, false, XorStr("explit_localpl_pkassist"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.SavePeekPositionKey, 0, XorStr("explit_localpl_svpkk"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.SavePeekPositionKeyState, 0, XorStr("explit_localpl_svpkks"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.TeleportToPeekPositionKey, 0, XorStr("explit_localpl_tppkk"));
		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.TeleportToPeekPositionKeyState, 0, XorStr("explit_localpl_tppkks"));

		SetupItem(&g_Options.Misc.Exploits.LocalPlayer.PlayerInteractionWheel.Enabled, false, XorStr("explit_localpl_piw_enabled"));

		SetupItem(&g_Options.Misc.Exploits.Vehicle.GodMode, false, XorStr("explit_veh_god"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.MagnetVehicle, false, XorStr("explit_veh_magnet"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.JumpingCar, false, XorStr("explit_veh_jump"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.RocketBoost, false, XorStr("explit_veh_rocket"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.Ramp, false, XorStr("explit_veh_ramp"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.Parachute, false, XorStr("explit_veh_parachute"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.Tank, false, XorStr("explit_veh_tank"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.ExplodeOnImpact, false, XorStr("explit_veh_expimp"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.UnlockCar, false, XorStr("explit_veh_unlockcar"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.PullVehicle, false, XorStr("explit_veh_pullveh"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.ShowLockUnlock, false, XorStr("explit_veh_showlock"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.VehicleInteractionWheel, false, XorStr("explit_veh_intwheel"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.TankMode, false, XorStr("explit_veh_tankmode"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.AutoFix, false, XorStr("explit_veh_autofix"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.EngineFix, false, XorStr("explit_veh_enginefix"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.PetrolTankFix, false, XorStr("explit_veh_petrolfix"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.OilTankFix, false, XorStr("explit_veh_oilfix"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.WaterTankFix, false, XorStr("explit_veh_waterfix"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.NeverExplode, false, XorStr("explit_veh_neverexplode"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.Jump, false, XorStr("explit_veh_jump_key"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.Rocket, false, XorStr("explit_veh_rocket_key"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.Fly, false, XorStr("explit_veh_fly"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.FlySpeed, 1.f, XorStr("explit_veh_flyspeed"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.CustomColor, false, XorStr("explit_veh_custcol"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.PrimaryColor[0], 0.f, XorStr("explit_veh_pricol0"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.PrimaryColor[1], 0.f, XorStr("explit_veh_pricol1"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.PrimaryColor[2], 0.f, XorStr("explit_veh_pricol2"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.SecondaryColor[0], 0.f, XorStr("explit_veh_seccol0"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.SecondaryColor[1], 0.f, XorStr("explit_veh_seccol1"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.SecondaryColor[2], 0.f, XorStr("explit_veh_seccol2"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.SuperHandling, false, XorStr("explit_veh_suphand"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.ModifyAcceleration, false, XorStr("explit_veh_modacc"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.AccelerationValue, 1.f, XorStr("explit_veh_accval"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.ModifyMinTraction, false, XorStr("explit_veh_modmintrac"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.MinTractionValue, 1.f, XorStr("explit_veh_mintracval"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.ModifyMaxTraction, false, XorStr("explit_veh_modmaxtrac"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.MaxTractionValue, 1.f, XorStr("explit_veh_maxtracval"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.RemoveDeformation, false, XorStr("explit_veh_remdef"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.ModifyCameraDistance, false, XorStr("explit_veh_modcamdist"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.CameraDistanceValue, 1.f, XorStr("explit_veh_camdistval"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.ModifyGravity, false, XorStr("explit_veh_modgrav"));
		SetupItem(&g_Options.Misc.Exploits.Vehicle.GravityValue, 9.8f, XorStr("explit_veh_gravval"));

		SetupItem(&g_Options.Misc.Exploits.Weapon.ExplosiveAmmo, false, XorStr("explit_wep_expammo"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.RemoveSpread, false, XorStr("explit_wep_remspread"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.RemoveRecoil, false, XorStr("explit_wep_remrec"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.RapidFire, false, XorStr("explit_wep_rapidfire"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.DoubleShot, false, XorStr("explit_wep_doubleshot"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.DamageBoost, false, XorStr("explit_wep_damageboost"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.DamageBoostAmount, 1.0f, XorStr("explit_wep_damageboostamount"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.SafeDamageBoost, false, XorStr("explit_wep_safedamageboost"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.SafeDamageBoostAmount, 1.0f, XorStr("explit_wep_safedamageboostamount"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.NoReload, false, XorStr("explit_wep_norel"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.InfiniteAmmo, false, XorStr("explit_wep_infammo"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.EnableWeaponSize, false, XorStr("explit_wep_enwepsiz"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.WeaponSize, 1.f, XorStr("explit_wep_wepsiz"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.EnableRange, false, XorStr("explit_wep_enran"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.Range, 250.f, XorStr("explit_wep_ran"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.EnableBulletSpeed, false, XorStr("explit_wep_enbulspd"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.BulletSpeed, 1000.f, XorStr("explit_wep_bulspd"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.EnableBulletsBatch, false, XorStr("explit_wep_enbulbatch"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.BulletsBatch, 1, XorStr("explit_wep_bulbatch"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.EnableWeaponFov, false, XorStr("explit_wep_enwepfov"));
		SetupItem(&g_Options.Misc.Exploits.Weapon.WeaponFov, 1.0f, XorStr("explit_wep_wepfov"));

		SetupItem(&g_Options.General.WaterMark, true, XorStr("gen_wtmark"));
		SetupItem(&g_Options.General.CaptureBypass, true, XorStr("gen_capbypass"));
		SetupItem(&g_Options.General.ThreadDelay, 1, XorStr("gen_thdelay"));
		SetupItem(&g_Options.General.Language, 0, XorStr("gen_lang"));
		SetupItem(&g_Options.General.FontEspStyle, 0, XorStr("gen_fontesp"));
		SetupItem(&g_Options.General.MenuKey, 0x2D, XorStr("gen_menukey"));
		SetupItem(&g_Options.General.MenuKeyState, 0, XorStr("gen_menukeystate"));
		SetupItem(&g_Options.General.BindList, true, XorStr("gen_bindlist"));
		SetupItem(&g_Options.General.AdminList, true, XorStr("gen_adminlist"));
		SetupItem(&g_Options.General.FontLetterCase, 0, XorStr("gen_fontcase"));
		SetupItem(&g_Options.General.FontHighlight, 0, XorStr("gen_fonthighlight"));
		SetupItem(&g_Options.General.FontHeight, 0.f, XorStr("gen_fontheight"));
	}

	void ConfigManager::LoadAutoConfigSettings()
	{
		AutoLoadEnabled = false;
		AutoLoadConfigName.clear();

		std::string finalPath = ConfigPath + XorStr("autoload.json");
		std::ifstream file(finalPath);
		if (!file.is_open()) return;

		nlohmann::json j;
		try { file >> j; }
		catch (...) { return; }

		try
		{
			if (j.contains(XorStr("enabled"))) AutoLoadEnabled = j[XorStr("enabled")].get<bool>();
			if (j.contains(XorStr("config"))) AutoLoadConfigName = j[XorStr("config")].get<std::string>();
		}
		catch (...) {}
	}

	void ConfigManager::SaveAutoConfigSettings()
	{
		std::string finalPath = ConfigPath + XorStr("autoload.json");

		nlohmann::json j;
		j[XorStr("enabled")] = AutoLoadEnabled;
		j[XorStr("config")] = AutoLoadConfigName;

		std::ofstream file(finalPath);
		if (!file.is_open()) return;
		file << j.dump(4);
		file.close();
	}

	void ConfigManager::RefreshConfigs()
	{
		ConfigList.clear();
		for (const auto& entry : std::filesystem::directory_iterator(ConfigPath))
		{
			if (entry.path().extension() == XorStr(".json"))
			{
				std::string filename = entry.path().filename().string();
				if (filename == XorStr("autoload.json") || filename == XorStr("login.json"))
					continue;
				ConfigList.push_back(filename.substr(0, filename.size() - 5));
			}
		}
	}

	void ConfigManager::CreateConfig(const std::string& name)
	{
		if (name.empty()) return;
		std::string finalPath = ConfigPath + name + XorStr(".json");
		std::ofstream file(finalPath);
		if (file.is_open()) file.close();
		RefreshConfigs();
		SaveConfig(name);
	}

	void ConfigManager::SaveConfig(const std::string& name)
	{
		std::string finalPath = ConfigPath + name + XorStr(".json");
		nlohmann::json allJson;
		std::set<std::string> seenItems;

		for (auto it : Items)
		{
			if (seenItems.count(it->Name) > 0) continue;

			nlohmann::json j;
			j[XorStr("name")] = it->Name;
			j[XorStr("type")] = it->Type;

			if (!it->Type.compare(XorStr("int")))
				j[XorStr("value")] = (int)*(int*)it->Pointer;
			else if (!it->Type.compare(XorStr("float")))
				j[XorStr("value")] = (float)*(float*)it->Pointer;
			else if (!it->Type.compare(XorStr("bool")))
				j[XorStr("value")] = (bool)*(bool*)it->Pointer;

			allJson.push_back(j);
			seenItems.insert(it->Name);
		}

		std::ofstream file(finalPath);
		if (file.is_open())
		{
			file << allJson.dump(4);
			file.close();
		}
	}

	void ConfigManager::LoadConfig(const std::string& name)
	{
		std::string finalPath = ConfigPath + name + XorStr(".json");
		std::ifstream file(finalPath);
		if (!file.is_open()) return;

		nlohmann::json allJson;
		try { file >> allJson; }
		catch (...) { return; }
		if (!allJson.is_array()) return;

		static auto find_item = [](std::vector<CConfigItem*> items, std::string name) -> CConfigItem*
			{
				for (int i = 0; i < (int)items.size(); i++)
					if (!items[i]->Name.compare(name))
						return items[i];
				return nullptr;
			};

		for (auto it = allJson.begin(); it != allJson.end(); ++it)
		{
			nlohmann::json j = *it;
			if (!j.is_object()) continue;
			if (!j.contains(XorStr("name")) || !j.contains(XorStr("type")) || !j.contains(XorStr("value"))) continue;

			std::string itemName;
			std::string itemType;
			try
			{
				itemName = j[XorStr("name")].get<std::string>();
				itemType = j[XorStr("type")].get<std::string>();
			}
			catch (...)
			{
				continue;
			}

			auto item = find_item(Items, itemName);

			if (item)
			{
				try
				{
					if (!itemType.compare(XorStr("int")))
						*(int*)item->Pointer = j[XorStr("value")].get<int>();
					else if (!itemType.compare(XorStr("float")))
						*(float*)item->Pointer = j[XorStr("value")].get<float>();
					else if (!itemType.compare(XorStr("bool")))
						*(bool*)item->Pointer = j[XorStr("value")].get<bool>();
				}
				catch (...) {}
			}
		}
	}

	void ConfigManager::DeleteConfig(const std::string& name)
	{
		std::string finalPath = ConfigPath + name + XorStr(".json");
		if (std::filesystem::exists(finalPath))
			std::filesystem::remove(finalPath);
		RefreshConfigs();
	}
}
