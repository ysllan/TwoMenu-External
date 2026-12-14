#pragma once

#include <Dependencies/ImGui/imgui.h>
#include <Dependencies/ImGui/imgui_internal.h>
#include <Framework/Render/Assets.hpp>
#include <Cheat/Config/Options.hpp>
#include <Framework/Localization.hpp>
#include <Cheat/SDK/Fivem.hpp>
#include <cmath>
#include <string>
#include <vector>
#include <map>

namespace Custom {

    struct ThemeSettings {
        float Accent[4] = { 1.0f, 56.0f / 255.0f, 56.0f / 255.0f, 1.0f }; // TWO MENU #FF3838
        float Background[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        float SideBar[4] = { 0.055f, 0.065f, 0.08f, 1.0f };
        float ChildBackground[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        float Border[4] = { 0.20f, 0.20f, 0.20f, 0.5f };
        float GlobalAlpha = 0.95f;
        float BackgroundAlpha = 0.82f;
        float SideBarAlpha = 0.90f;
        float ChildAlpha = 0.72f;
    };

    inline ThemeSettings Style;
    inline ImVec2 MenuSize = ImVec2(900, 550);
    inline bool ShowMenu = true;
    inline ImTextureID LogoTexture = nullptr;
    inline ImFont* FontSmall = nullptr;
    inline void DrawNeonBorder(ImDrawList* drawList, const ImVec2& pos, const ImVec2& size, float rounding, const ImVec4& neon_color, float thickness = 1.5f, int num_layers = 6, float glow_spread = 3.0f)
    {
        if (neon_color.w <= 0.0f) return;
        ImU32 coreCol = ImGui::GetColorU32(neon_color);

        if (neon_color.w > 0.01f) {
            for (int i = 0; i < num_layers; i++) {
                float factor = (float)(i + 1) / (float)num_layers;
                float alpha = neon_color.w * 0.4f * expf(-2.5f * factor);
                if (alpha < 0.005f) continue;

                ImU32 glow_col = ImGui::GetColorU32(ImVec4(neon_color.x, neon_color.y, neon_color.z, alpha));
                float offset = factor * glow_spread;

                drawList->AddRect(
                    ImVec2(pos.x - offset, pos.y - offset),
                    ImVec2(pos.x + size.x + offset, pos.y + size.y + offset),
                    glow_col, rounding + offset, 0, thickness + factor
                );
            }
        }
        drawList->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), coreCol, rounding, 0, thickness);
    }
    inline bool WeaponButtonHeld(ImTextureID photo, const char* label, int state) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);

        float availWidth = ImGui::GetContentRegionAvail().x;
        float spacing = 10.0f;
        int itemsPerRow = 3;
        float itemWidth = (availWidth - (spacing * (itemsPerRow - 1))) / itemsPerRow;
        float itemHeight = itemWidth * 0.85f;

        ImVec2 pos = window->DC.CursorPos;
        ImRect bb(pos, pos + ImVec2(itemWidth, itemHeight));

        ImGui::ItemSize(bb, style.FramePadding.y);
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

        struct WeaponBtnAnim {
            float HoverAlpha = 0.0f;
            float ClickScale = 1.0f;
        };
        static std::map<ImGuiID, WeaponBtnAnim> anims;
        auto& anim = anims[id];

        float deltaTime = g.IO.DeltaTime;
        anim.HoverAlpha = ImLerp(anim.HoverAlpha, hovered ? 1.0f : 0.0f, deltaTime * 8.0f);
        anim.ClickScale = ImLerp(anim.ClickScale, held ? 0.95f : 1.0f, deltaTime * 12.0f);

        // Rendering
        ImDrawList* draw = window->DrawList;
        float rounding = 8.0f;
        ImVec4 accentCol = ImVec4(Custom::Style.Accent[0], Custom::Style.Accent[1], Custom::Style.Accent[2], 1.0f);
        
        // Background
        ImU32 bgCol = ImGui::GetColorU32(ImLerp(ImVec4(0.07f, 0.07f, 0.08f, 0.8f), ImVec4(0.12f, 0.12f, 0.14f, 0.9f), anim.HoverAlpha));
        draw->AddRectFilled(bb.Min, bb.Max, bgCol, rounding);

        // Photo / Icon
        ImVec2 imgSize = ImVec2(itemWidth * 0.7f, itemHeight * 0.5f);
        ImVec2 imgPos = ImVec2(bb.Min.x + (itemWidth - imgSize.x) * 0.5f, bb.Min.y + 15.0f);
        
        if (photo) {
            draw->AddImage(photo, imgPos, imgPos + imgSize, ImVec2(0, 0), ImVec2(1, 1), ImColor(255, 255, 255, 255));
        } else {
            // Fallback icon
            if (Framework::Assets::FontAwesomeSolid) {
                ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
                const char* icon = "\uf46d"; // Default gun icon
                ImVec2 iconSize = ImGui::CalcTextSize(icon);
                draw->AddText(ImVec2(bb.GetCenter().x - iconSize.x * 0.5f, bb.Min.y + 25.0f), ImColor(255, 255, 255, 100), icon);
                ImGui::PopFont();
            }
        }

        // Label
        ImGui::PushFont(Framework::Assets::InterSemiBold);
        ImVec2 textSize = ImGui::CalcTextSize(label);
        draw->AddText(ImVec2(bb.GetCenter().x - textSize.x * 0.5f, bb.Max.y - textSize.y - 15.0f), ImColor(255, 255, 255, 200), label);
        ImGui::PopFont();

        // Border
        if (anim.HoverAlpha > 0.01f) {
            ImVec4 glow = accentCol; glow.w = anim.HoverAlpha;
            DrawNeonBorder(draw, bb.Min, bb.GetSize(), rounding, glow, 1.2f, 3, 2.0f);
        } else {
            draw->AddRect(bb.Min, bb.Max, ImGui::GetColorU32(ImVec4(1, 1, 1, 0.05f)), rounding);
        }

        return pressed;
    }

    inline bool WeaponCarouselItem(ImTextureID photo, const char* label, ImVec2 center, ImVec2 base_size, float scale, float alpha, bool is_center, float rotation = 0.0f, bool mirror = false) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiID id = window->GetID(label);

        ImVec2 size = ImVec2(base_size.x * scale, base_size.y * scale);
        ImRect bb(center - size * 0.5f, center + size * 0.5f);

        ImGui::ItemAdd(bb, id);
        bool hovered = ImGui::IsMouseHoveringRect(bb.Min, bb.Max);
        bool held = hovered && ImGui::IsMouseDown(0);
        bool pressed = hovered && ImGui::IsMouseReleased(0);

        static std::map<ImGuiID, float> hover_anims;
        static std::map<ImGuiID, float> click_anims;
        static std::map<ImGuiID, float> center_anims;
        static std::map<ImGuiID, float> rotation_anims;
        static std::map<ImGuiID, float> flip_anims;

        // Reset anims if the menu is closed
        if (g.Style.Alpha < 0.05f) {
            hover_anims.clear();
            click_anims.clear();
            center_anims.clear();
            rotation_anims.clear();
            flip_anims.clear();
        }

        hover_anims[id] = ImLerp(hover_anims[id], hovered ? 1.0f : 0.0f, g.IO.DeltaTime * 12.0f);
        click_anims[id] = ImLerp(click_anims[id], held ? 0.95f : 1.0f, g.IO.DeltaTime * 15.0f);
        center_anims[id] = ImLerp(center_anims[id], is_center ? 1.0f : 0.0f, g.IO.DeltaTime * 12.0f);

        // Inicializa ou anima a rotação e o flip (espelhamento)
        if (rotation_anims.find(id) == rotation_anims.end()) rotation_anims[id] = rotation;
        if (flip_anims.find(id) == flip_anims.end()) flip_anims[id] = mirror ? -1.0f : 1.0f;

        rotation_anims[id] = ImLerp(rotation_anims[id], rotation, g.IO.DeltaTime * 8.0f);
        flip_anims[id] = ImLerp(flip_anims[id], mirror ? -1.0f : 1.0f, g.IO.DeltaTime * 10.0f);

        float anim = hover_anims[id];
        float click_scale = click_anims[id];
        float center_factor = center_anims[id];
        float current_rotation = rotation_anims[id];
        float flip_factor = flip_anims[id];

        ImVec2 actual_size = ImVec2(size.x * click_scale, size.y * click_scale);
        ImDrawList* draw = window->DrawList;

        ImVec4 accent = ImVec4(Custom::Style.Accent[0], Custom::Style.Accent[1], Custom::Style.Accent[2], alpha);
        ImU32 col_bg = ImGui::GetColorU32(ImLerp(ImVec4(0.10f, 0.10f, 0.12f, 0.4f * alpha), ImVec4(0.15f, 0.15f, 0.18f, 0.6f * alpha), anim));
        ImU32 col_border = ImGui::GetColorU32(ImLerp(ImVec4(1, 1, 1, 0.15f * alpha), accent, ImMax(anim, center_factor)));

        // "Squeeze" lateral mantido
        float width_squeeze = ImLerp(0.70f, 1.0f, center_factor);

        ImVec2 pts[4];
        float W = (actual_size.x * 0.5f) * width_squeeze;
        float H = actual_size.y * 0.5f;

        float top_W = ImLerp(W * 0.25f, W, center_factor);
        float bot_W = ImLerp(W, W * 0.25f, center_factor);

        pts[0] = center + ImVec2(-top_W, -H);
        pts[1] = center + ImVec2(top_W, -H);
        pts[2] = center + ImVec2(bot_W, H);
        pts[3] = center + ImVec2(-bot_W, H);

        // Fundo do Pol�gono (Sem o hack do ClipRect)
        draw->AddConvexPolyFilled(pts, 4, col_bg);

        // Glow Neon
        if (center_factor > 0.01f || anim > 0.01f) {
            int layers = 3 + (int)(center_factor * 2);
            float glow_alpha_base = alpha * ImMax(anim, center_factor);

            for (int i = 0; i < layers; i++) {
                float factor = (float)(i + 1) / (float)layers;
                float glow_a = glow_alpha_base * 0.5f * expf(-2.0f * factor);
                ImU32 glow_col = ImGui::GetColorU32(ImVec4(accent.x, accent.y, accent.z, glow_a));

                float base_thickness = ImLerp(1.0f, 2.0f, center_factor);
                float thickness = base_thickness + (factor * 16.0f * scale);
                draw->AddPolyline(pts, 4, glow_col, ImDrawFlags_Closed, thickness);
            }
        }

        // Borda principal n�tida
        float border_thickness = ImLerp(1.5f, 2.0f, center_factor);
        draw->AddPolyline(pts, 4, col_border, ImDrawFlags_Closed, border_thickness);

        // Imagem da Arma
        if (photo) {
            float img_scale = ImLerp(1.0f, 1.0f + anim * 0.05f, center_factor);
            
            // Área segura mais restrita para o centro (0.60f e 0.40f)
            float max_w = actual_size.x * 0.60f; 
            float max_h = actual_size.y * 0.40f;

            // Rotação absoluta passada por parâmetro
            float current_rotation = rotation;

            // Quando rotacionada em 90 graus, a largura da imagem vira a altura e vice-versa
            float abs_rot = std::abs(current_rotation);
            bool is_rotating = abs_rot > 0.01f;
            
            float rotation_scale_fix = 1.0f;
            if (is_rotating) {
                // Ajuste de escala suave para armas verticais caberem melhor
                rotation_scale_fix = ImLerp(1.0f, 0.75f, std::abs(sinf(current_rotation)));
            }

            ImVec2 img_size = ImVec2(max_w, max_h) * img_scale * rotation_scale_fix;
            ImVec2 img_pos = center;

            // Ajuste fino da posição vertical para o centro (subi um pouco mais para a parte mais larga do triângulo)
            float rotation_y_offset = ImLerp(-actual_size.y * 0.05f, 0.0f, center_factor);
            
            // Adiciona um pequeno efeito de flutuação suave quando está no centro
            float float_offset = center_factor * sinf((float)ImGui::GetTime() * 3.5f) * 4.0f;
            
            float y_offset = ImLerp(actual_size.y * 0.05f, -actual_size.y * 0.14f, center_factor) + rotation_y_offset + float_offset;
            img_pos.y += y_offset;

            // UVs padrão (sem espelhamento fixo, o flip_factor cuida disso)
            ImVec2 uv0 = ImVec2(0, 0);
            ImVec2 uv1 = ImVec2(1, 0);
            ImVec2 uv2 = ImVec2(1, 1);
            ImVec2 uv3 = ImVec2(0, 1);

            float cos_a = cosf(current_rotation);
            float sin_a = sinf(current_rotation);
            ImVec2 pos[4];
            ImVec2 half_size = img_size * 0.5f;

            // Aplicamos o flip_factor no eixo X antes da rotação para criar o efeito de giro 3D
            ImVec2 corners[4] = {
                ImVec2(-half_size.x * flip_factor, -half_size.y),
                ImVec2(half_size.x * flip_factor, -half_size.y),
                ImVec2(half_size.x * flip_factor, half_size.y),
                ImVec2(-half_size.x * flip_factor, half_size.y)
            };

            for (int i = 0; i < 4; i++) {
                pos[i].x = img_pos.x + corners[i].x * cos_a - corners[i].y * sin_a;
                pos[i].y = img_pos.y + corners[i].x * sin_a + corners[i].y * cos_a;
            }

            draw->AddImageQuad(photo, pos[0], pos[1], pos[2], pos[3], uv0, uv1, uv2, uv3, ImColor(255, 255, 255, (int)(255 * alpha * g.Style.Alpha)));
        }

        // Nome da arma
        if (center_factor < 0.99f) {
            ImGui::PushFont(Framework::Assets::InterSemiBold);
            ImGui::SetWindowFontScale(0.75f * scale);
            ImVec2 text_size = ImGui::CalcTextSize(label);

            ImVec2 text_pos = center + ImVec2(-text_size.x * 0.5f, actual_size.y * 0.35f);

            int text_alpha = (int)(255 * alpha * (1.0f - center_factor) * g.Style.Alpha);
            draw->AddText(text_pos, ImColor(200, 200, 200, text_alpha), label);

            ImGui::SetWindowFontScale(1.0f);
            ImGui::PopFont();
        }

        return pressed;
    }
    inline bool WeaponWheelButton(ImTextureID photo, const char* label, ImVec2 center, float inner_r, float outer_r, float start_angle, float end_angle, bool active, float scale = 1.0f, float alpha = 1.0f) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiID id = window->GetID(label);

        auto normalize_angle = [](float a) {
            while (a < 0) a += IM_PI * 2.0f;
            while (a > IM_PI * 2.0f) a -= IM_PI * 2.0f;
            return a;
        };

        float s_norm = normalize_angle(start_angle);
        float e_norm = normalize_angle(end_angle);

        // Hitbox check
        ImVec2 mouse_pos = ImGui::GetMousePos();
        ImVec2 delta = mouse_pos - center;
        float dist_sq = delta.x * delta.x + delta.y * delta.y;
        float angle = atan2f(delta.y, delta.x);
        if (angle < 0) angle += 2.0f * IM_PI;

        bool hovered = false;
        if (dist_sq >= inner_r * inner_r && dist_sq <= outer_r * outer_r) {
            if (s_norm < e_norm) {
                hovered = (angle >= s_norm && angle <= e_norm);
            } else {
                hovered = (angle >= s_norm || angle <= e_norm);
            }
        }
        
        // We still need to register the item in ImGui
        ImRect bb(center - ImVec2(outer_r, outer_r), center + ImVec2(outer_r, outer_r));
        ImGui::ItemAdd(bb, id);

        bool held = hovered && ImGui::IsMouseDown(0);
        bool pressed = hovered && ImGui::IsMouseReleased(0);

        static std::map<ImGuiID, float> anims;
        anims[id] = ImLerp(anims[id], (hovered || active) ? 1.0f : 0.0f, g.IO.DeltaTime * 10.0f);
        float anim = anims[id];

        ImDrawList* draw = window->DrawList;
        int segments = 40;

        ImVec4 accent = ImVec4(Style.Accent[0], Style.Accent[1], Style.Accent[2], 1.0f);
        ImU32 col_bg = ImGui::GetColorU32(ImLerp(ImVec4(0.06f, 0.06f, 0.07f, 0.8f), ImVec4(accent.x, accent.y, accent.z, 0.2f), anim));
        ImU32 col_border = ImGui::GetColorU32(ImLerp(ImVec4(1, 1, 1, 0.05f), accent, anim));

        // Draw segment
        draw->PathArcTo(center, inner_r, start_angle, end_angle, segments);
        draw->PathArcTo(center, outer_r, end_angle, start_angle, segments);
        draw->PathFillConvex(col_bg);

        draw->PathArcTo(center, inner_r, start_angle, end_angle, segments);
        draw->PathArcTo(center, outer_r, end_angle, start_angle, segments);
        draw->PathStroke(col_border, ImDrawFlags_Closed, 1.5f + (anim * 0.5f));

        // Content position
        float mid_angle = (start_angle + end_angle) * 0.5f;
        float mid_r = (inner_r + outer_r) * 0.5f;
        ImVec2 content_pos = center + ImVec2(cosf(mid_angle) * mid_r, sinf(mid_angle) * mid_r);

        if (photo) {
            ImVec2 img_size = ImVec2(90, 70);
            draw->AddImage(photo, content_pos - img_size * 0.5f, content_pos + img_size * 0.5f, ImVec2(0, 0), ImVec2(1, 1), ImColor(255, 255, 255, (int)(200 + 55 * anim)));
        }

        return pressed;
    }

    inline void DrawWeaponWheelBase(ImVec2 center, float inner_r, float outer_r) {
        ImDrawList* draw = ImGui::GetWindowDrawList();
        ImVec4 accent = ImVec4(Style.Accent[0], Style.Accent[1], Style.Accent[2], 1.0f);
        
        // Background full circles
        draw->AddCircle(center, inner_r, ImGui::GetColorU32(ImVec4(1, 1, 1, 0.03f)), 100, 2.0f);
        draw->AddCircle(center, outer_r, ImGui::GetColorU32(ImVec4(1, 1, 1, 0.03f)), 100, 2.0f);

        // Center hub glow
        draw->AddCircleFilled(center, 40.0f, ImGui::GetColorU32(ImVec4(accent.x, accent.y, accent.z, 0.05f)), 60);
        draw->AddCircle(center, 40.0f, ImGui::GetColorU32(ImVec4(accent.x, accent.y, accent.z, 0.2f)), 60, 1.5f);
    }


    inline float PlexusRadicalInverse(int value, int base) {
        float result = 0.0f;
        float fraction = 1.0f / base;
        while (value > 0) {
            result += (value % base) * fraction;
            value /= base;
            fraction /= base;
        }
        return result;
    }

    // Plexus animado e denso, limitado ao fundo da area principal do menu.
    inline void DrawPlexus(ImDrawList* draw, const ImVec2& pos, const ImVec2& size, float opacity) {
        if (!draw || size.x <= 1.0f || size.y <= 1.0f || opacity <= 0.0f) return;

        constexpr int NodeCount = 300;
        const float scaleX = size.x / Custom::MenuSize.x;
        const float scaleY = size.y / Custom::MenuSize.y;
        const float sidebarWidth = 190.0f * scaleX;
        const float topBarHeight = 60.0f * scaleY;
        const ImVec2 areaMin(pos.x + sidebarWidth + 4.0f * scaleX, pos.y + topBarHeight + 4.0f * scaleY);
        const ImVec2 areaMax(pos.x + size.x - 5.0f * scaleX, pos.y + size.y - 5.0f * scaleY);
        const float areaWidth = areaMax.x - areaMin.x;
        const float areaHeight = areaMax.y - areaMin.y;
        if (areaWidth <= 1.0f || areaHeight <= 1.0f) return;

        const float time = (float)ImGui::GetTime();
        ImVec2 nodes[NodeCount];
        bool redNodes[NodeCount];
        float nodeAlpha[NodeCount];
        float nodeRadii[NodeCount];

        for (int index = 0; index < NodeCount; ++index) {
            const float sequenceX = PlexusRadicalInverse(index + 1, 2);
            const float sequenceY = PlexusRadicalInverse(index + 1, 3);
            const float phase = fmodf((index + 1) * 0.56984029099f, 1.0f) * 6.28318530718f;
            const float speed = 0.32f + fmodf((index + 1) * 0.41421356237f, 1.0f) * 0.34f;
            const float baseX = areaMin.x + sequenceX * areaWidth;
            const float baseY = areaMin.y + sequenceY * areaHeight;
            const float x = baseX + sinf(time * speed + phase) * 16.0f * scaleX;
            const float y = baseY + cosf(time * speed * 0.87f + phase * 1.37f) * 13.0f * scaleY;
            nodes[index] = ImVec2(ImClamp(x, areaMin.x, areaMax.x), ImClamp(y, areaMin.y, areaMax.y));
            redNodes[index] = fmodf((index + 1) * 0.41421356237f, 1.0f) < 0.24f;
            nodeAlpha[index] = 0.50f + fmodf((index + 1) * 0.56984029099f, 1.0f) * 0.32f;
            nodeRadii[index] = (0.85f + fmodf((index + 1) * 0.27182818284f, 1.0f) * 0.85f) * scaleX;
        }

        draw->PushClipRect(areaMin, areaMax, true);
        const float maxLinkLength = 66.0f * scaleX;
        const float maxLinkLengthSq = maxLinkLength * maxLinkLength;
        for (int index = 0; index < NodeCount; ++index) {
            for (int next = index + 1; next < NodeCount; ++next) {
                const float dx = nodes[index].x - nodes[next].x;
                const float dy = nodes[index].y - nodes[next].y;
                const float distanceSq = dx * dx + dy * dy;
                if (distanceSq >= maxLinkLengthSq) continue;

                const float distance = sqrtf(distanceSq);
                const float edgeFade = ImClamp((maxLinkLength - distance) / (maxLinkLength * 0.20f), 0.0f, 1.0f);
                const bool redLink = redNodes[index] || redNodes[next];
                const float lineAlpha = opacity * edgeFade * (redLink ? 0.16f : 0.13f);
                const ImVec4 lineColor = redLink
                    ? ImVec4(1.0f, 0.16f, 0.20f, lineAlpha)
                    : ImVec4(0.82f, 0.86f, 0.94f, lineAlpha);
                draw->AddLine(nodes[index], nodes[next], ImGui::GetColorU32(lineColor), 0.85f * scaleX);

                // Pequenos pontos percorrem algumas conexoes para dar movimento ao plexus.
                const float flowSeed = fmodf((index + 1) * 0.38196601125f + (next + 1) * 0.61803398875f, 1.0f);
                if (flowSeed < 0.07f && edgeFade > 0.35f) {
                    const float flowSpeed = 0.16f + flowSeed * 0.9f;
                    const float flowPhase = fmodf(time * flowSpeed + flowSeed * 13.0f, 1.0f);
                    const ImVec2 flowPoint(
                        nodes[index].x - dx * flowPhase,
                        nodes[index].y - dy * flowPhase);
                    const ImVec4 flowColor = redLink
                        ? ImVec4(1.0f, 0.30f, 0.34f, opacity * 0.82f * edgeFade)
                        : ImVec4(0.96f, 0.98f, 1.0f, opacity * 0.78f * edgeFade);
                    draw->AddCircleFilled(flowPoint, 1.15f * scaleX,
                        ImGui::GetColorU32(flowColor), 8);
                }
            }
        }

        for (int index = 0; index < NodeCount; ++index) {
            const float pulse = 0.82f + 0.18f * sinf(time * 0.8f + index * 0.31f);
            const ImVec4 color = redNodes[index]
                ? ImVec4(1.0f, 0.20f, 0.24f, opacity * nodeAlpha[index] * pulse)
                : ImVec4(0.88f, 0.91f, 0.98f, opacity * nodeAlpha[index] * pulse);
            draw->AddCircleFilled(nodes[index], nodeRadii[index], ImGui::GetColorU32(color), 8);
        }

        draw->PopClipRect();
    }

    inline void DrawSidebarLogo(ImDrawList* draw, const ImVec2& pos, const ImVec2& size, float opacity) {
        if (!draw || !Framework::Assets::SidebarLogo || size.x <= 1.0f || size.y <= 1.0f || opacity <= 0.0f) return;

        const float scale = size.y / Custom::MenuSize.y;
        const float sidebarWidth = 190.0f * (size.x / Custom::MenuSize.x);
        const float logoHeight = 104.0f * scale;
        const float logoWidth = logoHeight * (948.0f / 710.0f);
        const float logoAreaHeight = 120.0f * scale;
        // Alinha os limites ao pixel para manter os traços finos mais nítidos.
        const ImVec2 logoMin(roundf(pos.x + (sidebarWidth - logoWidth) * 0.5f),
            roundf(pos.y + (logoAreaHeight - logoHeight) * 0.5f + 12.0f * scale));
        const ImVec2 logoMax(logoMin.x + roundf(logoWidth), logoMin.y + roundf(logoHeight));
        const ImU32 tint = IM_COL32(255, 255, 255, (int)(ImClamp(opacity, 0.0f, 1.0f) * 255.0f));

        draw->PushClipRect(pos, ImVec2(pos.x + sidebarWidth, pos.y + size.y), true);
        draw->AddImage(Framework::Assets::SidebarLogo, logoMin, logoMax, ImVec2(0, 0), ImVec2(1, 1), tint);
        draw->PopClipRect();
    }

    inline bool ColorSlider(const char* label, float* v, float v_min, float v_max)
    {
        using namespace ImGui;
        ImGuiWindow* window = GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);

        const ImVec2 label_size = CalcTextSize(label, NULL, true);
        float avail_width = ImGui::GetContentRegionAvail().x;
        ImVec2 cursor_pos = window->DC.CursorPos;
        const ImRect frame_bb(ImVec2(cursor_pos.x + 5.0f, cursor_pos.y), ImVec2(cursor_pos.x + avail_width - 5.0f, cursor_pos.y + label_size.y + 12.0f));

        ItemSize(frame_bb, style.FramePadding.y);
        if (!ItemAdd(frame_bb, id)) return false;

        const bool hovered = ItemHoverable(frame_bb, id, 0);
        if (hovered && g.IO.MouseDown[0]) SetActiveID(id, window);

        bool value_changed = false;
        if (g.ActiveId == id) {
            if (g.IO.MouseDown[0]) {
                const ImVec2 slider_start_pos(frame_bb.Min.x, frame_bb.Min.y + label_size.y + style.ItemInnerSpacing.y);
                const float slider_width = frame_bb.GetWidth();
                if (slider_width > 0.0f) {
                    const float mouse_x_clamped = ImClamp(g.IO.MousePos.x, slider_start_pos.x, slider_start_pos.x + slider_width);
                    const float new_value = (mouse_x_clamped - slider_start_pos.x) / slider_width;
                    if (*v != new_value) { *v = new_value; value_changed = true; }
                }
            }
            else { ClearActiveID(); }
        }

        RenderText(frame_bb.Min, label);

        ImRect slider_bar_bb(ImVec2(frame_bb.Min.x, frame_bb.Min.y + label_size.y + style.ItemInnerSpacing.y), ImVec2(frame_bb.Max.x, frame_bb.Min.y + label_size.y + style.ItemInnerSpacing.y + 8.0f));
        const float bar_start_x = slider_bar_bb.Min.x;
        const float bar_width = slider_bar_bb.GetWidth();

        window->DrawList->PushClipRect(slider_bar_bb.Min, slider_bar_bb.Max, true);
        const int num_segments = 100;
        for (int i = 0; i < num_segments; ++i) {
            const float t0 = (float)i / (float)num_segments;
            const float t1 = (float)(i + 1) / (float)num_segments;
            ImVec4 color0 = ImColor::HSV(t0, 1.0f, 1.0f);
            ImVec4 color1 = ImColor::HSV(t1, 1.0f, 1.0f);
            color0.w *= g.Style.Alpha; color1.w *= g.Style.Alpha;
            window->DrawList->AddRectFilledMultiColor(ImVec2(bar_start_x + t0 * bar_width, slider_bar_bb.Min.y), ImVec2(bar_start_x + t1 * bar_width, slider_bar_bb.Max.y), GetColorU32(color0), GetColorU32(color1), GetColorU32(color1), GetColorU32(color0));
        }
        window->DrawList->PopClipRect();

        const float thumb_x = bar_start_x + (*v) * bar_width;
        const ImVec2 thumb_pos = ImVec2(thumb_x, slider_bar_bb.GetCenter().y);
        window->DrawList->AddCircleFilled(thumb_pos, 8.0f, ImColor(255, 255, 255, (int)(255 * g.Style.Alpha)), 16);
        window->DrawList->AddCircle(thumb_pos, 8.0f, ImColor(10, 10, 10, (int)(128 * g.Style.Alpha)), 16, 1.5f);

        return value_changed;
    }

    inline bool ResourceListButton(const char* Label, uint32_t ResourceState, ImVec2 SizeArg, ImGuiButtonFlags flags) {
        ImGuiWindow* Window = ImGui::GetCurrentWindow();
        if (Window->SkipItems || !Custom::ShowMenu) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = Window->GetID(Label);

        float Width = ImGui::GetContentRegionAvail().x - 15.0f;
        float Height = 40.0f;
        ImVec2 size = ImVec2(Width, Height);
        const ImVec2 pos = Window->DC.CursorPos;
        const ImRect bb(pos, pos + size);

        ImGui::ItemSize(size, style.FramePadding.y);
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held, flags);

        struct ResourceBtn_t {
            float HoverAlpha = 0.f;
            float SlideHeld = 0.f;
            float PulsePhase = 0.f;
            float ActiveFactor = 0.f;
        };
        static std::map<ImGuiID, ResourceBtn_t> anim;
        auto it = anim.find(id);
        if (it == anim.end()) { anim.insert({ id, ResourceBtn_t() }); it = anim.find(id); }

        float deltaTime = g.IO.DeltaTime;

        it->second.HoverAlpha = ImLerp(it->second.HoverAlpha, (hovered || held) ? 1.0f : 0.0f, deltaTime * 6.0f);
        float targetActive = (ResourceState == 3) ? 1.0f : 0.0f;
        it->second.ActiveFactor = ImLerp(it->second.ActiveFactor, targetActive, deltaTime * 8.0f);
        float targetSlide = (held) ? Width : 0.0f;
        it->second.SlideHeld = ImLerp(it->second.SlideHeld, targetSlide, deltaTime * 4.0f);

        if (ResourceState == 3) it->second.PulsePhase += deltaTime * 3.0f;
        float pulse = (sin(it->second.PulsePhase) + 1.0f) * 0.5f;

        ImVec4 accentColor = ImVec4(Custom::Style.Accent[0], Custom::Style.Accent[1], Custom::Style.Accent[2], 1.0f);
        ImVec4 baseBg = ImVec4(Custom::Style.ChildBackground[0], Custom::Style.ChildBackground[1], Custom::Style.ChildBackground[2], Custom::Style.ChildAlpha);
        ImVec4 hoverBg = ImVec4(baseBg.x + 0.05f, baseBg.y + 0.05f, baseBg.z + 0.05f, 0.9f);

        if (it->second.ActiveFactor > 0.01f) {
            baseBg = ImLerp(baseBg, ImVec4(accentColor.x, accentColor.y, accentColor.z, 0.15f), 0.5f * it->second.ActiveFactor);
        }

        const float rounding = 6.0f;
        ImU32 colTop = ImGui::GetColorU32(ImLerp(baseBg, hoverBg, it->second.HoverAlpha));
        ImU32 colBot = ImGui::GetColorU32(ImLerp(baseBg, hoverBg, it->second.HoverAlpha * 0.5f));

        Window->DrawList->AddRectFilledMultiColor(bb.Min, bb.Max, colTop, colTop, colBot, colBot);

        if (it->second.SlideHeld > 1.0f) {
            float barWidth = it->second.SlideHeld;
            Window->DrawList->PushClipRect(bb.Min, bb.Max, true);
            ImRect barRect(bb.Min, ImVec2(bb.Min.x + barWidth, bb.Max.y));
            Window->DrawList->AddRectFilled(barRect.Min, barRect.Max, ImGui::GetColorU32(ImVec4(accentColor.x, accentColor.y, accentColor.z, 0.3f)));
            Window->DrawList->AddRectFilledMultiColor(
                ImVec2(barRect.Max.x - 20.0f, barRect.Min.y), barRect.Max,
                ImColor(accentColor.x, accentColor.y, accentColor.z, 0.0f),
                ImColor(accentColor.x, accentColor.y, accentColor.z, 0.8f),
                ImColor(accentColor.x, accentColor.y, accentColor.z, 0.8f),
                ImColor(accentColor.x, accentColor.y, accentColor.z, 0.0f)
            );
            Window->DrawList->PopClipRect();
        }

        float neonAlpha = ImMax(it->second.HoverAlpha * 0.6f, it->second.ActiveFactor);
        if (neonAlpha > 0.01f) {
            ImVec4 glowCol = accentColor;
            glowCol.w = neonAlpha;
            Custom::DrawNeonBorder(Window->DrawList, bb.Min, size, rounding, glowCol, 1.5f, 4, 3.0f);
        }
        else {
            Window->DrawList->AddRect(bb.Min, bb.Max, ImGui::GetColorU32(ImVec4(Custom::Style.Border[0], Custom::Style.Border[1], Custom::Style.Border[2], Custom::Style.Border[3])), rounding);
        }

        ImFont* Font = Framework::Assets::InterSemiBold ? Framework::Assets::InterSemiBold : g.Font;
        ImGui::PushFont(Font);
        const ImVec2 LabelSize = Font->CalcTextSizeA(Font->FontSize, FLT_MAX, 0, Label);
        ImVec2 textPos = ImVec2(bb.Min.x + 15.0f, bb.Min.y + (Height - LabelSize.y) / 2);
        Window->DrawList->AddText(textPos + ImVec2(1, 1), ImColor(0, 0, 0, 150), Label);
        ImU32 textCol = (hovered || ResourceState == 3) ? IM_COL32(255, 255, 255, 255) : IM_COL32(200, 200, 200, 255);
        Window->DrawList->AddText(textPos, textCol, Label);
        ImGui::PopFont();

        float dotRadius = 4.0f;
        ImVec2 circlePos = ImVec2(bb.Max.x - 20, bb.GetCenter().y);
        if (it->second.ActiveFactor > 0.01f) {
            float pulseRadius = dotRadius + 2.0f + (3.0f * pulse);
            float pulseAlpha = (0.6f - (0.4f * pulse)) * it->second.ActiveFactor;
            Window->DrawList->AddCircleFilled(circlePos, pulseRadius, ImColor(accentColor.x, accentColor.y, accentColor.z, pulseAlpha));
            Window->DrawList->AddCircleFilled(circlePos, dotRadius, ImColor(accentColor.x, accentColor.y, accentColor.z, it->second.ActiveFactor));
            Window->DrawList->AddCircleFilled(circlePos, 1.5f, ImColor(1.0f, 1.0f, 1.0f, 0.8f * it->second.ActiveFactor));
        }
        if (it->second.ActiveFactor < 0.99f) {
            float grayAlpha = 1.0f - it->second.ActiveFactor;
            Window->DrawList->AddCircleFilled(circlePos, dotRadius, ImColor(0.3f, 0.3f, 0.3f, grayAlpha));
            Window->DrawList->AddCircle(circlePos, dotRadius, ImColor(0.5f, 0.5f, 0.5f, 0.5f * grayAlpha));
        }

        if (ResourceState == 3 && it->second.SlideHeld >= Width - 2.0f) {
            it->second.SlideHeld = 0.0f;
            return true;
        }
        return false;
    }

    inline void DrawLoginBackground(ImVec2 Size) {
        const ImVec2 pos = ImGui::GetWindowPos();
        ImDrawList* draw = ImGui::GetWindowDrawList();

        float Rounding = 12.0f;
        ImVec4 colBg = ImVec4(0.04f, 0.04f, 0.04f, 1.0f); // Darker background for login

        // Fundo principal (Solid Dark)
        draw->AddRectFilled(pos, ImVec2(pos.x + Size.x, pos.y + Size.y), ImGui::GetColorU32(colBg), Rounding);
        
        // Borda muito suave (quase invisível)
        draw->AddRect(pos, ImVec2(pos.x + Size.x, pos.y + Size.y), ImColor(40, 40, 40, 150), Rounding);
    }

    inline bool LoginCheckbox(const char* label, bool* v) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);

        ImGui::PushFont(Framework::Assets::InterSemiBold);
        const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);
        ImGui::PopFont();

        float switch_w = 32.0f;
        float switch_h = 16.0f;
        float spacing = 10.0f;
        
        ImVec2 pos = window->DC.CursorPos;
        ImVec2 size = ImVec2(label_size.x + spacing + switch_w, ImMax(label_size.y, switch_h));
        const ImRect bb(pos, pos + size);

        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);
        if (pressed) {
            *v = !(*v);
            ImGui::MarkItemEdited(id);
        }

        static std::map<ImGuiID, float> anims;
        float& anim = anims[id];
        anim = ImLerp(anim, *v ? 1.0f : 0.0f, g.IO.DeltaTime * 12.0f);

        // Draw Label
        window->DrawList->AddText(ImVec2(pos.x, pos.y + (size.y - label_size.y) * 0.5f), ImGui::GetColorU32(ImVec4(1, 1, 1, 0.8f)), label);

        // Draw Switch Background
        ImVec2 switch_pos = ImVec2(pos.x + label_size.x + spacing, pos.y + (size.y - switch_h) * 0.5f);
        ImRect switch_bb(switch_pos, ImVec2(switch_pos.x + switch_w, switch_pos.y + switch_h));
        float rounding = switch_h * 0.5f;

        window->DrawList->AddRectFilled(switch_bb.Min, switch_bb.Max, ImGui::GetColorU32(ImVec4(0.1f, 0.1f, 0.1f, 1.0f)), rounding);
        
        ImVec4 accent = ImVec4(Custom::Style.Accent[0], Custom::Style.Accent[1], Custom::Style.Accent[2], 1.0f);
        if (anim > 0.01f) {
            window->DrawList->AddRectFilled(switch_bb.Min, switch_bb.Max, ImGui::GetColorU32(ImVec4(accent.x, accent.y, accent.z, anim)), rounding);
        }

        // Knob
        float knob_radius = (switch_h * 0.5f) - 2.0f;
        float knob_x = switch_bb.Min.x + rounding + (anim * (switch_w - switch_h));
        window->DrawList->AddCircleFilled(ImVec2(knob_x, switch_bb.GetCenter().y), knob_radius, ImColor(255, 255, 255));

        return pressed;
    }

    inline void DrawBackground(ImVec2 Size) {
        const ImVec2 pos = ImGui::GetWindowPos();
        ImDrawList* draw = ImGui::GetWindowDrawList();

        float Rounding = 10.0f;
        float SideBarWidth = 190.0f * (Size.x / Custom::MenuSize.x);
        float TopBarHeight = 60.0f * (Size.y / Custom::MenuSize.y);

        ImVec4 colBase = ImVec4(Custom::Style.Accent[0], Custom::Style.Accent[1], Custom::Style.Accent[2], 1.0f);
        ImVec4 colBg = ImVec4(Custom::Style.Background[0], Custom::Style.Background[1], Custom::Style.Background[2], Custom::Style.BackgroundAlpha);
        ImVec4 colSide = ImVec4(Custom::Style.SideBar[0], Custom::Style.SideBar[1], Custom::Style.SideBar[2], Custom::Style.SideBarAlpha);
        ImVec4 colSideGrad = ImVec4(Custom::Style.SideBar[0] * 0.7f, Custom::Style.SideBar[1] * 0.7f, Custom::Style.SideBar[2] * 0.7f, Custom::Style.SideBarAlpha);
        ImVec4 colBord = ImVec4(Custom::Style.Border[0], Custom::Style.Border[1], Custom::Style.Border[2], Custom::Style.GlobalAlpha);

        float time = (float)ImGui::GetTime();
        draw->AddRectFilled(pos, ImVec2(pos.x + Size.x, pos.y + Size.y), ImGui::GetColorU32(colBg), Rounding);
        DrawPlexus(draw, pos, Size, ImGui::GetStyle().Alpha);
        draw->AddRectFilledMultiColor(
            pos, ImVec2(pos.x + SideBarWidth, pos.y + Size.y),
            ImGui::GetColorU32(colSide), ImGui::GetColorU32(colSide),
            ImGui::GetColorU32(colSideGrad), ImGui::GetColorU32(colSideGrad)
        );

        float userPanelHeight = 60.0f * (Size.y / Custom::MenuSize.y);
        float userPanelY = pos.y + Size.y - userPanelHeight - 15;
        ImVec2 userPanelMin = ImVec2(pos.x + 10, userPanelY);
        ImVec2 userPanelMax = ImVec2(pos.x + SideBarWidth - 10, pos.y + Size.y - 15);
        ImVec2 userPanelSize = ImVec2(userPanelMax.x - userPanelMin.x, userPanelMax.y - userPanelMin.y);
        float userPanelRounding = 10.0f;

        ImU32 wmBgTop = ImGui::GetColorU32(ImVec4(0.058f, 0.058f, 0.066f, Style.GlobalAlpha));
        ImU32 wmBgBot = ImGui::GetColorU32(ImVec4(0.019f, 0.019f, 0.027f, Style.GlobalAlpha));

        draw->AddRectFilledMultiColor(userPanelMin, userPanelMax, wmBgTop, wmBgTop, wmBgBot, wmBgBot, userPanelRounding);

        draw->PushClipRect(ImVec2(userPanelMin.x + 1, userPanelMin.y + 1), ImVec2(userPanelMax.x - 1, userPanelMax.y - 1), true);
        float sweepSpeed = 120.0f;
        float sweepW = 60.0f;
        float sweepX = userPanelMin.x + fmodf(time * sweepSpeed, userPanelSize.x + sweepW * 4) - sweepW;

        draw->AddRectFilledMultiColor(
            ImVec2(sweepX, userPanelMin.y), ImVec2(sweepX + sweepW, userPanelMax.y),
            ImGui::GetColorU32(ImVec4(1, 1, 1, 0)), ImGui::GetColorU32(ImVec4(1, 1, 1, 0.1f)),
            ImGui::GetColorU32(ImVec4(1, 1, 1, 0.1f)), ImGui::GetColorU32(ImVec4(1, 1, 1, 0))
        );
        draw->PopClipRect();

        float avatarRadius = floorf(24.0f * (Size.y / Custom::MenuSize.y));
        ImVec2 avatarCenter = ImVec2(floorf(userPanelMin.x + avatarRadius + 10), floorf(userPanelMin.y + userPanelSize.y * 0.5f));
        
        // Brilho externo do avatar (ajustado para nitidez)
        for (int i = 1; i <= 3; i++) {
            draw->AddCircle(avatarCenter, avatarRadius + (float)i * 1.2f, ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 0.12f / i)), 64, 1.0f);
        }

        draw->AddCircle(avatarCenter, avatarRadius + 1.0f, ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 0.2f)), 64, 1.5f);
        draw->AddCircleFilled(avatarCenter, avatarRadius, ImGui::GetColorU32(ImVec4(0.078f, 0.078f, 0.086f, 1.0f)), 64);
        draw->AddCircle(avatarCenter, avatarRadius, ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 0.9f)), 64, 1.5f);

        if (Framework::Assets::ProfileAvatar) {
            // Renderiza a imagem levemente menor que o círculo para um efeito de borda mais limpo
            float imgRadius = avatarRadius - 0.5f; 
            draw->AddImageRounded(Framework::Assets::ProfileAvatar, 
                ImVec2(avatarCenter.x - imgRadius, avatarCenter.y - imgRadius), 
                ImVec2(avatarCenter.x + imgRadius, avatarCenter.y + imgRadius), 
                ImVec2(0, 0), ImVec2(1, 1), ImColor(255, 255, 255, 255), imgRadius);
        }
        else if (Framework::Assets::FontAwesomeSolid) {
            ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
            const char* icon = "\uf449";
            ImVec2 iconSize = ImGui::CalcTextSize(icon);
            ImVec2 iconPos = ImVec2(avatarCenter.x - iconSize.x / 2, avatarCenter.y - iconSize.y / 2);
            draw->AddText(iconPos, ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 0.4f)), icon);
            draw->AddText(iconPos, ImGui::GetColorU32(ImVec4(1.0f, 1.0f, 1.0f, 1.0f)), icon);
            ImGui::PopFont();
        }

        float textStartX = avatarCenter.x + avatarRadius + 12;
        draw->AddText(ImVec2(textStartX, userPanelMin.y + userPanelSize.y * 0.5f - 18), ImGui::GetColorU32(ImVec4(1, 1, 1, 1)), g_Options.General.UserName.c_str());
        // Status ao lado do Ghostface, no mesmo formato da previa: ponto + Menu On.
        const ImVec2 statusPos(textStartX, userPanelMin.y + userPanelSize.y * 0.5f + 2.0f);
        draw->AddCircleFilled(ImVec2(statusPos.x + 4.0f, statusPos.y + 7.0f), 3.0f,
            ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 1.0f)), 12);
        draw->AddText(ImVec2(statusPos.x + 13.0f, statusPos.y),
            ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 1.0f)),
            g_Options.General.UserRole.c_str());

        Custom::DrawNeonBorder(draw, userPanelMin, userPanelSize, userPanelRounding, ImVec4(colBase.x, colBase.y, colBase.z, 0.7f), 1.0f, 2, 2.5f);

        draw->AddRectFilled(ImVec2(pos.x + SideBarWidth, pos.y), ImVec2(pos.x + Size.x, pos.y + TopBarHeight), ImGui::GetColorU32(colSide), Rounding, ImDrawFlags_RoundCornersTopRight);

        draw->AddRectFilledMultiColor(
            ImVec2(pos.x + SideBarWidth, pos.y + TopBarHeight), ImVec2(pos.x + Size.x, pos.y + TopBarHeight + 20),
            ImGui::GetColorU32(ImVec4(0, 0, 0, 0.2f)), ImGui::GetColorU32(ImVec4(0, 0, 0, 0.2f)),
            ImGui::GetColorU32(ImVec4(0, 0, 0, 0.0f)), ImGui::GetColorU32(ImVec4(0, 0, 0, 0.0f))
        );

        float splitX = floorf(pos.x + SideBarWidth) + 0.5f;
        float splitY = floorf(pos.y + TopBarHeight) + 0.5f;
        float lineThick = 1.5f;
        float cornerRad = 10.0f;
        ImVec2 arcCenter = ImVec2(splitX + cornerRad, splitY + cornerRad);

        ImU32 colSolid = ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 0.8f));
        ImU32 colTrans = ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 0.0f));

        int glowSteps = 6;
        float maxGlowAlpha = 0.20f;

        for (int i = 1; i <= glowSteps; i++) {
            float factor = (float)i / glowSteps;
            float g_alpha = maxGlowAlpha * (1.0f - factor) * (1.0f - factor);
            ImU32 g_colSolid = ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, g_alpha));
            ImU32 g_colTrans = ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 0.0f));
            draw->AddRectFilledMultiColor(ImVec2(splitX + cornerRad, splitY + lineThick / 2.0f + i), ImVec2(pos.x + Size.x - 10.0f, splitY + lineThick / 2.0f + i + 1.0f), g_colSolid, g_colTrans, g_colTrans, g_colSolid);
        }

        draw->AddRectFilledMultiColor(ImVec2(splitX + cornerRad, splitY - lineThick / 2.0f), ImVec2(pos.x + Size.x - 10.0f, splitY + lineThick / 2.0f), colSolid, colTrans, colTrans, colSolid);

        for (int i = 1; i <= glowSteps; i++) {
            float factor = (float)i / glowSteps;
            float g_alpha = maxGlowAlpha * (1.0f - factor) * (1.0f - factor);
            ImU32 g_colSolid = ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, g_alpha));
            ImU32 g_colTrans = ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, 0.0f));
            draw->AddRectFilledMultiColor(ImVec2(splitX + lineThick / 2.0f + i, splitY + cornerRad), ImVec2(splitX + lineThick / 2.0f + i + 1.0f, pos.y + Size.y - Rounding), g_colSolid, g_colSolid, g_colTrans, g_colTrans);
        }

        draw->AddRectFilledMultiColor(ImVec2(splitX - lineThick / 2.0f, splitY + cornerRad), ImVec2(splitX + lineThick / 2.0f, pos.y + Size.y - Rounding), colSolid, colSolid, colTrans, colTrans);

        for (int i = 1; i <= glowSteps; i++) {
            float factor = (float)i / glowSteps;
            float g_alpha = maxGlowAlpha * (1.0f - factor) * (1.0f - factor);
            ImU32 g_colSolid = ImGui::GetColorU32(ImVec4(colBase.x, colBase.y, colBase.z, g_alpha));
            float currentRadius = cornerRad - (float)i;
            if (currentRadius > 0.0f) {
                draw->PathArcTo(arcCenter, currentRadius, IM_PI, 1.5f * IM_PI, 24);
                draw->PathStroke(g_colSolid, 0, 1.5f);
            }
        }

        draw->PathArcTo(arcCenter, cornerRad, IM_PI, 1.5f * IM_PI, 24);
        draw->PathStroke(colSolid, 0, lineThick);

        std::string translatedBuild = Localization::Get("Build: Private") + " | " + std::to_string(Cheat::g_Fivem.BuildNumber);
        if (Framework::Assets::InterBold) ImGui::PushFont(Framework::Assets::InterBold);
        ImVec2 textSize = ImGui::CalcTextSize(translatedBuild.c_str());
        draw->AddText(ImVec2(pos.x + Size.x - textSize.x - 15, pos.y + Size.y - textSize.y - 10),
            ImGui::GetColorU32(ImVec4(1.0f, 1.0f, 1.0f, 0.31f)), translatedBuild.c_str());
        if (Framework::Assets::InterBold) ImGui::PopFont();

        draw->AddRect(pos, ImVec2(pos.x + Size.x, pos.y + Size.y), ImGui::GetColorU32(colBord), Rounding);
    }
}
