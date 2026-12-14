#include "VehicleESP.hpp"
#include "InteractionWheelState.hpp"
#include <Cheat/SDK/Fivem.hpp>
#include <Cheat/Config/Options.hpp>
#include <Framework/Render/Assets/Custom.hpp>
#include <Cheat/Cheat.hpp>
#include <Cheat/SDK/ClassesNetwork.hpp>
#include <Cheat/Features/Misc/Exploits.hpp>
#include <Cheat/Shellcode/Shellcode.hpp>
#include <Framework/Localization.hpp>
#include <chrono>

namespace Cheat
{
	ImColor GetColor(float* col)
	{
		return ImColor(col[2], col[1], col[0], 1.0f); 
	}

	void ESP::Vehicles()
	{
		if (!g_Fivem.GetLocalPlayerInfo().Ped)
			return;

		if (g_Options.Misc.Exploits.Vehicle.VehicleInteractionWheel)
		{
			static bool was_wheel_active = false;
			if (GetAsyncKeyState(VK_MENU) & 0x8000) 
			{
				CVehicle* targetInside = nullptr;
				float bestInsideDist = FLT_MAX;
				CVehicle* targetNear = nullptr;
				float bestNearDist = FLT_MAX;

				const float lookAtFov = 50.0f; 
				ImVec2 ScreenCenter = ImVec2(ImGui::GetIO().DisplaySize.x / 2.0f, ImGui::GetIO().DisplaySize.y / 2.0f);

				CPed* localPed = g_Fivem.GetLocalPlayerInfo().Ped;
				CVehicle* myVehicle = nullptr;
				if (localPed && localPed->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle))
				{
					myVehicle = localPed->GetLastVehicle();
				}

				for (const auto& Current : g_Fivem.GetVehicleList())
				{
					if (myVehicle && Current.Vehicle == myVehicle)
					{
						if (!(GetAsyncKeyState(VK_SHIFT) & 0x8000))
						{
							continue;
						}
					}
					if (!Current.Vehicle)
						continue;

					float Distance = g_Fivem.GetLocalPlayerInfo().WorldPos.DistTo(Current.Vehicle->GetCoordinate());
					if (Distance > 15.0f)
						continue;

					Vector3D min = Current.Vehicle->GetModelBoundsMin();
					Vector3D max = Current.Vehicle->GetModelBoundsMax();
					Vector3D pos = Current.Vehicle->GetCoordinate();
					Vector3D right = Current.Vehicle->GetRightVector();
					Vector3D forward = Current.Vehicle->GetForwardVector();
					Vector3D up = Current.Vehicle->GetUpVector();

					Vector3D points[8];
					points[0] = pos + (right * min.x) + (forward * min.y) + (up * min.z);
					points[1] = pos + (right * max.x) + (forward * min.y) + (up * min.z);
					points[2] = pos + (right * max.x) + (forward * max.y) + (up * min.z);
					points[3] = pos + (right * min.x) + (forward * max.y) + (up * min.z);
					points[4] = pos + (right * min.x) + (forward * min.y) + (up * max.z);
					points[5] = pos + (right * max.x) + (forward * min.y) + (up * max.z);
					points[6] = pos + (right * max.x) + (forward * max.y) + (up * max.z);
					points[7] = pos + (right * min.x) + (forward * max.y) + (up * max.z);

					float minX = FLT_MAX, minY = FLT_MAX, maxX = -FLT_MAX, maxY = -FLT_MAX;
					bool anyOnScreen = false;
					for (int i = 0; i < 8; i++) {
						ImVec2 screen = g_Fivem.WorldToScreen(points[i]);
						if (screen.x != 0 || screen.y != 0) {
							minX = min(minX, screen.x);
							minY = min(minY, screen.y);
							maxX = max(maxX, screen.x);
							maxY = max(maxY, screen.y);
							anyOnScreen = true;
						}
					}

					if (!anyOnScreen) continue;

					bool isInside = (ScreenCenter.x >= minX && ScreenCenter.x <= maxX && ScreenCenter.y >= minY && ScreenCenter.y <= maxY);

					if (isInside) {
						if (Distance < bestInsideDist) {
							bestInsideDist = Distance;
							targetInside = Current.Vehicle;
						}
					} else {
						ImVec2 ScreenPos = g_Fivem.WorldToScreen(pos);
						float screenDist = sqrtf(powf(ScreenPos.x - ScreenCenter.x, 2) + powf(ScreenPos.y - ScreenCenter.y, 2));
						
						if (screenDist < lookAtFov && screenDist < bestNearDist) {
							bestNearDist = screenDist;
							targetNear = Current.Vehicle;
						}
					}
				}

				CVehicle* closestVehicle = targetInside ? targetInside : targetNear;

				if (closestVehicle)
				{
					if (!was_wheel_active)
					{
						ImVec2 center = ImVec2(ImGui::GetIO().DisplaySize.x / 2.0f, ImGui::GetIO().DisplaySize.y / 2.0f);
						HWND targetHwnd = Framework::Overlay::GetTargetWindow();
						POINT pt = { (long)center.x, (long)center.y };
						ClientToScreen(targetHwnd, &pt);
						SetCursorPos(pt.x, pt.y);
						was_wheel_active = true;
					}

					Features::Visuals::bIsVehicleWheelActive = true;
					float xOffset = Features::Visuals::bIsPlayerWheelActive ? 150.0f : 0.0f;

					ImVec2 center = ImVec2((ImGui::GetIO().DisplaySize.x / 2.0f) + xOffset, ImGui::GetIO().DisplaySize.y / 2.0f);
					auto drawList = ImGui::GetBackgroundDrawList();
					
					ImU32 BoxCol = GetColor(g_Options.Visuals.ESP.Vehicles.BoxColor);
					Vector3D min = closestVehicle->GetModelBoundsMin();
					Vector3D max = closestVehicle->GetModelBoundsMax();
					Vector3D pos = closestVehicle->GetCoordinate();
					Vector3D right = closestVehicle->GetRightVector();
					Vector3D forward = closestVehicle->GetForwardVector();
					Vector3D up = closestVehicle->GetUpVector();

					Vector3D points[8];
					points[0] = pos + (right * min.x) + (forward * min.y) + (up * min.z);
					points[1] = pos + (right * max.x) + (forward * min.y) + (up * min.z);
					points[2] = pos + (right * max.x) + (forward * max.y) + (up * min.z);
					points[3] = pos + (right * min.x) + (forward * max.y) + (up * min.z);
					points[4] = pos + (right * min.x) + (forward * min.y) + (up * max.z);
					points[5] = pos + (right * max.x) + (forward * min.y) + (up * max.z);
					points[6] = pos + (right * max.x) + (forward * max.y) + (up * max.z);
					points[7] = pos + (right * min.x) + (forward * max.y) + (up * max.z);

					ImVec2 screen_points[8];
					bool all_on_screen = true;
					for (int i = 0; i < 8; i++) {
						screen_points[i] = g_Fivem.WorldToScreen(points[i]);
						if (screen_points[i].x == 0 && screen_points[i].y == 0) { all_on_screen = false; break; }
					}

					if (all_on_screen) {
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

					bool isLocked = closestVehicle->GetLockState() != CARLOCK_UNLOCKED;
					bool inVehicle = false;
					bool isLookingAtOwnVehicle = false;
					if (localPed && localPed->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle))
					{
						inVehicle = true;
						if (localPed->GetLastVehicle() == closestVehicle) {
							isLookingAtOwnVehicle = true;
						}
					}

					CPed* driver = (CPed*)closestVehicle->GetDriver();
					std::string driverName = XorStr("Ninguém");
					int occupants = 0;
					int maxOccupants = 0;
					bool hasDriver = false;

					if (driver)
					{
						hasDriver = true;
						auto playerInfo = driver->GetPlayerInfo();
						if (playerInfo)
						{
							int netId = playerInfo->GetPlayerID();
							driverName = g_Fivem.GetPlayerName((uint64_t)playerInfo + 0x20, netId);
							if (driverName.empty() || driverName == XorStr("** Invalid **"))
							{
								driverName = XorStr("Desconhecido");
							}
						}
						else
						{
							driverName = XorStr("NPC");
						}
					}

					CVehicleSeatManager* seatManager = closestVehicle->GetSeatManager();
					if (seatManager)
					{
						maxOccupants = seatManager->GetNumSeats();
						for (int i = 0; i < maxOccupants; ++i)
						{
							if (seatManager->GetPedInSeat(i))
							{
								occupants++;
							}
						}
					}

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
					const char* icon = ICON_FA_GEAR;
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
						float offsetAngle = angle + 30.0f; 
						if (offsetAngle >= 360.0f) offsetAngle -= 360.0f;
						selectedSlice = (int)(offsetAngle / 60.0f);
					}

					struct SliceInfo {
						const char* Icon;
						const char* Label;
						ImColor Color;
					};

					SliceInfo slices[6];
						if (inVehicle && isLookingAtOwnVehicle) {
							slices[0] = { isLocked ? ICON_FA_UNLOCK : ICON_FA_LOCK, isLocked ? Localization::Get(XorStr("Unlock")).c_str() : Localization::Get(XorStr("Lock")).c_str(), ImColor(255, 150, 0) };
							slices[1] = { ICON_FA_BOLT, Localization::Get(XorStr("Repair")).c_str(), ImColor(0, 200, 255) };
							slices[2] = { hasDriver ? ICON_FA_USERS : ICON_FA_USER_GEAR, hasDriver ? Localization::Get(XorStr("Teleport P2")).c_str() : Localization::Get(XorStr("Teleport P1")).c_str(), ImColor(150, 255, 0) };
							slices[3] = { ICON_FA_SHIELD_HALVED, Localization::Get(XorStr("Seatbelt")).c_str(), ImColor(255, 50, 50) };
							slices[4] = { ICON_FA_STAR, Localization::Get(XorStr("God Mode")).c_str(), ImColor(255, 215, 0) };
							slices[5] = { ICON_FA_GAUGE_HIGH, Localization::Get(XorStr("Super Handling")).c_str(), ImColor(200, 0, 0) };
						} else {
							slices[0] = { isLocked ? ICON_FA_UNLOCK : ICON_FA_LOCK, isLocked ? Localization::Get(XorStr("Unlock")).c_str() : Localization::Get(XorStr("Lock")).c_str(), ImColor(255, 150, 0) };
							slices[1] = { ICON_FA_BOLT, Localization::Get(XorStr("Repair")).c_str(), ImColor(0, 200, 255) };
							slices[2] = { hasDriver ? ICON_FA_USERS : ICON_FA_USER_GEAR, hasDriver ? Localization::Get(XorStr("Teleport P2")).c_str() : Localization::Get(XorStr("Teleport P1")).c_str(), ImColor(150, 255, 0) };
							slices[3] = { ICON_FA_MAGNET, Localization::Get(XorStr("Pull Vehicle")).c_str(), ImColor(255, 50, 50) };
							slices[4] = { ICON_FA_STAR, Localization::Get(XorStr("God Mode")).c_str(), ImColor(255, 215, 0) };
							slices[5] = { ICON_FA_GAUGE_HIGH, Localization::Get(XorStr("Super Handling")).c_str(), ImColor(200, 0, 0) };
						}

					for (int i = 0; i < 6; i++) {
						float centerAngleDeg = i * 60.0f;
						float centerAngleRad = centerAngleDeg * 3.14159f / 180.0f;
						
						bool hovered = (selectedSlice == i);

						static float anims[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
						anims[i] = ImLerp(anims[i], hovered ? 1.0f : 0.0f, ImGui::GetIO().DeltaTime * 10.0f);
						float anim = anims[i];

						float liftOffset = anim * 10.0f; 
						ImVec2 animatedCenter = center + ImVec2(cosf(centerAngleRad) * liftOffset, sinf(centerAngleRad) * liftOffset);

						float desiredGap = 8.0f; 
						float innerR = innerRadius + 8.0f;
						float outerR = outerRadius;

						float halfGapInner = (desiredGap / 2.0f) / innerR;
						float halfGapOuter = (desiredGap / 2.0f) / outerR;

						float sliceWidthRad = (360.0f / 6.0f) * 3.14159f / 180.0f / 2.0f; 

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

						float textAngle = centerAngleRad;
						ImVec2 textPos = ImVec2(animatedCenter.x + cosf(textAngle) * (innerR + outerR) / 2.0f, 
												animatedCenter.y + sinf(textAngle) * (innerR + outerR) / 2.0f);

						ImGui::PushFont(Framework::Assets::FontAwesomeSolid);
						ImVec2 iconSize = ImGui::CalcTextSize(slices[i].Icon);
						drawList->AddText(ImVec2(textPos.x - iconSize.x / 2.0f, textPos.y - iconSize.y / 2.0f - 10.0f), ImColor(neonCol.Value.x, neonCol.Value.y, neonCol.Value.z, 1.0f), slices[i].Icon);
						ImGui::PopFont();

						ImGui::PushFont(Framework::Assets::InterBold12);
						ImVec2 labelSize = ImGui::CalcTextSize(slices[i].Label);
						drawList->AddText(ImVec2(textPos.x - labelSize.x / 2.0f, textPos.y - labelSize.y / 2.0f + 15.0f), ImColor(255, 255, 255, 200), slices[i].Label);
						ImGui::PopFont();

						if (hovered && ImGui::IsMouseClicked(0)) {
							switch (i) {
							case 0: 
								closestVehicle->SetLockState(isLocked ? CARLOCK_UNLOCKED : CARLOCK_LOCKED);
								break;
							case 1: 
								closestVehicle->StartVehicleEngine();
								break;
							case 2: 
								if (hasDriver)
								{
									if (localPed)
									{
										uint64_t vehAddr = (uint64_t)closestVehicle;
										uint64_t localPedAddr = (uint64_t)localPed;
										::Cheat::Shellcode::SetPedInVehicle(localPedAddr, vehAddr, 1, 0x20);
									}
								}
								else
								{
									Cheat::Exploits::TeleportInVehicle(closestVehicle);
								}
								break;
							case 3: 
								if (inVehicle && isLookingAtOwnVehicle) {
									g_Options.Misc.Exploits.LocalPlayer.SeatBelt = !g_Options.Misc.Exploits.LocalPlayer.SeatBelt;
								} else {
									Cheat::Exploits::TeleportVehicleToMe(closestVehicle);
								}
								break;
							case 4: 
							{
								g_Options.Misc.Exploits.Vehicle.GodMode = !g_Options.Misc.Exploits.Vehicle.GodMode;
								closestVehicle->SetGodMode(g_Options.Misc.Exploits.Vehicle.GodMode);
							}
								break;
							case 5: 
							{
								bool isActivated = Cheat::Exploits::SuperHandling(closestVehicle);
							}
								break;
							}
						}
					}
				}
				else
				{
					was_wheel_active = false;
				}
				return;
			}
			else
			{
				was_wheel_active = false;
			}
		}

