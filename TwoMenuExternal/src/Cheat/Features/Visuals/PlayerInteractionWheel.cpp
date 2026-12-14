#include "PlayerInteractionWheel.hpp"
#include "InteractionWheelState.hpp"
#include <Cheat/Config/Options.hpp>
#include <Cheat/Features/Misc/Exploits.hpp>
#include <Cheat/SDK/Fivem.hpp>
#include <Framework/Render/Assets.hpp>
#include <Framework/Render/Assets/Custom.hpp>
#include <Framework/Render/Overlay.hpp>
#include <Cheat/Cheat.hpp>
#include <Dependencies/ImGui/imgui.h>
#include <Dependencies/ImGui/imgui_internal.h>
#include <cmath>
#include <vector>
namespace Cheat
{
	static ImColor GetColor(float* col)
	{
		return ImColor(col[2], col[1], col[0], 1.0f);
	}
	namespace Features::Visuals
	{
		struct PIW_SliceInfo {
			const char* Icon;
			const char* Label;
		};
		static PIW_SliceInfo GetActionInfo(int actionId) {
			switch (actionId) {
			case 1: return { ICON_FA_HEART_PULSE, XorStr("Heal & Armor") };
			case 2: return { ICON_FA_SHIELD_HALVED, XorStr("God Mode") };
			case 3: return { ICON_FA_GHOST, XorStr("Invisible") };
			case 4: return { ICON_FA_LOCATION_DOT, XorStr("Teleport Way") };
			case 5: return { ICON_FA_PERSON_WALKING_ARROW_RIGHT, XorStr("Noclip") };
			case 6: return { ICON_FA_USER_SHIELD, XorStr("Anti-Aim") };
			case 7: return { ICON_FA_USER_SHIELD, XorStr("Solo Session") };
			case 8: return { ICON_FA_CAR, XorStr("Puxar Veiculo") };
			case 9: return { ICON_FA_BURST, XorStr("Explosive Ammo") };
			case 10: return { ICON_FA_FIRE, XorStr("Fire Ammo") };
			case 11: return { ICON_FA_SKULL, XorStr("Suicide") };
			case 12: return { ICON_FA_USER_PEN, XorStr("Copiar Roupa") };
			case 13: return { ICON_FA_USER_PLUS, XorStr("Add Amigo") };
			case 14: return { ICON_FA_LOCATION_DOT, XorStr("Teleportar") };
			case 15: return { ICON_FA_EYE, XorStr("Spectate") };
			default: return { ICON_FA_BAN, XorStr("None") };
			}
		}
		static void ExecuteAction(int actionId, CPed* targetPed = nullptr) {
			auto localPlayer = g_Fivem.GetLocalPlayerInfo();
			if (!localPlayer.Ped) return;
			CPed* activePed = targetPed ? targetPed : localPlayer.Ped;
			bool isLocal = (activePed == localPlayer.Ped);
			switch (actionId) {
			case 1: 
				activePed->SetHealth(200.0f);
				activePed->SetArmor(100.0f);
				break;
			case 2: 
				if (isLocal) {
					::g_Options.Misc.Exploits.LocalPlayer.Invencible = !::g_Options.Misc.Exploits.LocalPlayer.Invencible;
				}
				else {
					activePed->GodMode(true);
				}
				break;
			case 3: 
				if (isLocal) {
					::g_Options.Misc.Exploits.LocalPlayer.Invisible = !::g_Options.Misc.Exploits.LocalPlayer.Invisible;
					Exploits::SetInvisible(::g_Options.Misc.Exploits.LocalPlayer.Invisible);
				}
				break;
			case 4: 
			{
				if (isLocal) {
					Vector3D Waypoint = g_Fivem.GetWaypoint();
					if (Waypoint.x != 0 || Waypoint.y != 0) {
						uint64_t Object = (uint64_t)activePed, Navigation = activePed->GetNavigation(), ModelInfo = activePed->GetModelInfo();
						if (activePed->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle)) {
							CVehicle* Veh = activePed->GetLastVehicle();
							if (Veh) { Object = (uint64_t)Veh; Navigation = Veh->GetNavigation(); ModelInfo = Veh->GetModelInfo(); }
						}
						g_Fivem.TeleportToObject(Object, Navigation, ModelInfo, Waypoint, Waypoint, true);
					}
				}
			}
			break;
			case 5: 
				if (isLocal) {
					::g_Options.Misc.Exploits.LocalPlayer.Noclip = !::g_Options.Misc.Exploits.LocalPlayer.Noclip;
				}
				break;
			case 6: 
				if (isLocal) {
					::g_Options.Misc.Exploits.LocalPlayer.Antiaim = !::g_Options.Misc.Exploits.LocalPlayer.Antiaim;
				}
				break;
			case 7:
				if (isLocal) {
					::g_Options.Misc.Exploits.LocalPlayer.SoloSession = !::g_Options.Misc.Exploits.LocalPlayer.SoloSession;
					Cheat::Exploits::SetSoloSession(::g_Options.Misc.Exploits.LocalPlayer.SoloSession);
				}
				break;
			case 8:
			{
				if (isLocal) {
					CVehicle* closestVehicle = nullptr;
					float bestDist = 500.0f;
					Vector3D localPos = localPlayer.WorldPos;
					for (const auto& vehInfo : g_Fivem.GetVehicleList()) {
						if (!vehInfo.Vehicle) continue;
						float dist = localPos.DistTo(vehInfo.Vehicle->GetCoordinate());
						if (dist < bestDist) {
							bestDist = dist;
							closestVehicle = vehInfo.Vehicle;
						}
					}
					if (closestVehicle) {
						if (closestVehicle->GetDriver() == 0) {
							Exploits::TeleportVehicleToMe(closestVehicle);
						}
					}
				}
			}
			break;
			case 11: 
				activePed->SetHealth(0.0f);
				break;
			case 12: 
				if (!isLocal && targetPed) {
					Exploits::CopyPlayerAppearance(targetPed);
				}
				break;
			case 13: 
				if (!isLocal && targetPed) {
					if (g_Fivem.FriendList.find(targetPed) != g_Fivem.FriendList.end()) {
						g_Fivem.FriendList.erase(targetPed);
					}
					else {
						PedStaticInfo info;
						info.Ped = targetPed;
						g_Fivem.FriendList[targetPed] = info;
					}
				}
				break;
			case 14:
				if (!isLocal && targetPed) {
					Vector3D targetPos = targetPed->GetCoordinate();
					uint64_t Object = (uint64_t)localPlayer.Ped, Navigation = localPlayer.Ped->GetNavigation(), ModelInfo = localPlayer.Ped->GetModelInfo();
					if (localPlayer.Ped->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle)) {
						CVehicle* Veh = localPlayer.Ped->GetLastVehicle();
						if (Veh) { Object = (uint64_t)Veh; Navigation = Veh->GetNavigation(); ModelInfo = Veh->GetModelInfo(); }
					}
					g_Fivem.TeleportToObject(Object, Navigation, ModelInfo, targetPos, targetPos, true);
				}
				break;
			case 15:
				if (!isLocal && targetPed) {
					bool isSpectating = g_Options.CheatGlobalUsage.bIsSpectatingEntity && g_Options.CheatGlobalUsage.SpectatingEntity == (uint64_t)targetPed;
					if (isSpectating) {
						g_Fivem.SpectatePed((uint64_t)targetPed, false);
						g_Options.CheatGlobalUsage.bIsSpectatingEntity = false;
						g_Options.CheatGlobalUsage.SpectatingEntity = 0;
					}
					else {
						g_Fivem.SpectatePed((uint64_t)targetPed, true);
						g_Options.CheatGlobalUsage.bIsSpectatingEntity = true;
						g_Options.CheatGlobalUsage.SpectatingEntity = (uint64_t)targetPed;
					}
				}
				break;
			}
		}
		void RenderPlayerInteractionWheel() {
			if (!::g_Options.Misc.Exploits.LocalPlayer.PlayerInteractionWheel.Enabled) return;
			static bool was_wheel_active = false;
			bool altPressed = (GetAsyncKeyState(VK_MENU) & 0x8000);
			bool shiftPressed = (GetAsyncKeyState(VK_SHIFT) & 0x8000);
			bool shouldBeActive = altPressed || (g_Options.CheatGlobalUsage.bIsSpectatingEntity && g_Options.CheatGlobalUsage.SpectatingEntity != 0);
			static CPed* currentTarget = nullptr;
			static bool isLocalTarget = false;
			if (g_Options.CheatGlobalUsage.bIsSpectatingEntity && g_Options.CheatGlobalUsage.SpectatingEntity != 0) {
				currentTarget = (CPed*)g_Options.CheatGlobalUsage.SpectatingEntity;
				isLocalTarget = false;
				was_wheel_active = true;
			}
			if (shouldBeActive) {
				if (!altPressed && !g_Options.CheatGlobalUsage.bIsSpectatingEntity) {
					was_wheel_active = false;
					currentTarget = nullptr;
					return;
				}
				if (!was_wheel_active && altPressed) {
					if (shiftPressed) {
						currentTarget = g_Fivem.GetLocalPlayerInfo().Ped;
						isLocalTarget = true;
					}
					else {
						currentTarget = nullptr;
						isLocalTarget = false;
						float bestFov = 30.0f;
						ImVec2 screenCenter = ImVec2(ImGui::GetIO().DisplaySize.x / 2.0f, ImGui::GetIO().DisplaySize.y / 2.0f);
						for (const auto& entity : g_Fivem.GetEntitiyList()) {
							if (!entity.StaticInfo.Ped || entity.StaticInfo.bIsLocalPlayer) continue;
							Vector3D pos = entity.StaticInfo.Ped->GetCoordinate();
							ImVec2 screenPos = g_Fivem.WorldToScreen(pos);
							if (screenPos.x == 0 && screenPos.y == 0) continue;
							float dist = sqrtf(powf(screenPos.x - screenCenter.x, 2) + powf(screenPos.y - screenCenter.y, 2));
							if (dist < bestFov) {
								bestFov = dist;
								currentTarget = entity.StaticInfo.Ped;
							}
						}
					}
					if (currentTarget) {
						ImVec2 center = ImVec2(ImGui::GetIO().DisplaySize.x / 2.0f, ImGui::GetIO().DisplaySize.y / 2.0f);
						HWND targetHwnd = Framework::Overlay::GetTargetWindow();
						POINT pt = { (long)center.x, (long)center.y };
						ClientToScreen(targetHwnd, &pt);
						SetCursorPos(pt.x, pt.y);
						was_wheel_active = true;
					}
				}
				if (!currentTarget) return;
				Features::Visuals::bIsPlayerWheelActive = true;
				float xOffset = Features::Visuals::bIsVehicleWheelActive ? -150.0f : 0.0f;
				ImVec2 center = ImVec2((ImGui::GetIO().DisplaySize.x / 2.0f) + xOffset, ImGui::GetIO().DisplaySize.y / 2.0f);
				auto drawList = ImGui::GetBackgroundDrawList();
				ImU32 BoxCol = GetColor(isLocalTarget ? ::g_Options.Visuals.ESP.Players.LocalColor : ::g_Options.Visuals.ESP.Players.BoxColor);
				uint64_t fragInst = Framework::Memory::ReadMemory<uint64_t>((uintptr_t)currentTarget + ::Cheat::Offsets::FragInsNmGTA);
				Vector3D pos = { 0, 0, 0 };
				if (fragInst) {
					uint64_t skeletonData = Framework::Memory::ReadMemory<uint64_t>(Framework::Memory::ReadMemory<uint64_t>(fragInst + 0x68) + 0x178);
					if (skeletonData) {
						struct Matrix4x4 { float _11, _12, _13, _14, _21, _22, _23, _24, _31, _32, _33, _34, _41, _42, _43, _44; };
						Matrix4x4 v4 = Framework::Memory::ReadMemory<Matrix4x4>(Framework::Memory::ReadMemory<uint64_t>(skeletonData + 0x8));
						Matrix4x4 Result = Framework::Memory::ReadMemory<Matrix4x4>(Framework::Memory::ReadMemory<uint64_t>(skeletonData + 0x18) + (0 << 6));
						pos = Vector3D(
							v4._11 * Result._41 + v4._41 + v4._21 * Result._42 + v4._31 * Result._43,
							v4._12 * Result._41 + v4._42 + v4._22 * Result._42 + v4._32 * Result._43,
							v4._13 * Result._41 + v4._43 + v4._23 * Result._42 + v4._33 * Result._43
						);
					}
				}
				if (pos.x == 0 && pos.y == 0) return;
				Vector3D right = currentTarget->GetRightVector();
				Vector3D forward = currentTarget->GetForwardVector();
				Vector3D up = currentTarget->GetUpVector();
				float squareSize = 0.65f;
				float height = 1.9f;
				Vector3D halfRight = right * (squareSize / 2.0f);
				Vector3D halfForward = forward * (squareSize / 2.0f);
				Vector3D basePos = pos - (up * (height / 2.0f));
				Vector3D upHeight = up * height;
				Vector3D points[8] = {
					basePos - halfRight - halfForward,
					basePos + halfRight - halfForward,
					basePos + halfRight + halfForward,
					basePos - halfRight + halfForward,
					(basePos - halfRight - halfForward) + upHeight,
					(basePos + halfRight - halfForward) + upHeight,
					(basePos + halfRight + halfForward) + upHeight,
					(basePos - halfRight + halfForward) + upHeight
				};
				ImVec2 screen_points[8];
				bool any_on_screen = false;
				for (int i = 0; i < 8; i++) {
					screen_points[i] = g_Fivem.WorldToScreen(points[i]);
					if (screen_points[i].x != 0 || screen_points[i].y != 0) any_on_screen = true;
				}
				if (any_on_screen) {
					ImVec4 col = ImGui::ColorConvertU32ToFloat4(BoxCol);
					col.w = 0.15f;
					ImU32 BoxFillCol = ImGui::ColorConvertFloat4ToU32(col);
					drawList->AddQuadFilled(screen_points[0], screen_points[1], screen_points[2], screen_points[3], BoxFillCol);
					drawList->AddQuadFilled(screen_points[4], screen_points[5], screen_points[6], screen_points[7], BoxFillCol);
					drawList->AddQuadFilled(screen_points[0], screen_points[1], screen_points[5], screen_points[4], BoxFillCol);
					drawList->AddQuadFilled(screen_points[1], screen_points[2], screen_points[6], screen_points[5], BoxFillCol);
					drawList->AddQuadFilled(screen_points[2], screen_points[3], screen_points[7], screen_points[6], BoxFillCol);
					drawList->AddQuadFilled(screen_points[3], screen_points[0], screen_points[4], screen_points[7], BoxFillCol);
					for (int i = 0; i < 4; i++) {
						drawList->AddLine(screen_points[i], screen_points[(i + 1) % 4], BoxCol, 1.5f);
						drawList->AddLine(screen_points[i + 4], screen_points[((i + 1) % 4) + 4], BoxCol, 1.5f);
						drawList->AddLine(screen_points[i], screen_points[i + 4], BoxCol, 1.5f);
					}
				}
				if (!altPressed) return;
				float outerRadius = 130.0f;
				float innerRadius = 45.0f;
				ImColor accentCol = ImColor(Custom::Style.Accent[0], Custom::Style.Accent[1], Custom::Style.Accent[2], 1.0f);
				ImColor backgroundCol = ImColor(15, 15, 15, 180);
				for (int i = 0; i < 3; i++) {
					float thickness = 2.0f + (i * 3.0f);
					float alpha = 0.3f * (1.0f - (float)i / 3.0f);
					drawList->AddCircle(center, outerRadius + 5.0f, ImColor(accentCol.Value.x, accentCol.Value.y, accentCol.Value.z, alpha), 100, thickness);
				}
				drawList->AddCircleFilled(center, outerRadius + 5.0f, backgroundCol, 100);
				drawList->AddCircle(center, outerRadius + 5.0f, ImColor(accentCol.Value.x, accentCol.Value.y, accentCol.Value.z, 0.4f), 100, 2.0f);
				drawList->AddCircleFilled(center, innerRadius, ImColor(25, 25, 25, 255), 100);
				drawList->AddCircle(center, innerRadius, ImColor(accentCol.Value.x, accentCol.Value.y, accentCol.Value.z, 0.8f), 100, 2.0f);
				for (int i = 0; i < 2; i++) {
					float thickness = 1.0f + (i * 2.0f);
					float alpha = 0.4f * (1.0f - (float)i / 2.0f);
					drawList->AddCircle(center, innerRadius, ImColor(accentCol.Value.x, accentCol.Value.y, accentCol.Value.z, alpha), 100, thickness);
				}
				ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
				const char* icon = ICON_FA_USER;
				ImVec2 iconSize = ImGui::CalcTextSize(icon);
				drawList->AddText(ImVec2(center.x - iconSize.x / 2, center.y - iconSize.y / 2), ImColor(255, 255, 255, 200), icon);
				ImGui::PopFont();
				ImVec2 mousePos = ImGui::GetIO().MousePos;
				float dx = mousePos.x - center.x;
				float dy = mousePos.y - center.y;
				float mouseDist = sqrtf(dx * dx + dy * dy);
				float angle = atan2f(dy, dx) * 180.f / 3.14159f;
				if (angle < 0) angle += 360.f;
				int selectedSlice = -1;
				if (mouseDist > innerRadius + 8.0f && mouseDist < outerRadius + 20.0f) {
					float offsetAngle = angle + 22.5f;
					if (offsetAngle >= 360.0f) offsetAngle -= 360.0f;
					selectedSlice = (int)(offsetAngle / 45.0f);
				}
				for (int i = 0; i < 8; i++) {
					float centerAngleDeg = i * 45.0f;
					float centerAngleRad = centerAngleDeg * 3.14159f / 180.0f;
					bool hovered = (selectedSlice == i);
					static float anims[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
					anims[i] = ImLerp(anims[i], hovered ? 1.0f : 0.0f, ImGui::GetIO().DeltaTime * 10.0f);
					float anim = anims[i];
					float liftOffset = anim * 10.0f;
					ImVec2 animatedCenter = center + ImVec2(cosf(centerAngleRad) * liftOffset, sinf(centerAngleRad) * liftOffset);
					float desiredGap = 8.0f;
					float innerR = innerRadius + 8.0f;
					float outerR = outerRadius;
					float halfGapInner = (desiredGap / 2.0f) / innerR;
					float halfGapOuter = (desiredGap / 2.0f) / outerR;
					float sliceWidthRad = (360.0f / 8.0f) * 3.14159f / 180.0f / 2.0f;
					float startAngleInner = centerAngleRad - sliceWidthRad + halfGapInner;
					float endAngleInner = centerAngleRad + sliceWidthRad - halfGapInner;
					float startAngleOuter = centerAngleRad - sliceWidthRad + halfGapOuter;
					float endAngleOuter = centerAngleRad + sliceWidthRad - halfGapOuter;
					ImColor neonCol = ImColor(Custom::Style.Accent[0], Custom::Style.Accent[1], Custom::Style.Accent[2], 1.0f);
					float glowAlpha = 0.4f + (anim * 0.4f);
					auto drawSlicePath = [&]() {
						std::vector<ImVec2> points;
						int segments = 20;
						for (int s = 0; s <= segments; s++) {
							float t = (float)s / segments;
							float a = ImLerp(startAngleOuter, endAngleOuter, t);
							points.push_back(animatedCenter + ImVec2(cosf(a) * outerR, sinf(a) * outerR));
						}
						for (int s = segments; s >= 0; s--) {
							float t = (float)s / segments;
							float a = ImLerp(startAngleInner, endAngleInner, t);
							points.push_back(animatedCenter + ImVec2(cosf(a) * innerR, sinf(a) * innerR));
						}
						drawList->AddConvexPolyFilled(points.data(), (int)points.size(), ImColor(15, 15, 15, 220));
						for (int j = 0; j < 3; j++) {
							float glowThickness = 1.0f + (j * 2.5f);
							float glowA = glowAlpha * (1.0f - (float)j / 3.0f);
							ImU32 glowCol = ImGui::ColorConvertFloat4ToU32(ImVec4(neonCol.Value.x, neonCol.Value.y, neonCol.Value.z, glowA));
							drawList->PathClear();
							drawList->PathArcTo(animatedCenter, innerR, startAngleInner, endAngleInner, 40);
							drawList->PathArcTo(animatedCenter, outerR, endAngleOuter, startAngleOuter, 40);
							drawList->PathStroke(glowCol, ImDrawFlags_Closed, glowThickness);
						}
						ImU32 whiteBorderCol = ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 1.0f, 1.0f, 0.25f + (anim * 0.5f)));
						drawList->PathClear();
						drawList->PathArcTo(animatedCenter, innerR, startAngleInner, endAngleInner, 40);
						drawList->PathArcTo(animatedCenter, outerR, endAngleOuter, startAngleOuter, 40);
						drawList->PathStroke(whiteBorderCol, ImDrawFlags_Closed, 1.5f);
					};
					drawSlicePath();
					PIW_SliceInfo slice;
					int actionId = 0;
					if (isLocalTarget) {
						switch (i) {
						case 0: slice = { ICON_FA_HEART_PULSE, XorStr("Heal & Armor") }; actionId = 1; break;
						case 1: slice = { ICON_FA_SHIELD_HALVED, XorStr("God Mode") }; actionId = 2; break;
						case 2: slice = { ICON_FA_GHOST, XorStr("Invisible") }; actionId = 3; break;
						case 3: slice = { ICON_FA_LOCATION_DOT, XorStr("Teleport Way") }; actionId = 4; break;
						case 4: slice = { ICON_FA_PERSON_WALKING_ARROW_RIGHT, XorStr("Noclip") }; actionId = 5; break;
						case 5: slice = { ICON_FA_USER_SHIELD, XorStr("Anti-Aim") }; actionId = 6; break;
						case 6: slice = { ICON_FA_USER_SHIELD, XorStr("Solo Session") }; actionId = 7; break;
						case 7: slice = { ICON_FA_CAR, XorStr("Puxar Veiculo") }; actionId = 8; break;
						default: slice = { ICON_FA_BAN, XorStr("None") }; actionId = 0; break;
						}
					}
					else {
						switch (i) {
						case 0: slice = { ICON_FA_USER_PEN, XorStr("Copiar Roupa") }; actionId = 12; break;
						case 1: slice = { ICON_FA_USER_PLUS, XorStr("Add Amigo") }; actionId = 13; break;
						case 2: slice = { ICON_FA_LOCATION_DOT, XorStr("Teleportar") }; actionId = 14; break;
						case 3: 
						{
							bool isSpectating = g_Options.CheatGlobalUsage.bIsSpectatingEntity && g_Options.CheatGlobalUsage.SpectatingEntity == (uint64_t)currentTarget;
							slice = { ICON_FA_EYE, isSpectating ? XorStr("Stop Spectate") : XorStr("Spectate") }; 
							actionId = 15; 
						}
						break;
						case 4: slice = { ICON_FA_BAN, XorStr("None") }; actionId = 0; break;
						case 5: slice = { ICON_FA_BAN, XorStr("None") }; actionId = 0; break;
						default: slice = { ICON_FA_BAN, XorStr("None") }; actionId = 0; break;
						}
					}
					float textAngle = centerAngleRad;
					ImVec2 textPos = ImVec2(animatedCenter.x + cosf(textAngle) * (innerR + outerR) / 2.0f,
						animatedCenter.y + sinf(textAngle) * (innerR + outerR) / 2.0f);
					ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
					ImVec2 iconSize = ImGui::CalcTextSize(slice.Icon);
					drawList->AddText(ImVec2(textPos.x - iconSize.x / 2.0f, textPos.y - iconSize.y / 2.0f - 10.0f), ImColor(neonCol.Value.x, neonCol.Value.y, neonCol.Value.z, 1.0f), slice.Icon);
					ImGui::PopFont();
					ImGui::PushFont(Framework::Assets::InterBold12);
					ImVec2 labelSize = ImGui::CalcTextSize(slice.Label);
					drawList->AddText(ImVec2(textPos.x - labelSize.x / 2.0f, textPos.y - labelSize.y / 2.0f + 15.0f), ImColor(255, 255, 255, 200), slice.Label);
					ImGui::PopFont();
					static int last_click_frame = 0;
					if (hovered && ImGui::IsMouseClicked(0)) {
						if (last_click_frame != ImGui::GetFrameCount()) {
							ExecuteAction(actionId, currentTarget);
							last_click_frame = ImGui::GetFrameCount();
						}
					}
				}
			}
			else {
				if (!g_Options.CheatGlobalUsage.bIsSpectatingEntity) {
					was_wheel_active = false;
					currentTarget = nullptr;
				}
			}
		}
	}
}
