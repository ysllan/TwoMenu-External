#pragma once

#include <Dependencies/ImGui/imgui.h>
#include <Dependencies/ImGui/imgui_impl_dx11.h>
#include <Dependencies/ImGui/imgui_impl_win32.h>
#include <Dependencies/ImGui/imgui_internal.h>

#include <Cheat/SDK/Fivem.hpp>
#include <Cheat/Features/Visuals/PlayerESP.hpp>
#include <Cheat/Features/Visuals/VehicleESP.hpp>
#include <Cheat/Features/Visuals/Radar.hpp>
#include <Cheat/Features/LegitBot/AimBot.hpp>
#include <Cheat/Features/LegitBot/TriggerBot.hpp>
#include <Cheat/Features/LegitBot/MagicBullet.hpp>
#include <Cheat/Features/LegitBot/SilentAim.hpp>
#include <Cheat/Features/Misc/Exploits.hpp>
#include <Cheat/Config/Options.hpp>

#include <string>
#include <vector>
#include <deque>
#include <chrono>
#include <algorithm>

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

namespace NotifyManager
{
    enum class NotifyType { Info, Success, Warning, Danger };

    struct Notification {
        std::string title;
        std::string message;
        NotifyType type;
        std::chrono::steady_clock::time_point creation_time;
        int duration_ms;
        float alpha = 0.0f;
        float current_y = -100.0f;
        bool first_render = true;
    };

    void Send(std::string title, std::string message, NotifyType type = NotifyType::Info, int duration_ms = 4000);
    void Render();
}

namespace AdminListManager
{
    struct AdminData {
        std::string name;
        int distance;
    };

    extern std::vector<AdminData> detected_admins;
    extern ImVec2 WindowPos;
    extern bool IsDragging;

    void Draw(bool is_menu_open);
}

namespace BindList
{
    extern ImVec2 WindowPos;
    extern bool IsDragging;

    std::string GetKeyName(int key);
    void Draw(bool is_menu_open);
}

namespace Cheat
{
    void Initialize();
    void ShutDown();
}
