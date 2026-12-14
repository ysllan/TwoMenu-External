#define NOMINMAX
#include "PlayerESP.hpp"
#include <cmath>
#include <algorithm>
#include <string>
#include <Cheat/SDK/Fivem.hpp>
#include <Cheat/Cheat.hpp>
#include <Cheat/Config/Options.hpp>
#include <Framework/Render/Assets/Custom.hpp> 
#include <Cheat/Shellcode/Shellcode.hpp>

struct Position
{
	ImVec2 Pos;
};

struct BoxT
{
	int x, y, w, h;
};

struct BoundsT
{
	float Left, Right, Top, Bottom;
};

BoundsT Bounds;

struct BoneT
{
	ImVec2 Screen;
	Vector3D Bone;
	bool OnScreen;
};

int m_iBottomAdd = 2;

namespace Draw
{
	void DrawRectangle(float x, float y, float Width, float Height, ImU32 Color)
	{
		if (x < 0 || y < 0 || x > 3840 || y > 2160)
			return;
		ImGui::GetBackgroundDrawList()->AddRectFilled({ x, y }, { x + Width, y + Height }, Color);
	}

	void DrawRectangle2(float x, float y, float width, float height, ImU32 color)
	{
		if (x < 0 || y < 0 || x > 3840 || y > 2160)
			return;
		ImGui::GetBackgroundDrawList()->AddRect({ x, y }, { x + width, y + height }, color);
	}

	void mDrawText(float x, float y, const std::string& str, ImColor color, bool shadow, bool center)
	{
		ImGuiContext& g = *GImGui;
		if (str.empty()) return;
		if (x < 0 || y < 0 || x > 3840 || y > 2160) return;

		ImGui::PushFont(Framework::Assets::InterBold12);
		ImVec2 origin{ };
		std::string sanitized = str;
		std::transform(sanitized.begin(), sanitized.end(), sanitized.begin(), ::tolower);
		if (!sanitized.empty()) sanitized[0] = std::toupper(sanitized[0]);
		ImVec2 size = ImGui::CalcTextSize(sanitized.c_str(), 0, false, -1.0f);
		if (center) origin = ImVec2(size.x / 2, size.y / 2);
		x = (x - origin.x);

		if (shadow)
		{
			const auto outline_color{ ImColor(0.f, 0.f, 0.f, 0.8f * color.Value.w) };
			for (int x1 = -1; x1 <= 1; x1++) {
				for (int y1 = -1; y1 <= 1; y1++) {
					if (x1 == 0 && y1 == 0) continue;
					ImGui::GetBackgroundDrawList()->AddText({ x + x1, y + y1 }, outline_color, sanitized.c_str());
				}
			}
		}
		ImGui::GetBackgroundDrawList()->AddText({ x, y }, color, sanitized.c_str());
		ImGui::PopFont();
	}
}

