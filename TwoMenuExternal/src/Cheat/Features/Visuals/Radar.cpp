#define NOMINMAX
#include "Radar.hpp"
#include <Cheat/Cheat.hpp>
#include <Cheat/Config/Options.hpp>
#include <Cheat/SDK/Fivem.hpp>
#include <cmath>
#include <algorithm>

#define M_PI 3.14159265358979323846

namespace Cheat {
namespace Radar {
    static float cachedHeading = 0.0f;
    static float targetHeading = 0.0f;
    static int frameSkip = 0;
    static const int FRAME_SKIP_COUNT = 2;
    static float animationTime = 0.0f;

    void DrawCrystalTriangle(ImDrawList* drawList, ImVec2 p1, ImVec2 p2, ImVec2 p3, ImColor col) {
        ImVec2 center = ImVec2((p1.x + p2.x + p3.x) / 3.0f, (p1.y + p2.y + p3.y) / 3.0f);
        
        float r = col.Value.x;
        float g = col.Value.y;
        float b = col.Value.z;
        float a = col.Value.w;

        auto adjust = [r, g, b, a](float factor) -> ImColor {
            return ImColor((std::min)(r * factor, 1.0f), (std::min)(g * factor, 1.0f), (std::min)(b * factor, 1.0f), a);
        };

        drawList->AddTriangleFilled(p1, p2, center, adjust(1.3f)); 
        drawList->AddTriangleFilled(p2, p3, center, adjust(0.6f)); 
        drawList->AddTriangleFilled(p3, p1, center, adjust(0.9f)); 
        
        drawList->AddTriangle(p1, p2, p3, ImColor(1.0f, 1.0f, 1.0f, a * 0.5f), 0.5f);
        
        drawList->AddLine(p1, center, ImColor(1.0f, 1.0f, 1.0f, a * 0.3f), 0.5f);
        drawList->AddLine(p2, center, ImColor(1.0f, 1.0f, 1.0f, a * 0.3f), 0.5f);
        drawList->AddLine(p3, center, ImColor(1.0f, 1.0f, 1.0f, a * 0.3f), 0.5f);
        
        ImVec2 tipHighlight = ImVec2(p1.x + (center.x - p1.x) * 0.2f, p1.y + (center.y - p1.y) * 0.2f);
        drawList->AddLine(p1, tipHighlight, ImColor(1.0f, 1.0f, 1.0f, a * 0.8f), 1.0f);
    }

    float GetPlayerHeading() {
        if (frameSkip <= 0) {
            frameSkip = FRAME_SKIP_COUNT;
            CCamGameplayDirector* pCamGameplayDirector = g_Fivem.GetCamGameplayDirector();
            if (!pCamGameplayDirector) return cachedHeading;
            
            CCamFollowPedCamera* FollowPedCamera = pCamGameplayDirector->GetFollowPedCamera();
            if (!FollowPedCamera) return cachedHeading;

            Vector3D cameraPos = FollowPedCamera->GetCameraPosition();
            Vector3D playerPos = g_Fivem.GetLocalPlayerInfo().WorldPos;
            
            float dx = cameraPos.x - playerPos.x;
            float dy = cameraPos.y - playerPos.y;
            float headingRadians = atan2(dy, dx);
            float headingDegrees = headingRadians * (180.0f / static_cast<float>(M_PI));
            
            headingDegrees -= 90.0f;
            while (headingDegrees < 0.0f) headingDegrees += 360.0f;
            while (headingDegrees > 360.0f) headingDegrees -= 360.0f;
            targetHeading = headingDegrees;
        } else {
            frameSkip--;
        }

        float diff = targetHeading - cachedHeading;
        if (diff > 180.0f) diff -= 360.0f;
        if (diff < -180.0f) diff += 360.0f;
        
        cachedHeading += diff * 0.2f;
        while (cachedHeading < 0.0f) cachedHeading += 360.0f;
        while (cachedHeading > 360.0f) cachedHeading -= 360.0f;
        
        return cachedHeading;
    }