		if (!g_Options.Visuals.ESP.Vehicles.Enabled)
		return;

	CPed* localPed = g_Fivem.GetLocalPlayerInfo().Ped;
	CVehicle* myVehicle = nullptr;
	if (localPed && localPed->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle))
	{
		myVehicle = localPed->GetLastVehicle();
	}

	for (VehicleInfo Current : g_Fivem.GetVehicleList())
	{
		if (!Current.Vehicle)
			continue;

		if (myVehicle && Current.Vehicle == myVehicle)
		{
			bool keysPressed = (GetAsyncKeyState(VK_SHIFT) & 0x8000) && (GetAsyncKeyState(VK_MENU) & 0x8000);
			if (!keysPressed)
				continue;
		}

		float Distance = Current.Vehicle->GetCoordinate().DistTo(g_Fivem.GetLocalPlayerInfo().WorldPos);
		if (Distance > g_Options.Visuals.ESP.Vehicles.RenderDistance)
			continue;

		if (g_Options.Visuals.ESP.Vehicles.IgnoreOccupiedVehicles && Current.Vehicle->GetDriver())
			continue;

			Vector3D WorldPos = Current.Vehicle->GetCoordinate();
			ImVec2 ScreenPos = g_Fivem.WorldToScreen(WorldPos);

			{
				const static int fovRadius = 50;
				const static int PULL_KEY = 0x4D; 
				const static int UNLOCK_KEY = 0x4C; 
				const static int Delay = 500;
				static std::chrono::steady_clock::time_point last_pull_time;
				static std::chrono::steady_clock::time_point last_lock_time;

				ImVec2 ScreenCenter = ImVec2(ImGui::GetIO().DisplaySize.x / 2.0f, ImGui::GetIO().DisplaySize.y / 2.0f);
				float ScreenDist = sqrtf(powf(ScreenPos.x - ScreenCenter.x, 2) + powf(ScreenPos.y - ScreenCenter.y, 2));

				if (ScreenDist < fovRadius)
				{
					if (g_Options.Misc.Exploits.Vehicle.LookToUnlock && Distance <= 15.0f)
					{
						if (Current.Vehicle->GetLockState() != CARLOCK_UNLOCKED)
						{
							Current.Vehicle->SetLockState(CARLOCK_UNLOCKED);
						}
					}

					if (g_Options.Misc.Exploits.Vehicle.PullVehicle)
					{
						const char* pullText = XorStr("Press M to Pull");
						ImVec2 text_size = Framework::Assets::InterBold12->CalcTextSizeA(Framework::Assets::InterBold12->FontSize, FLT_MAX, 0.0f, pullText);
						ImGui::GetBackgroundDrawList()->AddText(Framework::Assets::InterBold12, Framework::Assets::InterBold12->FontSize, ImVec2(ScreenPos.x - (text_size.x / 2) + 1, ScreenPos.y - 45 + 1), ImColor(0, 0, 0, 200), pullText);
						ImGui::GetBackgroundDrawList()->AddText(Framework::Assets::InterBold12, Framework::Assets::InterBold12->FontSize, ImVec2(ScreenPos.x - (text_size.x / 2), ScreenPos.y - 45), ImColor(255, 255, 255), pullText);

						if (GetAsyncKeyState(PULL_KEY) & 0x8000)
						{
							auto now = std::chrono::steady_clock::now();
							if (std::chrono::duration_cast<std::chrono::milliseconds>(now - last_pull_time).count() > Delay)
							{
								last_pull_time = now;
								CVehicle* Vehicle = Current.Vehicle;
								std::thread([Vehicle]() {
									uint8_t localId = CNetwork::GetLocalPlayerId();
									Vehicle->ForceControlExternal(localId);

									CCamGameplayDirector* pCamDirector = g_Fivem.GetCamGameplayDirector();
									CCamFollowPedCamera* camFollowPedCamera = pCamDirector->GetFollowPedCamera();
									Vector3D forward = { 0, 0, 0 };

									if (camFollowPedCamera) {
										forward = camFollowPedCamera->GetThirdpersonViewAngles();
										if (forward.Length() < 0.1f) forward = camFollowPedCamera->GetViewAngles();
										forward = forward.Normalize();
									}

									CPed* localPed = g_Fivem.GetLocalPlayerInfo().Ped;
									Vector3D playerPos = localPed->GetCoordinate();
									Vector3D targetPos = playerPos + (forward * 5.0f);
									targetPos.z = playerPos.z + 0.5f;

									uint64_t modelInfo = Vehicle->GetModelInfo();
									uint64_t navigation = Vehicle->GetNavigation();
									g_Fivem.TeleportToObject((uintptr_t)Vehicle, navigation, modelInfo, targetPos, targetPos, true);

									Vehicle->FixVehicle();
									Vehicle->SetLockState(CARLOCK_UNLOCKED);
								}).detach();
							}
						}
					}

					if (g_Options.Misc.Exploits.Vehicle.ShowLockUnlock)
					{
						bool IsLocked = Current.Vehicle->GetLockState() != CARLOCK_UNLOCKED;
						std::string text = IsLocked ? XorStr("Press L to Unlock") : XorStr("Press L to Lock");
						ImVec2 text_size = Framework::Assets::InterBold12->CalcTextSizeA(Framework::Assets::InterBold12->FontSize, FLT_MAX, 0.0f, text.c_str());
						
						ImGui::GetBackgroundDrawList()->AddText(Framework::Assets::InterBold12, Framework::Assets::InterBold12->FontSize, ImVec2(ScreenPos.x - (text_size.x / 2) + 1, ScreenPos.y - 30 + 1), ImColor(0, 0, 0, 200), text.c_str());
						ImGui::GetBackgroundDrawList()->AddText(Framework::Assets::InterBold12, Framework::Assets::InterBold12->FontSize, ImVec2(ScreenPos.x - (text_size.x / 2), ScreenPos.y - 30), ImColor(255, 255, 255), text.c_str());

						if (GetAsyncKeyState(UNLOCK_KEY) & 0x8000)
						{
							auto now = std::chrono::steady_clock::now();
							if (std::chrono::duration_cast<std::chrono::milliseconds>(now - last_lock_time).count() > Delay)
							{
								last_lock_time = now;
								Current.Vehicle->SetLockState(IsLocked ? CARLOCK_UNLOCKED : CARLOCK_LOCKED);
							}
						}
					}
				}

				if (g_Options.Misc.Exploits.Vehicle.ShowLockUnlock)
				{
					bool IsLocked = Current.Vehicle->GetLockState() != CARLOCK_UNLOCKED;
					ImColor dotCol = IsLocked ? ImColor(250, 72, 62, 255) : ImColor(102, 255, 133, 255);
					float dotRadius = 4.0f;
					ImGui::GetBackgroundDrawList()->AddCircleFilled(ImVec2(ScreenPos.x, ScreenPos.y - 6), dotRadius + 1, ImColor(0, 0, 0, 200));
					ImGui::GetBackgroundDrawList()->AddCircleFilled(ImVec2(ScreenPos.x, ScreenPos.y - 6), dotRadius, dotCol);
				}
			}

			float Height = 2500.0f / Distance;
			float Width = Height * 1.5f;

			float x = ScreenPos.x - (Width / 2);
			float y = ScreenPos.y - (Height / 2);

			if (g_Options.Visuals.ESP.Vehicles.Box)
			{
				ImU32 BoxCol = GetColor(g_Options.Visuals.ESP.Vehicles.BoxColor);
				ImGui::GetBackgroundDrawList()->AddRect({ x, y }, { x + Width, y + Height }, BoxCol);
				ImGui::GetBackgroundDrawList()->AddRect({ x - 1, y - 1 }, { x + Width + 1, y + Height + 1 }, ImColor(0, 0, 0, 200));
			}

			if (g_Options.Visuals.ESP.Vehicles.Box3D)
			{
				ImU32 BoxCol = GetColor(g_Options.Visuals.ESP.Vehicles.BoxColor);
				
				Vector3D min = Current.Vehicle->GetModelBoundsMin();
				Vector3D max = Current.Vehicle->GetModelBoundsMax();

				Vector3D pos = Current.Vehicle->GetCoordinate();
				Vector3D right = Current.Vehicle->GetRightVector();
				Vector3D forward = Current.Vehicle->GetForwardVector();
				Vector3D up = Current.Vehicle->GetUpVector();

				Vector3D points[8];
				points[0] = pos + (right * min.x) + (forward * min.y) + (up * min.z);
				points[1] = pos + (right * max.x) + (forward * min.y) + (up * min.z);
				points[2] = pos + (right * max.x) + (forward * max.y) + (up * min.z);
				points[3] = pos + (right * min.x) + (forward * max.y) + (up * min.z);
				points[4] = pos + (right * min.x) + (forward * min.y) + (up * max.z);
				points[5] = pos + (right * max.x) + (forward * min.y) + (up * max.z);
				points[6] = pos + (right * max.x) + (forward * max.y) + (up * max.z);
				points[7] = pos + (right * min.x) + (forward * max.y) + (up * max.z);

				ImVec2 screen_points[8];
				bool all_on_screen = true;
				for (int i = 0; i < 8; i++) {
					screen_points[i] = g_Fivem.WorldToScreen(points[i]);
					if (screen_points[i].x == 0 && screen_points[i].y == 0) {
						all_on_screen = false;
						break;
					}
				}

				if (all_on_screen) {
					auto draw = ImGui::GetBackgroundDrawList();

					ImVec4 col = ImGui::ColorConvertU32ToFloat4(BoxCol);
					col.w = 0.2f;
					ImU32 BoxFillCol = ImGui::ColorConvertFloat4ToU32(col);

					draw->AddQuadFilled(screen_points[0], screen_points[1], screen_points[2], screen_points[3], BoxFillCol);
					draw->AddQuadFilled(screen_points[4], screen_points[5], screen_points[6], screen_points[7], BoxFillCol);
					draw->AddQuadFilled(screen_points[0], screen_points[1], screen_points[5], screen_points[4], BoxFillCol);
					draw->AddQuadFilled(screen_points[1], screen_points[2], screen_points[6], screen_points[5], BoxFillCol);
					draw->AddQuadFilled(screen_points[2], screen_points[3], screen_points[7], screen_points[6], BoxFillCol);
					draw->AddQuadFilled(screen_points[3], screen_points[0], screen_points[4], screen_points[7], BoxFillCol);

					draw->AddLine(screen_points[0], screen_points[1], BoxCol, 1.5f);
					draw->AddLine(screen_points[1], screen_points[2], BoxCol, 1.5f);
					draw->AddLine(screen_points[2], screen_points[3], BoxCol, 1.5f);
					draw->AddLine(screen_points[3], screen_points[0], BoxCol, 1.5f);

					draw->AddLine(screen_points[4], screen_points[5], BoxCol, 1.5f);
					draw->AddLine(screen_points[5], screen_points[6], BoxCol, 1.5f);
					draw->AddLine(screen_points[6], screen_points[7], BoxCol, 1.5f);
					draw->AddLine(screen_points[7], screen_points[4], BoxCol, 1.5f);

					draw->AddLine(screen_points[0], screen_points[4], BoxCol, 1.5f);
					draw->AddLine(screen_points[1], screen_points[5], BoxCol, 1.5f);
					draw->AddLine(screen_points[2], screen_points[6], BoxCol, 1.5f);
					draw->AddLine(screen_points[3], screen_points[7], BoxCol, 1.5f);
				}
			}

			if (g_Options.Visuals.ESP.Vehicles.HealthBar)
			{
				float Health = Current.Vehicle->GetHealth();
				if (Health < 0) Health = 0;
				if (Health > 1000) Health = 1000;

				float HealthPercent = Health / 1000.0f;
				float BarHeight = Height * HealthPercent;

				ImGui::GetBackgroundDrawList()->AddRectFilled({ x - 6, y - 1 }, { x - 2, y + Height + 1 }, ImColor(0, 0, 0, 200));
				ImGui::GetBackgroundDrawList()->AddRectFilled({ x - 5, y + Height - BarHeight }, { x - 3, y + Height }, ImColor(0, 255, 0, 255));
			}

			if (g_Options.Visuals.ESP.Vehicles.SnapLines)
			{
				ImU32 SnapCol = GetColor(g_Options.Visuals.ESP.Vehicles.SnapLinesColor);
				ImGui::GetBackgroundDrawList()->AddLine({ ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y }, { ScreenPos.x, ScreenPos.y + (Height / 2) }, SnapCol);
			}

			float OffsetY = Height / 2 + 5;

			if (g_Options.Visuals.ESP.Vehicles.Marker)
			{
				ImU32 MarkCol = GetColor(g_Options.Visuals.ESP.Vehicles.MarkerColor);
				ImGui::GetBackgroundDrawList()->AddCircleFilled(ImVec2(ScreenPos.x, ScreenPos.y), 4, ImColor(0, 0, 0, 200));
				ImGui::GetBackgroundDrawList()->AddCircleFilled(ImVec2(ScreenPos.x, ScreenPos.y), 3, MarkCol);
			}

			ImGui::PushFont(Framework::Assets::InterBold12);

			if (g_Options.Visuals.ESP.Vehicles.Model)
			{
				ImU32 TextCol = GetColor(g_Options.Visuals.ESP.Vehicles.TextColor);
				ImVec2 TextSize = ImGui::CalcTextSize(Current.Name.c_str());
				ImGui::GetBackgroundDrawList()->AddText(ImVec2(ScreenPos.x - TextSize.x / 2 + 1, ScreenPos.y + OffsetY + 1), ImColor(0, 0, 0, 200), Current.Name.c_str());
				ImGui::GetBackgroundDrawList()->AddText(ImVec2(ScreenPos.x - TextSize.x / 2, ScreenPos.y + OffsetY), TextCol, Current.Name.c_str());
				OffsetY += 12;
			}

			if (g_Options.Visuals.ESP.Vehicles.Distance)
			{
				ImU32 TextCol = GetColor(g_Options.Visuals.ESP.Vehicles.TextColor);
				char bfr[24];
				sprintf(bfr, XorStr("%dm"), (int)Distance);
				ImVec2 TextSize = ImGui::CalcTextSize(bfr);
				ImGui::GetBackgroundDrawList()->AddText(ImVec2(ScreenPos.x - TextSize.x / 2 + 1, ScreenPos.y + OffsetY + 1), ImColor(0, 0, 0, 200), bfr);
				ImGui::GetBackgroundDrawList()->AddText(ImVec2(ScreenPos.x - TextSize.x / 2, ScreenPos.y + OffsetY), TextCol, bfr);
				OffsetY += 12;
			}

			ImGui::PopFont();
		}
	}
}
