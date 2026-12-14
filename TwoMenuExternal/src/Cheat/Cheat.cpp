#include "Cheat.hpp"
#include <Cheat/SDK/Fivem.hpp>
#include <Cheat/Features/Misc/Exploits.hpp>
#include <Cheat/Features/Misc/ResourceList.hpp>
#include <Cheat/Features/Visuals/PlayerInteractionWheel.hpp>
#include <thread>
#include <Framework/Framework.hpp>
#include <Framework/Render/Assets/Custom.hpp>
#include <Framework/Localization.hpp>
#include <ctime>        
#include <sstream>      
#include <iomanip>      

#ifndef ICON_FA_INFO_CIRCLE
#define ICON_FA_INFO_CIRCLE "\xef\x81\x9a" 
#endif
#ifndef ICON_FA_CHECK_CIRCLE
#define ICON_FA_CHECK_CIRCLE "\xef\x81\x98" 
#endif
#ifndef ICON_FA_EXCLAMATION_TRIANGLE
#define ICON_FA_EXCLAMATION_TRIANGLE "\xef\x81\xb1" 
#endif
#ifndef ICON_FA_TIMES_CIRCLE
#define ICON_FA_TIMES_CIRCLE "\xef\x81\x97" 
#endif
#ifndef ICON_FA_SHIELD_HALVED
#define ICON_FA_SHIELD_HALVED "\xef\x8f\xad"
#endif
#ifndef ICON_FA_LIST
#define ICON_FA_LIST "\xef\x80\xbb"
#endif
#ifndef ICON_FA_GHOST
#define ICON_FA_GHOST "\xef\x9b\xa2"
#endif
#ifndef ICON_FA_USER
#define ICON_FA_USER "\xef\x80\x87"
#endif

namespace AdminListManager {
    std::vector<AdminData> detected_admins;
    ImVec2 WindowPos = ImVec2(20.0f, 550.0f);
    bool IsDragging = false;

    void Draw(bool is_menu_open) {
        if (!g_Options.General.AdminList) return;

        ImDrawList* drawList = ImGui::GetForegroundDrawList();
        float width = 180.0f;
        float headerHeight = 30.0f;
        float itemHeight = 22.0f;
        float padding = 12.0f;
        float totalHeight = headerHeight + (detected_admins.size() * itemHeight) + (detected_admins.empty() ? 30.0f : 10.0f);

        ImVec2 pos = WindowPos;
        ImVec2 size = ImVec2(width, totalHeight);

        if (is_menu_open) {
            ImVec2 mPos = ImGui::GetIO().MousePos;
            if (ImGui::IsMouseClicked(0) && mPos.x >= pos.x && mPos.x <= pos.x + width && mPos.y >= pos.y && mPos.y <= pos.y + headerHeight)
                IsDragging = true;
            if (!ImGui::IsMouseDown(0)) IsDragging = false;
            if (IsDragging) {
                WindowPos.x += ImGui::GetIO().MouseDelta.x;
                WindowPos.y += ImGui::GetIO().MouseDelta.y;
            }
        }

        float hue = (float)ImGui::GetTime() * 0.5f;
        hue -= (int)hue;
        ImColor rgb_accent = ImColor::HSV(hue, 1.0f, 1.0f);

        for (int j = 1; j <= 4; j++) {
            ImU32 glowCol = ImColor(rgb_accent.Value.x, rgb_accent.Value.y, rgb_accent.Value.z, (0.08f / j));
            drawList->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), glowCol, 4.0f, 0, (float)j * 2.0f);
        }

        drawList->AddRectFilledMultiColor(pos, ImVec2(pos.x + size.x, pos.y + size.y), ImColor(18, 18, 20, 245), ImColor(18, 18, 20, 245), ImColor(8, 8, 10, 245), ImColor(8, 8, 10, 245));
        drawList->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + 2.0f), rgb_accent, 4.0f, ImDrawFlags_RoundCornersTop);

        ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
        ImVec2 iconSize = ImGui::CalcTextSize(ICON_FA_SHIELD_HALVED);
        ImGui::PopFont();

        ImGui::PushFont(Framework::Assets::InterBold);
        std::string title = Localization::Get(XorStr("Admin List"));
        ImVec2 titleSize = ImGui::CalcTextSize(title.c_str());
        ImGui::PopFont();

        float totalW = iconSize.x + 8.0f + titleSize.x;
        float startX = pos.x + (width / 2.0f) - (totalW / 2.0f);
        float centerY = pos.y + (headerHeight / 2.0f);

        ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
        drawList->AddText(ImVec2(startX, centerY - (iconSize.y / 2.0f)), rgb_accent, ICON_FA_SHIELD_HALVED);
        ImGui::PopFont();

        ImGui::PushFont(Framework::Assets::InterBold);
        drawList->AddText(ImVec2(startX + iconSize.x + 8.0f, centerY - (titleSize.y / 2.0f)), ImColor(255, 255, 255, 255), title.c_str());
        ImGui::PopFont();

        float current_y = pos.y + headerHeight + 5.0f;
        ImGui::PushFont(Framework::Assets::InterRegular);
        if (detected_admins.empty()) {
            drawList->AddText(ImVec2(pos.x + padding, current_y), ImColor(150, 150, 150, 200), Localization::Get(XorStr("No admins nearby")).c_str());
        }
        else {
            float item_hue = hue;
            for (auto& admin : detected_admins) {
                ImColor item_color = ImColor::HSV(fmodf(item_hue, 1.0f), 1.0f, 1.0f);
                drawList->AddText(ImVec2(pos.x + padding, current_y), item_color, admin.name.c_str());
                std::string distStr = std::to_string(admin.distance) + XorStr("m");
                float distWidth = ImGui::CalcTextSize(distStr.c_str()).x;
                drawList->AddText(ImVec2(pos.x + width - padding - distWidth, current_y), item_color, distStr.c_str());
                current_y += itemHeight;
                item_hue += 0.05f;
            }
        }
        ImGui::PopFont();
    }
}