    bool HandleRadarDragging(ImVec2 radarPos, int radarSize, bool isMenuOpen) {
        if (!isMenuOpen) return false;
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 mousePos = io.MousePos;
        
        bool mouseOverRadar = (mousePos.x >= radarPos.x && mousePos.x <= radarPos.x + radarSize &&
                               mousePos.y >= radarPos.y && mousePos.y <= radarPos.y + radarSize);
        
        if (mouseOverRadar && io.MouseDown[0] && !g_Options.Visuals.ESP.Players.Radar.IsDragging) {
            g_Options.Visuals.ESP.Players.Radar.IsDragging = true;
        }
        
        if (!io.MouseDown[0] && g_Options.Visuals.ESP.Players.Radar.IsDragging) {
            g_Options.Visuals.ESP.Players.Radar.IsDragging = false;
        }
        
        if (g_Options.Visuals.ESP.Players.Radar.IsDragging) {
            g_Options.Visuals.ESP.Players.Radar.PosX += io.MouseDelta.x;
            g_Options.Visuals.ESP.Players.Radar.PosY += io.MouseDelta.y;
            
            ImVec2 screenSize = ImGui::GetIO().DisplaySize;
            g_Options.Visuals.ESP.Players.Radar.PosX = (std::max)(0.0f, (std::min)(g_Options.Visuals.ESP.Players.Radar.PosX, screenSize.x - radarSize));
            g_Options.Visuals.ESP.Players.Radar.PosY = (std::max)(0.0f, (std::min)(g_Options.Visuals.ESP.Players.Radar.PosY, screenSize.y - radarSize));
            return true;
        }
        return false;
    }

    void CalcRadarPoint(Vector3D worldPos, float* screenX, float* screenY, float radarRange, float radarSize, ImVec2 radarCenter, float playerYaw) {
        float fy = playerYaw * static_cast<float>(M_PI) / 180.0f;
        float fc = cos(fy);
        float fs = sin(fy);
        
        Vector3D myPos = g_Fivem.GetLocalPlayerInfo().WorldPos;
        float dx = worldPos.x - myPos.x;
        float dy = worldPos.y - myPos.y;
        
        float px = -(dy * (-fc) + (dx * fs));
        float py = -(dx * (-fc) - (dy * fs));
        
        float scaledX = radarCenter.x + (px / radarRange) * (radarSize / 2);
        float scaledY = radarCenter.y + (py / radarRange) * (radarSize / 2);
        
        if (g_Options.Visuals.ESP.Players.Radar.CircleStyle) {
            float dxPoint = scaledX - radarCenter.x;
            float dyPoint = scaledY - radarCenter.y;
            float distance = sqrt(dxPoint * dxPoint + dyPoint * dyPoint);
            float maxDistance = radarSize / 2;
            if (distance > maxDistance) {
                float scale = maxDistance / distance;
                scaledX = radarCenter.x + dxPoint * scale;
                scaledY = radarCenter.y + dyPoint * scale;
            }
        } else {
            float halfSize = radarSize / 2;
            if (scaledX < radarCenter.x - halfSize) scaledX = radarCenter.x - halfSize;
            if (scaledY < radarCenter.y - halfSize) scaledY = radarCenter.y - halfSize;
            if (scaledX > radarCenter.x + halfSize) scaledX = radarCenter.x + halfSize;
            if (scaledY > radarCenter.y + halfSize) scaledY = radarCenter.y + halfSize;
        }
        
        *screenX = scaledX;
        *screenY = scaledY;
    }

    void DrawRadar(ImDrawList* drawList) {
        if (!g_Options.Visuals.ESP.Players.Radar.Enabled) return;

        static float lastFrameTime = static_cast<float>(ImGui::GetTime());
        float currentTime = static_cast<float>(ImGui::GetTime());
        float deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        
        if (g_Options.Visuals.ESP.Players.Radar.AnimateWaves) {
            animationTime += deltaTime * 0.5f;
            if (animationTime > 1.0f) animationTime -= 1.0f;
        }

        int radarSize = g_Options.Visuals.ESP.Players.Radar.Size;
        ImVec2 radarPos = ImVec2(g_Options.Visuals.ESP.Players.Radar.PosX, g_Options.Visuals.ESP.Players.Radar.PosY);
        
        ImVec2 radarCenter = ImVec2(radarPos.x + radarSize / 2, radarPos.y + radarSize / 2);
        
        ImColor backgroundColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.Radar.BackgroundColor);
        ImColor borderColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.Radar.BorderColor);
        
