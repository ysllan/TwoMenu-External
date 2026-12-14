#include "Assets.hpp"
#include "Assets/ImagesBytes.hpp"
#include "Assets/WeaponImages.hpp"
#include "Assets/LoginImage.hpp"
#include "Assets/GhostfaceAvatar.hpp" // TWO MENU: imagem Ghostface local
#include "Assets/SidebarLogo.hpp"
#include <Framework/Render/Assets/Custom.hpp>
#include <Dependencies/ImGui/imgui_freetype.h>

namespace Framework
{
    void Assets::Initialize(ID3D11Device* Device)
    {
        ImGuiIO& io = ImGui::GetIO();

        InterBlack14 = io.Fonts->AddFontFromMemoryCompressedTTF(InterBlack_compressed_data, InterBlack_compressed_size, 12);
        InterBold12 = io.Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 12);
        InterMedium12 = io.Fonts->AddFontFromMemoryCompressedTTF(InterMedium_compressed_data, InterMedium_compressed_size, 12);
        InterMedium14 = io.Fonts->AddFontFromMemoryCompressedTTF(InterMedium_compressed_data, InterMedium_compressed_size, 14);
        InterMedium16 = io.Fonts->AddFontFromMemoryCompressedTTF(InterMedium_compressed_data, InterMedium_compressed_size, 16);