namespace NotifyManager
{
    std::deque<Notification> notifications;

    ImVec4 GetTypeColor(NotifyType type) {
        return ImVec4(0.7f, 0.0f, 1.0f, 1.0f);
    }

    const char* GetTypeIcon(NotifyType type) {
        switch (type) {
        case NotifyType::Success: return ICON_FA_CHECK_CIRCLE;
        case NotifyType::Warning: return ICON_FA_EXCLAMATION_TRIANGLE;
        case NotifyType::Danger:  return ICON_FA_TIMES_CIRCLE;
        default:                  return ICON_FA_INFO_CIRCLE;
        }
    }

    void Send(std::string title, std::string message, NotifyType type, int duration_ms) {
        Notification n;
        n.title = title;
        n.message = message;
        n.type = type;
        n.creation_time = std::chrono::steady_clock::now();
        n.duration_ms = duration_ms;
        notifications.push_back(n);
    }

    void Render() {
        ImDrawList* draw = ImGui::GetForegroundDrawList();
        if (notifications.empty() || !draw) return;

        float screen_w = ImGui::GetIO().DisplaySize.x;
        float padding = 20.0f;
        float current_y_offset = padding;

        bool pushed_font = false;
        if (Framework::Assets::DefaultESPFont) {
            ImGui::PushFont(Framework::Assets::DefaultESPFont);
            pushed_font = true;
        }

        for (size_t i = 0; i < notifications.size(); i++) {
            auto& notify = notifications[i];
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - notify.creation_time).count();

            if (elapsed > notify.duration_ms) {
                notify.alpha = ImLerp(notify.alpha, 0.0f, ImGui::GetIO().DeltaTime * 7.0f);
                if (notify.alpha < 0.01f) {
                    notifications.erase(notifications.begin() + i);
                    i--;
                    continue;
                }
            }
            else {
                notify.alpha = ImLerp(notify.alpha, 1.0f, ImGui::GetIO().DeltaTime * 7.0f);
            }

            if (notify.first_render) {
                notify.current_y = current_y_offset;
                notify.first_render = false;
            }
            else {
                notify.current_y = ImLerp(notify.current_y, current_y_offset, ImGui::GetIO().DeltaTime * 7.0f);
            }

            ImVec2 title_size = ImGui::CalcTextSize(notify.title.c_str());
            ImVec2 msg_size = ImGui::CalcTextSize(notify.message.c_str());

            float box_w = (std::max)(title_size.x + 55.0f, msg_size.x + 45.0f);
            float box_h = 50.0f;

            ImVec2 pos_min = ImVec2(screen_w - box_w - padding, notify.current_y);
            ImVec2 pos_max = ImVec2(screen_w - padding, notify.current_y + box_h);

            ImVec4 accent_vec = GetTypeColor(notify.type);
            ImU32 accent_faded = ImColor(accent_vec.x, accent_vec.y, accent_vec.z, notify.alpha);

            float pulse = (sinf((float)ImGui::GetTime() * 4.0f) * 0.5f) + 0.5f;
            for (int j = 1; j <= 5; j++) {
                ImU32 glowCol = ImColor(accent_vec.x, accent_vec.y, accent_vec.z, ((0.03f + (0.05f * pulse)) / j) * notify.alpha);
                draw->AddRect(pos_min, pos_max, glowCol, 6.0f, 0, (float)j * 2.0f);
            }

            ImU32 bgTop = ImColor(18, 18, 20, (int)(245.f * notify.alpha));
            ImU32 bgBot = ImColor(8, 8, 10, (int)(245.f * notify.alpha));
            draw->AddRectFilledMultiColor(pos_min, pos_max, bgTop, bgTop, bgBot, bgBot);

            draw->AddRect(pos_min, pos_max, ImColor(45, 45, 45, (int)(255.f * notify.alpha)), 6.0f, 0, 1.0f);

            draw->AddRectFilled(pos_min, ImVec2(pos_min.x + 4.0f, pos_max.y), accent_faded, 6.0f, ImDrawFlags_RoundCornersLeft);

            float progress = 1.0f - ((float)elapsed / (float)notify.duration_ms);
            if (progress < 0.0f) progress = 0.0f;
            if (progress > 0.0f) {
                ImVec2 prog_min = ImVec2(pos_min.x + 4.0f, pos_max.y - 2.0f);
                ImVec2 prog_max = ImVec2(pos_min.x + 4.0f + ((box_w - 4.0f) * progress), pos_max.y);
                draw->AddRectFilled(prog_min, prog_max, accent_faded, 2.0f, ImDrawFlags_RoundCornersBottom);
            }

            const char* icon = GetTypeIcon(notify.type);
            if (Framework::Assets::FontAwesomeSolid) {
                ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
                draw->AddText(ImVec2(pos_min.x + 15.0f, pos_min.y + 17.0f), ImColor(0.0f, 0.0f, 0.0f, 0.8f * notify.alpha), icon);
                draw->AddText(ImVec2(pos_min.x + 14.0f, pos_min.y + 16.0f), accent_faded, icon);
                ImGui::PopFont();
            }
            else {
                draw->AddText(ImVec2(pos_min.x + 14.0f, pos_min.y + 16.0f), accent_faded, icon);
            }

            if (Framework::Assets::InterBold) {
                ImGui::PushFont(Framework::Assets::InterBold);
                draw->AddText(ImVec2(pos_min.x + 40.0f, pos_min.y + 8.0f), ImColor(1.0f, 1.0f, 1.0f, notify.alpha), notify.title.c_str());
                ImGui::PopFont();
            }
            else {
                draw->AddText(ImVec2(pos_min.x + 40.0f, pos_min.y + 8.0f), ImColor(1.0f, 1.0f, 1.0f, notify.alpha), notify.title.c_str());
            }

            draw->AddText(ImVec2(pos_min.x + 40.0f, pos_min.y + 26.0f), ImColor(0.7f, 0.7f, 0.7f, notify.alpha), notify.message.c_str());

            current_y_offset += box_h + 12.0f;
        }