        if (g_Options.Visuals.ESP.Players.Radar.CircleStyle) {
            drawList->AddCircleFilled(radarCenter, static_cast<float>(radarSize) / 2.0f, backgroundColor, 64);
            drawList->AddCircle(radarCenter, static_cast<float>(radarSize) / 2.0f, borderColor, 64, 2.0f);
        } else {
            drawList->AddRectFilled(radarPos, ImVec2(radarPos.x + radarSize, radarPos.y + radarSize), backgroundColor, 5.0f);
            drawList->AddRect(radarPos, ImVec2(radarPos.x + radarSize, radarPos.y + radarSize), borderColor, 5.0f, 0, 2.0f);
        }

        if (g_Options.Visuals.ESP.Players.Radar.ShowWaves) {
            float animOffset = 0.0f;
            if (g_Options.Visuals.ESP.Players.Radar.AnimateWaves) {
                animOffset = sin(animationTime * 2.0f * static_cast<float>(M_PI)) * 0.05f;
            }
            
            for (int i = 1; i <= 3; i++) {
                float baseRadius = (radarSize / 2) * (0.33f * i);
                float radius = g_Options.Visuals.ESP.Players.Radar.AnimateWaves ? 
                    baseRadius * (1.0f + (animOffset * (i / 3.0f))) : baseRadius;
                
                if (g_Options.Visuals.ESP.Players.Radar.CircleStyle)
                    drawList->AddCircle(radarCenter, radius, ImColor(1.0f, 1.0f, 1.0f, 0.1f), 64);
                else
                    drawList->AddRect(ImVec2(radarCenter.x - radius, radarCenter.y - radius), ImVec2(radarCenter.x + radius, radarCenter.y + radius), ImColor(1.0f, 1.0f, 1.0f, 0.1f));
            }
        }

        float playerYaw = GetPlayerHeading();
        float radarRange = (float)g_Options.Visuals.ESP.Players.Radar.Range;