namespace Cheat
{
	void ESP::Players()
	{
		if (!g_Fivem.GetLocalPlayerInfo().Ped)
			return;

		for (Cheat::Entity& Current : g_Fivem.GetEntitiyList()) {

			if (!g_Options.Visuals.ESP.Players.Enabled)
				continue;

			if (Current.StaticInfo.bIsNPC && !g_Options.Visuals.ESP.Players.ShowNPCs)
				continue;

			bool isDead = (Current.StaticInfo.Ped->GetHealth() <= 0);
			bool isInvisible = !g_Fivem.IsVisibleToScript((uintptr_t)Current.StaticInfo.Ped);

			if (isInvisible && (!g_Options.Visuals.ESP.Players.AdminESP || isDead))
				continue;

			bool useRainbow = (isInvisible && g_Options.Visuals.ESP.Players.AdminESP && !isDead);

			Vector3D PedCoordinates = Current.Cordinates;
			float Distance = PedCoordinates.DistTo(g_Fivem.GetLocalPlayerInfo().WorldPos);

			if (useRainbow)
			{
				std::string AdminName = (Current.StaticInfo.Name.empty() || Current.StaticInfo.bIsNPC) ? XorStr("NPC") : Current.StaticInfo.Name;
				AdminListManager::detected_admins.push_back({ AdminName, (int)Distance });
			}

			if (Current.StaticInfo.bIsLocalPlayer) {
				if (!g_Options.Visuals.ESP.Players.ShowLocalPlayer && !useRainbow)
					continue;
			}

			if (Distance > g_Options.Visuals.ESP.Players.RenderDistance)
				continue;

			ImColor RainbowColor;
			if (useRainbow)
			{
				float hue = (float)(ImGui::GetTime() * 0.5f);
				hue -= (int)hue;
				float r, g, b;
				ImGui::ColorConvertHSVtoRGB(hue, 1.0f, 1.0f, r, g, b);
				RainbowColor = ImColor(r, g, b, 1.0f);
			}

			ImColor TargetColor = useRainbow ? RainbowColor : Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.SkeletonColor);
			if (g_Options.Visuals.ESP.Players.VisibleOnly && !Current.Visible && !useRainbow)
			{
				TargetColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.InvisibleColor);
			}
			else if (Current.StaticInfo.bIsFriend)
			{
				TargetColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.FriendColor);
			}

			ImColor TextColor = useRainbow ? RainbowColor : Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.TextColor);
			if (g_Options.Visuals.ESP.Players.VisibleOnly && !Current.Visible && !useRainbow)
			{
				TextColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.InvisibleColor);
			}
			else if (Current.StaticInfo.bIsFriend)
			{
				TextColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.FriendColor);
			}

			ImVec2 BottomPos = g_Fivem.WorldToScreen(PedCoordinates - Vector3D(0, 0, 1.0f));
			ImVec2 TopPos = g_Fivem.WorldToScreen(PedCoordinates + Vector3D(0, 0, 0.9f));

			if (!g_Fivem.IsOnScreen(BottomPos) && !g_Fivem.IsOnScreen(TopPos))
				continue;

			float BoxHeight = std::abs(BottomPos.y - TopPos.y);
			float BoxWidth = BoxHeight * 0.45f;
			float BoxX = TopPos.x - (BoxWidth / 2.0f);
			float BoxY = TopPos.y;

			if (g_Options.Visuals.ESP.Players.HeadPoint)
			{
				ImVec2 Head = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_Head));
				if (g_Fivem.IsOnScreen(Head))
				{
					float CircleRadius = BoxHeight / 22.0f;
					ImGui::GetBackgroundDrawList()->AddCircleFilled(Head, CircleRadius, TargetColor, 0);
				}
			}

			ImVec2 Padding[4] = { ImVec2(0, 0), ImVec2(0, 0), ImVec2(0, 0), ImVec2(0, 0) };

			if (g_Options.Visuals.ESP.Players.Box)
			{
				float lineW = BoxWidth / 4.0f;
				float lineH = BoxHeight / 4.0f;
				ImColor BoxCol = useRainbow ? RainbowColor : Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.BoxColor);
				if (g_Options.Visuals.ESP.Players.VisibleOnly && !Current.Visible && !useRainbow)
				{
					BoxCol = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.InvisibleColor);
				}
				else if (Current.StaticInfo.bIsFriend)
				{
					BoxCol = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.FriendColor);
				}
				
				ImColor OutlineCol = ImColor(0, 0, 0, 255);
				float Thickness = 1.0f;
				auto DrawList = ImGui::GetBackgroundDrawList();
				auto DrawCornerLine = [&](ImVec2 p1, ImVec2 p2) {
					DrawList->AddLine(p1, p2, OutlineCol, Thickness + 2.0f);
					DrawList->AddLine(p1, p2, BoxCol, Thickness);
					};
				DrawCornerLine({ BoxX, BoxY }, { BoxX + lineW, BoxY });
				DrawCornerLine({ BoxX, BoxY }, { BoxX, BoxY + lineH });
				DrawCornerLine({ BoxX + BoxWidth, BoxY }, { BoxX + BoxWidth - lineW, BoxY });
				DrawCornerLine({ BoxX + BoxWidth, BoxY }, { BoxX + BoxWidth, BoxY + lineH });
				DrawCornerLine({ BoxX, BoxY + BoxHeight }, { BoxX + lineW, BoxY + BoxHeight });
				DrawCornerLine({ BoxX, BoxY + BoxHeight }, { BoxX, BoxY + BoxHeight - lineH });
				DrawCornerLine({ BoxX + BoxWidth, BoxY + BoxHeight }, { BoxX + BoxWidth - lineW, BoxY + BoxHeight });
				DrawCornerLine({ BoxX + BoxWidth, BoxY + BoxHeight }, { BoxX + BoxWidth, BoxY + BoxHeight - lineH });
				Padding[0].y += 3; Padding[1].x += 3; Padding[2].y += 3; Padding[3].x += 3;
			}

			ImVec2 Pelvis = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_Pelvis));

			if (g_Options.Visuals.ESP.Players.Skeleton)
			{
				ImVec2 Neck = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_Neck_1));
				ImVec2 LeftClavicle = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_L_Clavicle));
				ImVec2 RightClavicle = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_R_Clavicle));
				ImVec2 LeftUperarm = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_L_UpperArm));
				ImVec2 RightUperarm = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_R_UpperArm));
				ImVec2 RightFormArm = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_R_Forearm));
				ImVec2 LeftFormArm = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_L_Forearm));
				ImVec2 RightHand = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_R_Hand));
				ImVec2 LeftHand = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_L_Hand));
				ImVec2 LeftThigh = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_L_Thigh));
				ImVec2 LeftCalf = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_L_Calf));
				ImVec2 RightThigh = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_R_Thigh));
				ImVec2 RightCalf = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_R_Calf));
				ImVec2 LeftFoot = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_L_Foot));
				ImVec2 RightFoot = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(Current, SKEL_R_Foot));

				ImColor SkeletonColor = useRainbow ? RainbowColor : (Current.StaticInfo.bIsFriend ? Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.FriendSkeletonColor) : Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.SkeletonColor));
				if (g_Options.Visuals.ESP.Players.VisibleOnly && !Current.Visible && !useRainbow)
				{
					SkeletonColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.InvisibleColor);
				}
				else if (Current.StaticInfo.bIsFriend)
				{
					SkeletonColor = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.FriendColor);
				}

				auto DrawLine = [&](ImVec2 p1, ImVec2 p2) {
					if (g_Fivem.IsOnScreen(p1) && g_Fivem.IsOnScreen(p2))
						ImGui::GetBackgroundDrawList()->AddLine(p1, p2, SkeletonColor, 1.f);
					};
				DrawLine(Neck, RightClavicle); DrawLine(Neck, LeftClavicle); DrawLine(RightClavicle, RightUperarm); DrawLine(LeftClavicle, LeftUperarm);
				DrawLine(RightUperarm, RightFormArm); DrawLine(LeftUperarm, LeftFormArm); DrawLine(RightFormArm, RightHand); DrawLine(LeftFormArm, LeftHand);
				DrawLine(Neck, Pelvis); DrawLine(Pelvis, LeftThigh); DrawLine(Pelvis, RightThigh); DrawLine(LeftThigh, LeftCalf); DrawLine(RightThigh, RightCalf);
				DrawLine(LeftCalf, LeftFoot); DrawLine(RightCalf, RightFoot);
			}

			if (g_Options.Visuals.ESP.Players.HealthBar)
			{
				float Health = Current.StaticInfo.Ped->GetHealth();
				float MaxHealth = Current.StaticInfo.Ped->GetMaxHealth();
				
				ImColor health_color = Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.HealthBarColor);
				if (health_color.Value.w <= 0.01f) 
				{
					health_color = ImColor(150, (int)(std::min)(255.0f, Health * 225.0f / MaxHealth), 0);
				}

				const int bar_size = std::clamp(int((Health * BoxHeight) / MaxHealth), 0, (int)BoxHeight);
				float BarX = BoxX - 6 - Padding[0].x;
				float BarY = BoxY;
				Draw::DrawRectangle(BarX, BarY - 1, 4, BoxHeight + 2, ImColor(0, 0, 0, 180));
				Draw::DrawRectangle(BarX + 1, BarY + (BoxHeight - bar_size), 2, bar_size, health_color);
				Padding[0].x += 6;
			}

			if (g_Options.Visuals.ESP.Players.ArmorBar)
			{
				float Armor = Current.StaticInfo.Ped->GetArmor();
				float MaxArmor = 100;
				if (Armor > 0)
				{
					const int bar_size = std::clamp(int((Armor * BoxHeight) / MaxArmor), 0, (int)BoxHeight);
					float BarX = BoxX + BoxWidth + 2 + Padding[1].x;
					float BarY = BoxY;
					Draw::DrawRectangle(BarX, BarY - 1, 4, BoxHeight + 2, ImColor(0, 0, 0, 180));
					Draw::DrawRectangle(BarX + 1, BarY + (BoxHeight - bar_size), 2, bar_size, Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.ArmorColor));
					Padding[1].x += 6;
				}
			}

			if (g_Options.Visuals.ESP.Players.Name)
			{
				std::string DisplayString = (Current.StaticInfo.Name.empty() || Current.StaticInfo.bIsNPC) ? XorStr("NPC") : Current.StaticInfo.Name;
				if (g_Options.Visuals.ESP.Players.Distance && !Current.StaticInfo.bIsLocalPlayer) DisplayString += XorStr(" [") + std::to_string((int)Distance) + XorStr("m]");
				Draw::mDrawText(BoxX + (BoxWidth / 2), BoxY - 15 - Padding[2].y, DisplayString, TextColor, true, true);
				Padding[2].y += g_Options.General.FontHeight;
			}
			else if (g_Options.Visuals.ESP.Players.Distance && !Current.StaticInfo.bIsLocalPlayer)
			{
				std::string DisplayString = XorStr("[") + std::to_string((int)Distance) + XorStr("m]");
				Draw::mDrawText(BoxX + (BoxWidth / 2), BoxY - 15 - Padding[2].y, DisplayString, TextColor, true, true);
				Padding[2].y += g_Options.General.FontHeight;
			}

			if (g_Options.Visuals.ESP.Players.WeaponName)
			{
				CWeaponManager* WeaponManager = Current.StaticInfo.Ped->GetWeaponManager();
				if (WeaponManager)
				{
					CWeaponInfo* WeaponInfo = WeaponManager->GetWeaponInfo();
					if (WeaponInfo)
					{
						std::string WeaponName = WeaponInfo->GetWeaponName();
						if (!WeaponName.empty())
						{
							Draw::mDrawText(BoxX + (BoxWidth / 2), BoxY + BoxHeight + 2 + Padding[3].y, WeaponName, TextColor, true, true);
							Padding[3].y += g_Options.General.FontHeight;
						}
					}
				}
			}

			if (!Current.StaticInfo.bIsLocalPlayer)
			{
				if (g_Options.Visuals.ESP.Players.SnapLines || useRainbow)
				{
					ImColor LineColor = useRainbow ? RainbowColor : Framework::Misc::Float4ToImColor(g_Options.Visuals.ESP.Players.SnapLinesColor);

					Cheat::Entity LocalEntity;
					LocalEntity.StaticInfo.Ped = g_Fivem.GetLocalPlayerInfo().Ped;
					ImVec2 LocalPelvis = g_Fivem.WorldToScreen(g_Fivem.GetBonePosVec3(LocalEntity, SKEL_Pelvis));

					ImVec2 StartPos = (g_Fivem.IsOnScreen(LocalPelvis)) ? LocalPelvis : g_Fivem.GetLocalPlayerInfo().ScreenPos;

					if (g_Fivem.IsOnScreen(Pelvis))
					{
						ImGui::GetBackgroundDrawList()->AddLine(StartPos, Pelvis, LineColor, 1.0f);
					}
				}
			}
		}
	}
}
