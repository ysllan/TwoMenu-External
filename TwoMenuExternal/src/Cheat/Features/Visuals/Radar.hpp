#pragma once
#include <Cheat/Config/Options.hpp>
#include <Cheat/SDK/Fivem.hpp>
#include <Dependencies/ImGui/imgui.h>

namespace Cheat
{
    namespace Radar
    {
        void Render();
        void DrawRadar(ImDrawList* drawList);
        void DrawAuraRadar(ImDrawList* drawList);
        void CalcRadarPoint(Vector3D worldPos, float* screenX, float* screenY, float radarRange, float radarSize, ImVec2 radarCenter, float playerYaw);
        float GetPlayerHeading();
        bool HandleRadarDragging(ImVec2 radarPos, int radarSize, bool isMenuOpen);
    }
}