        if (g_Options.Visuals.ESP.Players.Radar.ShowPlayers) {
            ImColor enemyColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.Radar.EnemyColor);
            ImColor friendColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.Radar.FriendColor);
            
            for (auto& entity : g_Fivem.GetEntitiyList()) {
                if (entity.StaticInfo.bIsLocalPlayer) continue;
                if (entity.StaticInfo.bIsNPC && !g_Options.Visuals.ESP.Players.Radar.ShowNPCs) continue;
                
                bool isInvisible = !g_Fivem.IsVisibleToScript((uintptr_t)entity.StaticInfo.Ped);
                bool isAdmin = (isInvisible && g_Options.Visuals.ESP.Players.AdminESP);

                float dist = entity.Cordinates.DistTo(g_Fivem.GetLocalPlayerInfo().WorldPos);
                if (dist > radarRange * 2.0f && !g_Options.Visuals.ESP.Players.Radar.CircleStyle) continue;

                float x, y;
                CalcRadarPoint(entity.Cordinates, &x, &y, radarRange, static_cast<float>(radarSize), radarCenter, playerYaw);
                
                ImColor entityColor;
                if (isAdmin) {
                    float hue = (float)(ImGui::GetTime() * 0.5f);
                    hue -= (int)hue;
                    float r, g, b;
                    ImGui::ColorConvertHSVtoRGB(hue, 1.0f, 1.0f, r, g, b);
                    entityColor = ImColor(r, g, b, 1.0f);
                } else {
                    entityColor = entity.StaticInfo.bIsFriend ? friendColor : enemyColor;
                    if (g_Options.Visuals.ESP.Players.VisibleOnly && !entity.Visible)
                    {
                        entityColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.InvisibleColor);
                    }
                    else if (entity.StaticInfo.bIsFriend)
                    {
                        entityColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.FriendColor);
                    }
                }
                
                float entSize = isAdmin ? 5.0f : 4.0f;
                DrawCrystalTriangle(drawList, 
                    ImVec2(x, y - entSize), 
                    ImVec2(x - entSize * 0.8f, y + entSize * 0.6f), 
                    ImVec2(x + entSize * 0.8f, y + entSize * 0.6f), 
                    entityColor);

                if (isAdmin) drawList->AddCircle(ImVec2(x, y), 7.0f, ImColor(255, 255, 255, 200), 16, 1.0f);
                
                if (g_Options.Visuals.ESP.Players.Radar.ShowNames && !entity.StaticInfo.Name.empty()) {
                    drawList->AddText(ImVec2(x + 5, y - 5), ImColor(255, 255, 255, 255), entity.StaticInfo.Name.c_str());
                }
            }
        }

        if (g_Options.Visuals.ESP.Players.Radar.ShowVehicles) {
            ImColor vehicleColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.Radar.VehicleColor);
            for (auto& vehicle : g_Fivem.GetVehicleList()) {
                float dist = vehicle.Vehicle->GetCoordinate().DistTo(g_Fivem.GetLocalPlayerInfo().WorldPos);
                if (dist > radarRange * 2.0f) continue;

                float x, y;
                CalcRadarPoint(vehicle.Vehicle->GetCoordinate(), &x, &y, radarRange, static_cast<float>(radarSize), radarCenter, playerYaw);
                
                float vSize = 3.5f;
                ImVec2 p1 = ImVec2(x, y - vSize); 
                ImVec2 p2 = ImVec2(x - vSize, y); 
                ImVec2 p3 = ImVec2(x, y + vSize); 
                ImVec2 p4 = ImVec2(x + vSize, y); 
                
                float r = vehicleColor.Value.x, g = vehicleColor.Value.y, b = vehicleColor.Value.z, a = vehicleColor.Value.w;
                auto adjust = [r, g, b, a](float f) -> ImColor { return ImColor((std::min)(r * f, 1.0f), (std::min)(g * f, 1.0f), (std::min)(b * f, 1.0f), a); };

                drawList->AddTriangleFilled(p1, p2, ImVec2(x, y), adjust(1.3f));
                drawList->AddTriangleFilled(p2, p3, ImVec2(x, y), adjust(0.6f));
                drawList->AddTriangleFilled(p3, p4, ImVec2(x, y), adjust(0.8f));
                drawList->AddTriangleFilled(p4, p1, ImVec2(x, y), adjust(1.1f));
                
                ImVec2 pts[4] = { p1, p2, p3, p4 };
                drawList->AddPolyline(pts, 4, ImColor(1.0f, 1.0f, 1.0f, a * 0.4f), true, 0.5f);
            }
        }

        float arrowSize = 6.0f;
        ImVec2 p1 = ImVec2(radarCenter.x, radarCenter.y - arrowSize); 
        ImVec2 p2 = ImVec2(radarCenter.x - arrowSize * 0.8f, radarCenter.y + arrowSize * 0.6f); 
        ImVec2 p3 = ImVec2(radarCenter.x + arrowSize * 0.8f, radarCenter.y + arrowSize * 0.6f); 

        DrawCrystalTriangle(drawList, p1, p2, p3, ImColor(255, 255, 255, 255));
        
        ImVec2 dirLine = ImVec2(radarCenter.x, radarCenter.y - 10.0f);
        drawList->AddLine(radarCenter, dirLine, ImColor(255, 255, 255, 180), 1.0f);
    }

    void DrawAuraRadar(ImDrawList* drawList) {
        if (!g_Options.Visuals.ESP.Players.Aura.Enabled) return;

        auto localInfo = g_Fivem.GetLocalPlayerInfo();
        if (!localInfo.Ped) return;

        Cheat::Entity localEntity;
        localEntity.StaticInfo.Ped = localInfo.Ped;
        
        Vector3D center;
        if (g_Options.Visuals.ESP.Players.Aura.Hitbox == 0) { 
            center = g_Fivem.GetBonePosVec3(localEntity, SKEL_Head);
            center.z += 0.25f; 
        }
        else if (g_Options.Visuals.ESP.Players.Aura.Hitbox == 2) { 
            Vector3D footPos = g_Fivem.GetBonePosVec3(localEntity, SKEL_L_Foot);
            Vector3D pelvisPos = g_Fivem.GetBonePosVec3(localEntity, SKEL_Pelvis);
            center = Vector3D(pelvisPos.x, pelvisPos.y, footPos.z);
        }
        else { 
            center = g_Fivem.GetBonePosVec3(localEntity, SKEL_Pelvis);
        }
        
        if (center.x == 0 && center.y == 0) return;

         Vector3D localPos = localInfo.WorldPos;

         float time = (float)ImGui::GetTime();
         float pulse = (sinf(time * 3.0f) * 0.5f) + 0.5f; 
         float rotation = time * 0.5f; 
         
         ImColor auraColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.Aura.Color);
        float ringRadius = g_Options.Visuals.ESP.Players.Aura.RingSize; 
        
        const int points = 64;
        const float step = (static_cast<float>(M_PI) * 2.0f) / points;
        
        float innerRadius = ringRadius - 0.05f;
        float outerRadius = ringRadius + 0.05f;

        for (int p = 0; p < points; p++) {
            float angle1 = (p * step) + rotation;
            float angle2 = ((p + 1) * step) + rotation;

            Vector3D p1_inner = center + Vector3D(cos(angle1) * innerRadius, sin(angle1) * innerRadius, 0.0f);
            Vector3D p1_outer = center + Vector3D(cos(angle1) * outerRadius, sin(angle1) * outerRadius, 0.0f);
            Vector3D p2_inner = center + Vector3D(cos(angle2) * innerRadius, sin(angle2) * innerRadius, 0.0f);
            Vector3D p2_outer = center + Vector3D(cos(angle2) * outerRadius, sin(angle2) * outerRadius, 0.0f);

            ImVec2 s1 = g_Fivem.WorldToScreen(p1_inner);
            ImVec2 s2 = g_Fivem.WorldToScreen(p1_outer);
            ImVec2 s3 = g_Fivem.WorldToScreen(p2_outer);
            ImVec2 s4 = g_Fivem.WorldToScreen(p2_inner);

            if (g_Fivem.IsOnScreen(s1) && g_Fivem.IsOnScreen(s2) && g_Fivem.IsOnScreen(s3) && g_Fivem.IsOnScreen(s4)) {
                ImColor col = ImColor(auraColor.Value.x, auraColor.Value.y, auraColor.Value.z, 0.2f + (pulse * 0.1f));
                drawList->AddConvexPolyFilled(new ImVec2[4]{s1, s2, s3, s4}, 4, col);
                
                drawList->AddLine(s1, s4, ImColor(auraColor.Value.x, auraColor.Value.y, auraColor.Value.z, 0.5f), 1.0f);
                drawList->AddLine(s2, s3, ImColor(auraColor.Value.x, auraColor.Value.y, auraColor.Value.z, 0.5f), 1.0f);
            }
        }

        for (int p = 0; p < points; p++) {
            float angle1 = (p * step) + rotation;
            float angle2 = ((p + 1) * step) + rotation;
            Vector3D w1 = center + Vector3D(cos(angle1) * ringRadius, sin(angle1) * ringRadius, 0.0f);
            Vector3D w2 = center + Vector3D(cos(angle2) * ringRadius, sin(angle2) * ringRadius, 0.0f);
            ImVec2 s1 = g_Fivem.WorldToScreen(w1);
            ImVec2 s2 = g_Fivem.WorldToScreen(w2);
            if (g_Fivem.IsOnScreen(s1) && g_Fivem.IsOnScreen(s2)) {
                drawList->AddLine(s1, s2, ImColor(auraColor.Value.x, auraColor.Value.y, auraColor.Value.z, 0.1f), 8.0f);
            }
        }

        float maxRadarDist = g_Options.Visuals.ESP.Players.Aura.Radius; 

        for (auto& entity : g_Fivem.GetEntitiyList()) {
            if (entity.StaticInfo.bIsLocalPlayer) continue;
            if (entity.StaticInfo.bIsNPC && !g_Options.Visuals.ESP.Players.Radar.ShowNPCs) continue;
            
            bool isInvisible = !g_Fivem.IsVisibleToScript((uintptr_t)entity.StaticInfo.Ped);
            bool isAdmin = (isInvisible && g_Options.Visuals.ESP.Players.AdminESP);

            Vector3D entityPos = entity.Cordinates;
            float dist = localPos.DistTo(entityPos);
            
            if (dist > maxRadarDist) continue;

            float distAlpha = 1.0f - (dist / maxRadarDist);
            distAlpha = std::pow(distAlpha, 0.5f); 

            Vector3D diff = entityPos - localPos;
            Vector3D dir = diff.Normalize();
            
            Vector3D arrowPosWorld = center + (dir * ringRadius);
            ImVec2 arrowScreenPos = g_Fivem.WorldToScreen(arrowPosWorld);

            if (g_Fivem.IsOnScreen(arrowScreenPos)) {
                ImColor entityColor;
                if (isAdmin) {
                    float hue = (float)(ImGui::GetTime() * 0.5f);
                    hue -= (int)hue;
                    float r, g, b;
                    ImGui::ColorConvertHSVtoRGB(hue, 1.0f, 1.0f, r, g, b);
                    entityColor = ImColor(r, g, b, 1.0f);
                } else {
                    entityColor = entity.StaticInfo.bIsFriend ? 
                        Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.Radar.FriendColor) : 
                        Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.Radar.EnemyColor);
                    
                    if (g_Options.Visuals.ESP.Players.VisibleOnly && !entity.Visible)
                    {
                        entityColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.InvisibleColor);
                    }
                    else if (entity.StaticInfo.bIsFriend)
                    {
                        entityColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.FriendColor);
                    }
                }
                
                ImColor finalColor = ImColor(entityColor.Value.x, entityColor.Value.y, entityColor.Value.z, entityColor.Value.w * distAlpha);
                
                Vector3D sideDir = dir.Cross(Vector3D(0, 0, 1.0f)).Normalize();
                
                float baseArrowSize = g_Options.Visuals.ESP.Players.Aura.ArrowSize;
                float arrowSize = baseArrowSize * (0.8f + (0.5f * distAlpha));
                if (isAdmin) arrowSize *= 1.2f; 
                
                Vector3D p1 = arrowPosWorld + (dir * arrowSize); 
                Vector3D p2 = arrowPosWorld - (dir * arrowSize * 0.4f) + (sideDir * arrowSize * 0.4f);
                Vector3D p3 = arrowPosWorld - (dir * arrowSize * 0.4f) - (sideDir * arrowSize * 0.4f);

                ImVec2 s1 = g_Fivem.WorldToScreen(p1);
                ImVec2 s2 = g_Fivem.WorldToScreen(p2);
                ImVec2 s3 = g_Fivem.WorldToScreen(p3);

                if (g_Fivem.IsOnScreen(s1) && g_Fivem.IsOnScreen(s2) && g_Fivem.IsOnScreen(s3)) {
                    DrawCrystalTriangle(drawList, s1, s2, s3, finalColor);
                    
                    if (isAdmin) {
                        drawList->AddTriangle(s1, s2, s3, ImColor(255, 255, 255, (int)(150 * distAlpha)), 1.5f);
                    }
                }
            }
        }

        if (g_Options.Visuals.ESP.Players.Radar.ShowVehicles) {
            ImColor vehicleColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.Radar.VehicleColor);
            
            for (auto& vehicleInfo : g_Fivem.GetVehicleList()) {
                if (!vehicleInfo.Vehicle) continue;
                
                Vector3D vehiclePos = vehicleInfo.Vehicle->GetCoordinate();
                float dist = localPos.DistTo(vehiclePos);
                
                if (dist > maxRadarDist) continue;

                float distAlpha = 1.0f - (dist / maxRadarDist);
                distAlpha = std::pow(distAlpha, 0.5f);

                Vector3D diff = vehiclePos - localPos;
                Vector3D dir = diff.Normalize();
                
                Vector3D arrowPosWorld = center + (dir * ringRadius);
                ImVec2 arrowScreenPos = g_Fivem.WorldToScreen(arrowPosWorld);

                if (g_Fivem.IsOnScreen(arrowScreenPos)) {
                    ImColor finalColor = ImColor(vehicleColor.Value.x, vehicleColor.Value.y, vehicleColor.Value.z, vehicleColor.Value.w * distAlpha);
                    
                    Vector3D sideDir = dir.Cross(Vector3D(0, 0, 1.0f)).Normalize();
                    float arrowSize  = (g_Options.Visuals.ESP.Players.Aura.ArrowSize * 0.8f) * (0.8f + (0.5f * distAlpha));
                    
                    Vector3D p1 = arrowPosWorld + (dir * arrowSize); 
                    Vector3D p2 = arrowPosWorld - (dir * arrowSize * 0.4f) + (sideDir * arrowSize * 0.4f);
                    Vector3D p3 = arrowPosWorld - (dir * arrowSize * 0.4f) - (sideDir * arrowSize * 0.4f);

                    ImVec2 s1 = g_Fivem.WorldToScreen(p1);
                    ImVec2 s2 = g_Fivem.WorldToScreen(p2);
                    ImVec2 s3 = g_Fivem.WorldToScreen(p3);

                    if (g_Fivem.IsOnScreen(s1) && g_Fivem.IsOnScreen(s2) && g_Fivem.IsOnScreen(s3)) {
                        DrawCrystalTriangle(drawList, s1, s2, s3, finalColor);
                    }
                }
            }
        }
    }

    void Render() {
        if (g_Options.Visuals.ESP.Players.Radar.Enabled)
            DrawRadar(ImGui::GetBackgroundDrawList());
        
        if (g_Options.Visuals.ESP.Players.Aura.Enabled)
            DrawAuraRadar(ImGui::GetBackgroundDrawList());
    }
}
}