        InterBlack = io.Fonts->AddFontFromMemoryCompressedTTF(InterBlack_compressed_data, InterBlack_compressed_size, 14);
        InterBold = io.Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 15);
        InterBold28 = io.Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 28);
        InterBold12 = io.Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 12);
        InterExtraBold = io.Fonts->AddFontFromMemoryCompressedTTF(InterExtraBold_compressed_data, InterExtraBold_compressed_size, 14);
        InterExtraLight = io.Fonts->AddFontFromMemoryCompressedTTF(InterExtraLight_compressed_data, InterExtraLight_compressed_size, 14);
        InterLight = io.Fonts->AddFontFromMemoryCompressedTTF(InterLight_compressed_data, InterLight_compressed_size, 16);
        InterMedium = io.Fonts->AddFontFromMemoryCompressedTTF(InterMedium_compressed_data, InterMedium_compressed_size, 16);
        InterRegular = io.Fonts->AddFontFromMemoryCompressedTTF(InterRegular_compressed_data, InterRegular_compressed_size, 14);
        InterSemiBold = io.Fonts->AddFontFromMemoryCompressedTTF(InterSemiBold_compressed_data, InterSemiBold_compressed_size, 16);
        InterThin = io.Fonts->AddFontFromMemoryCompressedTTF(InterThin_compressed_data, InterThin_compressed_size, 14);

        ImFontConfig FontAwesomeConfig;
        static const ImWchar FontAwesomeRanges[] = { ICON_MIN_FA, ICON_MAX_FA, 0 };
        static const ImWchar FontAwesomeRangesBrands[] = { ICON_MIN_FAB, ICON_MAX_FAB, 0 };

        DefaultESPFont = io.Fonts->AddFontFromMemoryTTF(NeverloseFontData, sizeof(NeverloseFontData), 12.f, 0, io.Fonts->GetGlyphRangesCyrillic());
        SmallFonts = io.Fonts->AddFontFromMemoryTTF(PixelMixData, sizeof(PixelMixData), 10.f, 0, io.Fonts->GetGlyphRangesCyrillic());

        EspFont = DefaultESPFont;

        FontAwesomeRegular = io.Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Regular_compressed_data, FontAwesome6Regular_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeSolid = io.Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Solid_compressed_data, FontAwesome6Solid_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeSolid14 = io.Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Solid_compressed_data, FontAwesome6Solid_compressed_size, 14.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeBrands = io.Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Brands_compressed_data, FontAwesome6Brands_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRangesBrands);

        auto LoadHighQualityTexture = [&](unsigned char* bytes, size_t size, ID3D11ShaderResourceView** tex) {
            if (!bytes || size <= 0) return;

            D3DX11_IMAGE_LOAD_INFO loadInfo;
            ZeroMemory(&loadInfo, sizeof(loadInfo));
            loadInfo.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            loadInfo.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            loadInfo.Filter = D3DX11_FILTER_BOX | D3DX11_FILTER_SRGB; // Box filter é mais nítido para downscaling
            loadInfo.MipFilter = D3DX11_FILTER_BOX;
            loadInfo.MipLevels = 0; 

            D3DX11CreateShaderResourceViewFromMemory(Device, bytes, size, &loadInfo, NULL, tex, NULL);
        };

        LoadHighQualityTexture(LogoRawBytes, sizeof(LogoRawBytes), &LogoAimlock);
        
        // Substitui somente o avatar do painel lateral. Sem rede e sem arquivo externo.
        LoadHighQualityTexture(GhostfaceAvatarPng, sizeof(GhostfaceAvatarPng), &ProfileAvatar);
        LoadHighQualityTexture(SidebarLogoPng, sizeof(SidebarLogoPng), &SidebarLogo);

        // Load Weapon Textures
        auto LoadWeapon = [&](unsigned char* bytes, size_t size, ID3D11ShaderResourceView** tex) {
            if (bytes && size > 0)
                D3DX11CreateShaderResourceViewFromMemory(Device, bytes, size, NULL, NULL, tex, NULL);
        };

        // Note: These will only load if the user pastes the bytes into WeaponImages.hpp
        using namespace FiveM_Weapons;
        LoadWeapon(weapon_advancedrifle, sizeof(weapon_advancedrifle), &Assets::weapon_advancedrifle_tex);
        LoadWeapon(weapon_appistol, sizeof(weapon_appistol), &Assets::weapon_appistol_tex);
        LoadWeapon(weapon_assaultrifle, sizeof(weapon_assaultrifle), &Assets::weapon_assaultrifle_tex);
        LoadWeapon(weapon_assaultrifle_mk2, sizeof(weapon_assaultrifle_mk2), &Assets::weapon_assaultrifle_mk2_tex);
        LoadWeapon(weapon_assaultshotgun, sizeof(weapon_assaultshotgun), &Assets::weapon_assaultshotgun_tex);
        LoadWeapon(weapon_assaultsmg, sizeof(weapon_assaultsmg), &Assets::weapon_assaultsmg_tex);
        LoadWeapon(weapon_autoshotgun, sizeof(weapon_autoshotgun), &Assets::weapon_autoshotgun_tex);
        LoadWeapon(weapon_bat, sizeof(weapon_bat), &Assets::weapon_bat_tex);
        LoadWeapon(weapon_battleaxe, sizeof(weapon_battleaxe), &Assets::weapon_battleaxe_tex);
        LoadWeapon(weapon_bottle, sizeof(weapon_bottle), &Assets::weapon_bottle_tex);
        LoadWeapon(weapon_bullpuprifle, sizeof(weapon_bullpuprifle), &Assets::weapon_bullpuprifle_tex);
        LoadWeapon(weapon_bullpuprifle_mk2, sizeof(weapon_bullpuprifle_mk2), &Assets::weapon_bullpuprifle_mk2_tex);
        LoadWeapon(weapon_bullpupshotgun, sizeof(weapon_bullpupshotgun), &Assets::weapon_bullpupshotgun_tex);
        LoadWeapon(weapon_bzgas, sizeof(weapon_bzgas), &Assets::weapon_bzgas_tex);
        LoadWeapon(weapon_carbinerifle, sizeof(weapon_carbinerifle), &Assets::weapon_carbinerifle_tex);
        LoadWeapon(weapon_carbinerifle_mk2, sizeof(weapon_carbinerifle_mk2), &Assets::weapon_carbinerifle_mk2_tex);
        LoadWeapon(weapon_ceramicpistol, sizeof(weapon_ceramicpistol), &Assets::weapon_ceramicpistol_tex);
        LoadWeapon(weapon_combatmg, sizeof(weapon_combatmg), &Assets::weapon_combatmg_tex);
        LoadWeapon(weapon_combatmg_mk2, sizeof(weapon_combatmg_mk2), &Assets::weapon_combatmg_mk2_tex);
        LoadWeapon(weapon_combatpdw, sizeof(weapon_combatpdw), &Assets::weapon_combatpdw_tex);
        LoadWeapon(weapon_combatpistol, sizeof(weapon_combatpistol), &Assets::weapon_combatpistol_tex);
        LoadWeapon(weapon_combatshotgun, sizeof(weapon_combatshotgun), &Assets::weapon_combatshotgun_tex);
        LoadWeapon(weapon_compactlauncher, sizeof(weapon_compactlauncher), &Assets::weapon_compactlauncher_tex);
        LoadWeapon(weapon_compactrifle, sizeof(weapon_compactrifle), &Assets::weapon_compactrifle_tex);
        LoadWeapon(weapon_crowbar, sizeof(weapon_crowbar), &Assets::weapon_crowbar_tex);
        LoadWeapon(weapon_dagger, sizeof(weapon_dagger), &Assets::weapon_dagger_tex);
        LoadWeapon(weapon_dbshotgun, sizeof(weapon_dbshotgun), &Assets::weapon_dbshotgun_tex);
        LoadWeapon(weapon_doubleaction, sizeof(weapon_doubleaction), &Assets::weapon_doubleaction_tex);
        LoadWeapon(weapon_fireextinguisher, sizeof(weapon_fireextinguisher), &Assets::weapon_fireextinguisher_tex);
        LoadWeapon(weapon_firework, sizeof(weapon_firework), &Assets::weapon_firework_tex);
        LoadWeapon(weapon_flare, sizeof(weapon_flare), &Assets::weapon_flare_tex);
        LoadWeapon(weapon_flaregun, sizeof(weapon_flaregun), &Assets::weapon_flaregun_tex);
        LoadWeapon(weapon_flashlight, sizeof(weapon_flashlight), &Assets::weapon_flashlight_tex);
        LoadWeapon(weapon_gadgetpistol, sizeof(weapon_gadgetpistol), &Assets::weapon_gadgetpistol_tex);
        LoadWeapon(weapon_golfclub, sizeof(weapon_golfclub), &Assets::weapon_golfclub_tex);
        LoadWeapon(weapon_grenade, sizeof(weapon_grenade), &Assets::weapon_grenade_tex);
        LoadWeapon(weapon_grenadelauncher, sizeof(weapon_grenadelauncher), &Assets::weapon_grenadelauncher_tex);
        LoadWeapon(weapon_grenadelauncher_smoke, sizeof(weapon_grenadelauncher_smoke), &Assets::weapon_grenadelauncher_smoke_tex);
        LoadWeapon(weapon_gusenberg, sizeof(weapon_gusenberg), &Assets::weapon_gusenberg_tex);
        LoadWeapon(weapon_hammer, sizeof(weapon_hammer), &Assets::weapon_hammer_tex);
        LoadWeapon(weapon_hatchet, sizeof(weapon_hatchet), &Assets::weapon_hatchet_tex);
        LoadWeapon(weapon_hazardcan, sizeof(weapon_hazardcan), &Assets::weapon_hazardcan_tex);
        LoadWeapon(weapon_heavypistol, sizeof(weapon_heavypistol), &Assets::weapon_heavypistol_tex);
        LoadWeapon(weapon_heavyshotgun, sizeof(weapon_heavyshotgun), &Assets::weapon_heavyshotgun_tex);
        LoadWeapon(weapon_heavysniper, sizeof(weapon_heavysniper), &Assets::weapon_heavysniper_tex);
        LoadWeapon(weapon_hominglauncher, sizeof(weapon_hominglauncher), &Assets::weapon_hominglauncher_tex);
        LoadWeapon(weapon_knife, sizeof(weapon_knife), &Assets::weapon_knife_tex);
        LoadWeapon(weapon_knuckle, sizeof(weapon_knuckle), &Assets::weapon_knuckle_tex);
        LoadWeapon(weapon_machete, sizeof(weapon_machete), &Assets::weapon_machete_tex);
        LoadWeapon(weapon_machinepistol, sizeof(weapon_machinepistol), &Assets::weapon_machinepistol_tex);
        LoadWeapon(weapon_marksmanpistol, sizeof(weapon_marksmanpistol), &Assets::weapon_marksmanpistol_tex);
        LoadWeapon(weapon_marksmanrifle, sizeof(weapon_marksmanrifle), &Assets::weapon_marksmanrifle_tex);
        LoadWeapon(weapon_marksmanrifle_mk2, sizeof(weapon_marksmanrifle_mk2), &Assets::weapon_marksmanrifle_mk2_tex);
        LoadWeapon(weapon_mg, sizeof(weapon_mg), &Assets::weapon_mg_tex);
        LoadWeapon(weapon_microsmg, sizeof(weapon_microsmg), &Assets::weapon_microsmg_tex);
        LoadWeapon(weapon_minigun, sizeof(weapon_minigun), &Assets::weapon_minigun_tex);
        LoadWeapon(weapon_minismg, sizeof(weapon_minismg), &Assets::weapon_minismg_tex);
        LoadWeapon(weapon_molotov, sizeof(weapon_molotov), &Assets::weapon_molotov_tex);
        LoadWeapon(weapon_musket, sizeof(weapon_musket), &Assets::weapon_musket_tex);
        LoadWeapon(weapon_navyrevolver, sizeof(weapon_navyrevolver), &Assets::weapon_navyrevolver_tex);
        LoadWeapon(weapon_nightstick, sizeof(weapon_nightstick), &Assets::weapon_nightstick_tex);
        LoadWeapon(weapon_pipebomb, sizeof(weapon_pipebomb), &Assets::weapon_pipebomb_tex);
        LoadWeapon(weapon_pistol, sizeof(weapon_pistol), &Assets::weapon_pistol_tex);
        LoadWeapon(weapon_pistol_mk2, sizeof(weapon_pistol_mk2), &Assets::weapon_pistol_mk2_tex);
        LoadWeapon(weapon_pistol50, sizeof(weapon_pistol50), &Assets::weapon_pistol50_tex);
        LoadWeapon(weapon_poolcue, sizeof(weapon_poolcue), &Assets::weapon_poolcue_tex);
        LoadWeapon(weapon_proxmine, sizeof(weapon_proxmine), &Assets::weapon_proxmine_tex);
        LoadWeapon(weapon_pumpshotgun, sizeof(weapon_pumpshotgun), &Assets::weapon_pumpshotgun_tex);
        LoadWeapon(weapon_pumpshotgun_mk2, sizeof(weapon_pumpshotgun_mk2), &Assets::weapon_pumpshotgun_mk2_tex);
        LoadWeapon(weapon_railgun, sizeof(weapon_railgun), &Assets::weapon_railgun_tex);
        LoadWeapon(weapon_revolver, sizeof(weapon_revolver), &Assets::weapon_revolver_tex);
        LoadWeapon(weapon_revolver_mk2, sizeof(weapon_revolver_mk2), &Assets::weapon_revolver_mk2_tex);
        LoadWeapon(weapon_rpg, sizeof(weapon_rpg), &Assets::weapon_rpg_tex);
        LoadWeapon(weapon_sawnoffshotgun, sizeof(weapon_sawnoffshotgun), &Assets::weapon_sawnoffshotgun_tex);
        LoadWeapon(weapon_smg, sizeof(weapon_smg), &Assets::weapon_smg_tex);
        LoadWeapon(weapon_smg_mk2, sizeof(weapon_smg_mk2), &Assets::weapon_smg_mk2_tex);
        LoadWeapon(weapon_sniperrifle, sizeof(weapon_sniperrifle), &Assets::weapon_sniperrifle_tex);
        LoadWeapon(weapon_snspistol, sizeof(weapon_snspistol), &Assets::weapon_snspistol_tex);
        LoadWeapon(weapon_snspistol_mk2, sizeof(weapon_snspistol_mk2), &Assets::weapon_snspistol_mk2_tex);
        LoadWeapon(weapon_specialcarbine, sizeof(weapon_specialcarbine), &Assets::weapon_specialcarbine_tex);
        LoadWeapon(weapon_specialcarbine_mk2, sizeof(weapon_specialcarbine_mk2), &Assets::weapon_specialcarbine_mk2_tex);
        LoadWeapon(weapon_stungun, sizeof(weapon_stungun), &Assets::weapon_stungun_tex);
        LoadWeapon(weapon_switchblade, sizeof(weapon_switchblade), &Assets::weapon_switchblade_tex);
        // LoadWeapon(weapon_teargas, sizeof(weapon_teargas), &Assets::weapon_teargas_tex); // Missing bytes
        // LoadWeapon(weapon_tripleaction, sizeof(weapon_tripleaction), &Assets::weapon_tripleaction_tex); // Missing bytes
        LoadWeapon(weapon_vintagepistol, sizeof(weapon_vintagepistol), &Assets::weapon_vintagepistol_tex);
        LoadWeapon(weapon_wrench, sizeof(weapon_wrench), &Assets::weapon_wrench_tex);
         LoadWeapon(gadget_parachute, sizeof(gadget_parachute), &Assets::gadget_parachute_tex);
         LoadWeapon(weapon_ball, sizeof(weapon_ball), &Assets::weapon_ball_tex);

         LoadWeapon(weapon_stone_hatchet, sizeof(weapon_stone_hatchet), &Assets::weapon_stone_hatchet_tex);
         LoadWeapon(weapon_raypistol, sizeof(weapon_raypistol), &Assets::weapon_raypistol_tex);
         LoadWeapon(weapon_raycarbine, sizeof(weapon_raycarbine), &Assets::weapon_raycarbine_tex);
         LoadWeapon(weapon_rayminigun, sizeof(weapon_rayminigun), &Assets::weapon_rayminigun_tex);
         LoadWeapon(weapon_smokegrenade, sizeof(weapon_smokegrenade), &Assets::weapon_smokegrenade_tex);
         LoadWeapon(weapon_snowball, sizeof(weapon_snowball), &Assets::weapon_snowball_tex);
         LoadWeapon(weapon_unarmed, sizeof(weapon_unarmed), &Assets::weapon_unarmed_tex);
         LoadWeapon(weapon_militaryrifle, sizeof(weapon_militaryrifle), &Assets::weapon_militaryrifle_tex);
         LoadWeapon(weapon_petrolcan, sizeof(weapon_petrolcan), &Assets::weapon_petrolcan_tex);
         LoadWeapon(weapon_stickybomb, sizeof(weapon_stickybomb), &Assets::weapon_stickybomb_tex);

        Custom::LogoTexture = (ImTextureID)LogoAimlock;
        Custom::FontSmall = SmallFonts;
    }
}