        if (pushed_font) {
            ImGui::PopFont();
        }
    }
}

namespace BindList
{
    ImVec2 WindowPos = ImVec2(20.0f, 350.0f);
    bool IsDragging = false;

    std::string GetKeyName(int key) {
        if (key == 0) return Localization::Get(XorStr("None"));
        if (key == VK_LBUTTON) return XorStr("M1");
        if (key == VK_RBUTTON) return XorStr("M2");
        if (key == VK_MBUTTON) return XorStr("M3");
        if (key == VK_XBUTTON1) return XorStr("M4");
        if (key == VK_XBUTTON2) return XorStr("M5");
        char name[128];
        UINT scanCode = MapVirtualKey(key, MAPVK_VK_TO_VSC);
        if (GetKeyNameTextA(scanCode << 16, name, 128)) return std::string(name);
        return XorStr("UNK");
    }

    void Draw(bool is_menu_open)
    {
        if (!g_Options.General.BindList) return;

        struct Active { std::string name; std::string key; };
        std::vector<Active> active_features;

        auto AddActive = [&](bool condition, std::string key, int bind = -1) {
            if (condition) {
                std::string localizedName = Localization::Get(key);
                std::string keyName = "";
                if (bind != -1 && bind != 0) {
                    keyName = "[" + GetKeyName(bind) + "]";
                }
                active_features.push_back({ localizedName, keyName });
            }
            };

        AddActive(g_Options.Misc.Exploits.LocalPlayer.Invencible, XorStr("God Mode"), g_Options.Misc.Exploits.LocalPlayer.InvencibleBind);
        AddActive(g_Options.Misc.Exploits.LocalPlayer.Noclip, XorStr("NoClip Enabled"), g_Options.Misc.Exploits.LocalPlayer.NoclipKey);
        AddActive(g_Options.Misc.Exploits.LocalPlayer.SpeedHack, XorStr("Speed Hack"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.Invisible, XorStr("Invisible"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.SuperJump, XorStr("Super Jump"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.BeastJump, XorStr("Beast Jump"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.NoRagdoll, XorStr("No Ragdoll"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.Antiaim, XorStr("Anti-Aim"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.InfiniteCombatRoll, XorStr("Infinite Roll"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.RemoveCollisions, XorStr("No Collision"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.BoomFist, XorStr("Explosive Melee"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.FireAmmo, XorStr("Fire Ammo"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.ExplosiveAmmo, XorStr("Explosive Ammo"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.Freecam, XorStr("Freecam"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.PreventAnimations, XorStr("Unlock All"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.CorrerAlgemado, XorStr("Run In Handcuffs"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.SoloSession, XorStr("Solo Session"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.SemiSoloSession, XorStr("Semi Solo Session"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.SeatBelt, XorStr("Seatbelt"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.InfiniteStamina, XorStr("Infinite Stamina"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.Shrink, XorStr("Shrink"));
        AddActive(g_Options.Misc.Exploits.LocalPlayer.StealVehicle, XorStr("Steal Car"));

        AddActive(g_Options.LegitBot.AimBot.Enabled, XorStr("Aimbot"), g_Options.LegitBot.AimBot.KeyBind);
        AddActive(g_Options.LegitBot.SilentAim.Enabled, XorStr("Silent Aim"), g_Options.LegitBot.SilentAim.KeyBind);
        AddActive(g_Options.LegitBot.Trigger.Enabled, XorStr("Trigger Bot"), g_Options.LegitBot.Trigger.KeyBind);

        AddActive(g_Options.Misc.Exploits.Weapon.DoubleShot, XorStr("Double Shot"));
        AddActive(g_Options.Misc.Exploits.Weapon.InfiniteAmmo, XorStr("Infinite Ammo"));
        AddActive(g_Options.Misc.Exploits.Weapon.NoReload, XorStr("No Reload"));
        AddActive(g_Options.Misc.Exploits.Weapon.RemoveRecoil, XorStr("No Recoil"));
        AddActive(g_Options.Misc.Exploits.Weapon.RemoveSpread, XorStr("No Spread"));

        ImDrawList* drawList = ImGui::GetForegroundDrawList();
        float width = 180.0f;
        float headerHeight = 30.0f;
        float itemHeight = 22.0f;
        float padding = 12.0f;
        float totalHeight = headerHeight + (active_features.size() * itemHeight) + (active_features.empty() ? 30.0f : 10.0f);

        ImVec2 pos = WindowPos;
        ImVec2 size = ImVec2(width, totalHeight);

        if (is_menu_open) {
            ImVec2 mPos = ImGui::GetIO().MousePos;
            if (ImGui::IsMouseClicked(0) && mPos.x >= pos.x && mPos.x <= pos.x + width && mPos.y >= pos.y && mPos.y <= pos.y + headerHeight)
                IsDragging = true;
            if (!ImGui::IsMouseDown(0)) IsDragging = false;
            if (IsDragging) {
                WindowPos.x += ImGui::GetIO().MouseDelta.x;
                WindowPos.y += ImGui::GetIO().MouseDelta.y;
            }
        }

        for (int j = 1; j <= 4; j++) {
            ImU32 glowCol = ImColor(0.7f, 0.0f, 1.0f, (0.08f / j));
            drawList->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), glowCol, 4.0f, 0, (float)j * 2.0f);
        }

        drawList->AddRectFilledMultiColor(pos, ImVec2(pos.x + size.x, pos.y + size.y), ImColor(18, 18, 20, 245), ImColor(18, 18, 20, 245), ImColor(8, 8, 10, 245), ImColor(8, 8, 10, 245));
        drawList->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + 2.0f), ImColor(0.7f, 0.0f, 1.0f, 1.0f), 4.0f, ImDrawFlags_RoundCornersTop);

        ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
        ImVec2 iconSize = ImGui::CalcTextSize(ICON_FA_LIST);
        ImGui::PopFont();

        ImGui::PushFont(Framework::Assets::InterBold);
        std::string bindTitle = Localization::Get(XorStr("Bind List"));
        ImVec2 titleSize = ImGui::CalcTextSize(bindTitle.c_str());
        ImGui::PopFont();

        float totalW = iconSize.x + 8.0f + titleSize.x;
        float startX = pos.x + (width / 2.0f) - (totalW / 2.0f);
        float centerY = pos.y + (headerHeight / 2.0f);

        ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
        drawList->AddText(ImVec2(startX, centerY - (iconSize.y / 2.0f)), ImColor(0.7f, 0.0f, 1.0f, 1.0f), ICON_FA_LIST);
        ImGui::PopFont();

        ImGui::PushFont(Framework::Assets::InterBold);
        drawList->AddText(ImVec2(startX + iconSize.x + 8.0f, centerY - (titleSize.y / 2.0f)), ImColor(255, 255, 255, 255), bindTitle.c_str());
        ImGui::PopFont();

        drawList->AddLine(ImVec2(pos.x + 10, pos.y + headerHeight), ImVec2(pos.x + width - 10, pos.y + headerHeight), ImColor(255, 255, 255, 20));

        float current_y = pos.y + headerHeight + 5.0f;
        ImGui::PushFont(Framework::Assets::InterRegular);
        if (active_features.empty()) {
            drawList->AddText(ImVec2(pos.x + padding, current_y), ImColor(150, 150, 150, 200), Localization::Get(XorStr("No active features")).c_str());
        }
        else {
            for (auto& feat : active_features) {
                drawList->AddText(ImVec2(pos.x + padding, current_y), ImColor(255, 255, 255, 230), feat.name.c_str());
                if (!feat.key.empty()) {
                    float keyWidth = ImGui::CalcTextSize(feat.key.c_str()).x;
                    drawList->AddText(ImVec2(pos.x + width - padding - keyWidth, current_y), ImColor(0.7f, 0.0f, 1.0f, 1.0f), feat.key.c_str());
                }
                current_y += itemHeight;
            }
        }
        ImGui::PopFont();
    }
}

void mDrawText(float x, float y, const std::string& str, ImColor color, bool shadow, bool center)
{
    ImGuiContext& g = *GImGui;
    if (str.empty()) return;
    if (x < 0 || y < 0 || x > 3840 || y > 2160) return;

    ImVec2 origin{ };
    std::string sanitized = str;

    switch (g_Options.General.FontLetterCase)
    {
    case 0: break;
    case 1: std::transform(sanitized.begin(), sanitized.end(), sanitized.begin(), ::tolower); sanitized[0] = std::toupper(sanitized[0]); break;
    case 2: std::transform(sanitized.begin(), sanitized.end(), sanitized.begin(), ::toupper); break;
    case 3: std::transform(sanitized.begin(), sanitized.end(), sanitized.begin(), ::tolower); break;
    }

    ImVec2 size = ImGui::CalcTextSize(sanitized.c_str(), 0, false, -1.0f);
    if (center) origin = ImVec2(size.x / 2, size.y / 2);

    x = (x - origin.x);

    if (shadow)
    {
        const auto outline_color{ ImColor(0.f, 0.f, 0.f, 0.8f * color.Value.w) };
        switch (g_Options.General.FontHighlight)
        {
        case 0: break;
        case 1: ImGui::GetBackgroundDrawList()->AddText({ x + 1, y + 1 }, outline_color, sanitized.c_str()); break;
        case 2:
            ImGui::GetBackgroundDrawList()->AddText({ x, y + 1.0f }, outline_color, sanitized.c_str());
            ImGui::GetBackgroundDrawList()->AddText({ x, y - 1.0f }, outline_color, sanitized.c_str());
            ImGui::GetBackgroundDrawList()->AddText({ x + 1.0f, y }, outline_color, sanitized.c_str());
            ImGui::GetBackgroundDrawList()->AddText({ x - 1.0f, y }, outline_color, sanitized.c_str());
            break;
        case 3:
            for (int x1 = -1; x1 <= 1; x1++) for (int y1 = -1; y1 <= 1; y1++) ImGui::GetBackgroundDrawList()->AddText({ x + x1, y + y1 }, outline_color, sanitized.c_str());
            break;
        }
    }
    ImGui::GetBackgroundDrawList()->AddText({ x, y }, color, sanitized.c_str());
}

namespace Cheat
{
    void Initialize()
    {
        g_Fivem.Intialize();
        Framework::Overlay::Setup(g_Fivem.GetPid());
        Framework::Overlay::Initialize();

        std::thread([&]() { TriggerBot::RunThread(); }).detach();
        std::thread([&]() { AimBot::RunThread(); }).detach();
        std::thread([&]() { SilentAim::RunThread(); }).detach();
        std::thread([&]() { MagicBullet::RunThread(); }).detach();
        std::thread([&]() { Exploits::RunThread(); }).detach();

        if (Framework::Overlay::IsInitialized())
        {
            Framework::Interface Interface(Framework::Overlay::GetOverlayWindow(), Framework::Overlay::GetTargetWindow(), Framework::Overlay::dxGetDevice(), Framework::Overlay::dxGetDeviceContext());
            Interface.UpdateStyle();
            Interface.SetMenuOpen(true); // Abre o menu diretamente.
			Framework::Overlay::SetupWindowProcHook(std::bind(&Framework::Interface::WindowProc, &Interface, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4));

            // Login remoto removido nesta copia de desenvolvimento.

            MSG Message;
            ZeroMemory(&Message, sizeof(Message));
            while (Message.message != WM_QUIT && !g_Options.General.ShutDown)
            {
                if (PeekMessage(&Message, NULL, 0, 0, PM_REMOVE))
                {
                    TranslateMessage(&Message);
                    DispatchMessage(&Message);
                }

                if (!g_Fivem.IsInitialized()) {
                    g_Fivem.Intialize();
                }

                constexpr bool is_auth = true; // Sessao local sem login.
                bool is_open = Interface.GetMenuOpen();
                bool is_interaction_wheel = (g_Options.Misc.Exploits.Vehicle.VehicleInteractionWheel && (GetAsyncKeyState(VK_MENU) & 0x8000)) || (g_Options.Misc.Exploits.LocalPlayer.PlayerInteractionWheel.Enabled && (GetAsyncKeyState('X') & 0x8000));
                
                ImGui::GetIO().MouseDrawCursor = false;

                static bool was_interactive = false;
                bool is_interactive = is_open || !is_auth || is_interaction_wheel;

                if (is_interactive != was_interactive || (is_interactive && g_Fivem.IsInitialized() && !was_interactive))
                {
                    if (is_interactive)
                    {
						SetWindowLong(Framework::Overlay::GetOverlayWindow(), GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED);
						SetForegroundWindow(Framework::Overlay::GetOverlayWindow());
						SetActiveWindow(Framework::Overlay::GetOverlayWindow());
                        SetCursor(NULL); 
                        g_Fivem.SetBlockInput(true);
                    }
                    else
                    {
						SetWindowLong(Framework::Overlay::GetOverlayWindow(), GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_LAYERED);
						SetForegroundWindow(Framework::Overlay::GetTargetWindow());
                        g_Fivem.SetBlockInput(false);
                    }
                    was_interactive = is_interactive;
                }
                
                if (is_auth) {
                    g_Fivem.UpdateEntities();
                    g_Fivem.UpdateVehicles();
                    
                    if (g_Options.Visuals.ESP.Players.Radar.Enabled) {
                        Radar::HandleRadarDragging(ImVec2(g_Options.Visuals.ESP.Players.Radar.PosX, g_Options.Visuals.ESP.Players.Radar.PosY), g_Options.Visuals.ESP.Players.Radar.Size, is_open);
                    }
                    
                    Interface.HandleMenuKey();
                }

                if (Interface.ResizeHeight != 0 || Interface.ResizeWidth != 0)
                {
                    Framework::Overlay::dxCleanupRenderTarget();
                    Framework::Overlay::dxGetSwapChain()->ResizeBuffers(0, Interface.ResizeWidth, Interface.ResizeHeight, DXGI_FORMAT_UNKNOWN, 0);
                    Interface.ResizeHeight = Interface.ResizeWidth = 0;
                    Framework::Overlay::dxCreateRenderTarget();
                }

                Framework::Overlay::UpdateWindowPos();

                static bool CaptureBypassToggled = false;
                if (CaptureBypassToggled != g_Options.General.CaptureBypass)
                {
                    SafeCall(SetWindowDisplayAffinity)(Framework::Overlay::GetOverlayWindow(), g_Options.General.CaptureBypass ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE);
                    CaptureBypassToggled = g_Options.General.CaptureBypass;
                }

                switch (g_Options.General.FontEspStyle)
                {
                case 0: Framework::Assets::EspFont = Framework::Assets::DefaultESPFont; break;
                case 1: Framework::Assets::EspFont = Framework::Assets::SmallFonts; break;
                case 2: Framework::Assets::EspFont = Framework::Assets::InterBold12; break;
                }

                Framework::Overlay::dxRefresh(); // Clear before starting ImGui frame

                ImGui_ImplDX11_NewFrame();
                ImGui_ImplWin32_NewFrame();
                ImGui::NewFrame();
                {
                    if (is_auth)
                    {
                        AdminListManager::detected_admins.clear();

                        if (g_Options.Misc.Screen.ShowAimbotFov)
                            ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2), (float)g_Options.LegitBot.AimBot.FOV, Framework::Misc::Float4ToImColor(g_Options.Misc.Screen.AimbotFovColor), 360);

                        if (g_Options.Misc.Screen.ShowSilentAimFov)
                            ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2), (float)g_Options.LegitBot.SilentAim.Fov, Framework::Misc::Float4ToImColor(g_Options.Misc.Screen.SilentFovColor), 360);

                        ImGui::PushFont(Framework::Assets::EspFont);
                        if (g_Options.Visuals.ESP.Vehicles.Enabled || g_Options.Misc.Exploits.Vehicle.VehicleInteractionWheel) ESP::Vehicles();
                        if (g_Options.Visuals.ESP.Players.Enabled) ESP::Players();
                        
                        // Renderiza o marcador do Peek Assist
                        Exploits::RenderPeekMarker();

                        ImGui::PopFont();

                        if (g_Options.Visuals.ESP.Players.Radar.Enabled || g_Options.Visuals.ESP.Players.Aura.Enabled)
                            Radar::Render();

                        Features::Visuals::RenderPlayerInteractionWheel();
                        
                        // Watermark do topo removido (FPS / versao / horario).

                    if (g_Options.Misc.Exploits.LocalPlayer.SoloSession || (g_Options.Misc.Exploits.LocalPlayer.Noclip && g_Options.Misc.Exploits.LocalPlayer.NoclipModifier == 2))
                    {
                        ImGui::PushFont(Framework::Assets::DefaultESPFont);
                        std::string soloTextStr = Localization::Get(XorStr("Solo Session Active"));
                        const char* soloText = soloTextStr.c_str();
                        
                        ImVec2 textSize = ImVec2(0, 0);
                        if (Framework::Assets::DefaultESPFont) {
                            textSize = Framework::Assets::DefaultESPFont->CalcTextSizeA(18.0f, FLT_MAX, 0.0f, soloText);
                        } else {
                            textSize = ImGui::GetFont()->CalcTextSizeA(ImGui::GetFontSize(), FLT_MAX, 0.0f, soloText);
                        }
                        
                        float iconWidth = 22.0f;
                        ImVec2 padding = ImVec2(18.0f, 10.0f);
                        ImVec2 boxSize = ImVec2(textSize.x + iconWidth + (padding.x * 2) + 5.0f, textSize.y + (padding.y * 2));
                        ImVec2 pos = ImVec2((ImGui::GetIO().DisplaySize.x - boxSize.x) / 2.0f, ImGui::GetIO().DisplaySize.y - boxSize.y - 60.0f);
                        ImDrawList* drawList = ImGui::GetForegroundDrawList();

                        for (int j = 1; j <= 4; j++) {
                            ImU32 glowCol = ImColor(0.7f, 0.0f, 1.0f, 0.08f / j);
                            drawList->AddRect(pos, ImVec2(pos.x + boxSize.x, pos.y + boxSize.y), glowCol, 4.0f, 0, (float)j * 2.5f);
                        }

                        ImU32 bgTop = ImColor(18, 18, 20, 245);
                        ImU32 bgBot = ImColor(8, 8, 10, 245);
                        drawList->AddRectFilledMultiColor(pos, ImVec2(pos.x + boxSize.x, pos.y + boxSize.y), bgTop, bgTop, bgBot, bgBot);

                        float rounding = 4.0f;
                        ImVec4 colNeon = ImVec4(0.7f, 0.0f, 1.0f, 1.0f);
                        float speed = 0.6f;
                        float time = (float)ImGui::GetTime() * speed;
                        int segments = 80;
                        float trail_gap = 0.004f;

                        auto GetPointOnRoundedRect = [&](float t) -> ImVec2 {
                            t = fmodf(t, 1.0f); if (t < 0.0f) t += 1.0f;
                            float r = ImMin(rounding, ImMin(boxSize.x, boxSize.y) * 0.5f);
                            float side_w = boxSize.x - 2.0f * r; float side_h = boxSize.y - 2.0f * r;
                            float arc_len = IM_PI * r * 0.5f; float perimeter = 2.0f * side_w + 2.0f * side_h + 4.0f * arc_len;
                            float curr = t * perimeter;
                            if (curr < side_w) return pos + ImVec2(r + curr, 0); curr -= side_w;
                            if (curr < arc_len) { float a = (curr / arc_len) * (IM_PI * 0.5f); return pos + ImVec2(boxSize.x - r + sinf(a) * r, r - cosf(a) * r); } curr -= arc_len;
                            if (curr < side_h) return pos + ImVec2(boxSize.x, r + curr); curr -= side_h;
                            if (curr < arc_len) { float a = (curr / arc_len) * (IM_PI * 0.5f); return pos + ImVec2(boxSize.x - r + cosf(a) * r, boxSize.y - r + sinf(a) * r); } curr -= arc_len;
                            if (curr < side_w) return pos + ImVec2(boxSize.x - r - curr, boxSize.y); curr -= side_w;
                            if (curr < arc_len) { float a = (curr / arc_len) * (IM_PI * 0.5f); return pos + ImVec2(r - sinf(a) * r, boxSize.y - r + cosf(a) * r); } curr -= arc_len;
                            if (curr < side_h) return pos + ImVec2(0, boxSize.y - r - curr); curr -= side_h;
                            float a_final = (curr / arc_len) * (IM_PI * 0.5f); return pos + ImVec2(r - cosf(a_final) * r, r - sinf(a_final) * r);
                            };

                        for (int i = 0; i < segments; i++) {
                            float t1 = time - (i * trail_gap); float t2 = time - ((i + 1) * trail_gap);
                            ImVec2 p1 = GetPointOnRoundedRect(t1); ImVec2 p2 = GetPointOnRoundedRect(t2);
                            float alpha = 1.0f - ((float)i / (float)segments);
                            if (i < segments / 2) drawList->AddLine(p1, p2, ImGui::GetColorU32(ImVec4(colNeon.x, colNeon.y, colNeon.z, alpha * 0.35f)), 5.0f);
                            drawList->AddLine(p1, p2, ImGui::GetColorU32(ImVec4(colNeon.x, colNeon.y, colNeon.z, alpha)), 1.5f);
                        }

                        drawList->AddRectFilled(pos, ImVec2(pos.x + 4.0f, pos.y + boxSize.y), ImColor(0.7f, 0.0f, 1.0f, 1.0f), 4.0f, ImDrawFlags_RoundCornersLeft);
                        if (Framework::Assets::FontAwesomeSolid) {
                            drawList->AddText(Framework::Assets::FontAwesomeSolid, 16.0f, ImVec2(pos.x + padding.x + 4.0f, pos.y + padding.y), ImColor(0.7f, 0.0f, 1.0f, 1.0f), ICON_FA_GHOST);
                        }
                        drawList->AddText(ImVec2(pos.x + padding.x + iconWidth + 4.0f, pos.y + padding.y), ImColor(255, 255, 255, 255), soloText);
                        ImGui::PopFont();
                    }

                    BindList::Draw(is_open);
                    AdminListManager::Draw(is_open);
                    NotifyManager::Render();
                    Interface.RenderGui();
                }
            }
                
                // Sempre chama RenderLogin, ela decide se deve desenhar baseada na animação
                // Tela de login removida.
                ImGui::EndFrame();
                ImGui::Render();
                ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
                Framework::Overlay::dxGetSwapChain()->Present(0, 0);

                if (g_Options.General.ShutDown) {
                    g_Fivem.SetBlockInput(false);
                    return;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(g_Options.General.ThreadDelay));
            }
            g_Fivem.SetBlockInput(false);
            g_Options.General.ShutDown = true;
        }
    }

    void ShutDown()
    {
        g_Fivem.SetBlockInput(false);
        Framework::Overlay::ShutDown();
        Framework::Overlay::dxShutDown();
    }
}
