#include "TriggerBot.hpp"
#include <thread>
#include <Cheat/Config/Options.hpp>
#include <Cheat/Shellcode/Shellcode.hpp>

namespace Cheat
{
	void TriggerBot::RunThread()
	{
		while (!g_Options.General.ShutDown)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(1 + g_Options.General.ThreadDelay));

			if (!g_Options.LegitBot.Trigger.Enabled || !g_Fivem.bIsIntialized)
				continue;

			if (!g_Fivem.GetLocalPlayerInfo().Ped)
				continue;

			static bool Shooting = false;

			bool isAutoTrigger = g_Options.LegitBot.Trigger.AutoTrigger;
			bool keyTriggerPressed = SafeCall(GetAsyncKeyState)(g_Options.LegitBot.Trigger.KeyBind) & 0x8000;

			if (!keyTriggerPressed && !isAutoTrigger)
			{
				if (Shooting)
				{
					INPUT input = { 0 };
					input.type = INPUT_MOUSE;
					input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
					SafeCall(SendInput)(1, &input, sizeof(INPUT));
					Shooting = false;
				}
				continue;
			}

			CPed* AimingEnity = g_Fivem.GetAimingEntity();

			if (AimingEnity)
			{
				if (g_Options.LegitBot.Trigger.IgnoreDead && AimingEnity->IsDead())
					continue;

				bool CanShoot = true;

				if (g_Fivem.GetLocalPlayerInfo().WorldPos.DistTo(AimingEnity->GetCoordinate()) > g_Options.LegitBot.Trigger.MaxDistance)
					CanShoot = false;

				if (AimingEnity->IsNPC() && !g_Options.LegitBot.Trigger.ShotNPC)
					CanShoot = false;

				if (g_Fivem.AllEntitesList[AimingEnity].bIsFriend)
					CanShoot = false;

				if (g_Options.LegitBot.Trigger.VisibleCheck)
				{
					if (!AimingEnity->IsVisible(g_Fivem.AllEntitesList[AimingEnity].last_time_seen))
						CanShoot = false;
				}

				if (CanShoot)
				{
					// Se for AutoTrigger, forçamos o AimBot a travar no alvo
					if (isAutoTrigger)
						g_Fivem.GetLocalPlayerInfo().Ped->ForcedAim(true);

					if (!Shooting)
					{
						if (g_Options.LegitBot.Trigger.ReactionTime > 0)
							std::this_thread::sleep_for(std::chrono::milliseconds(g_Options.LegitBot.Trigger.ReactionTime));

						INPUT input = { 0 };
						input.type = INPUT_MOUSE;
						input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
						SafeCall(SendInput)(1, &input, sizeof(INPUT));
						Shooting = true;
					}
				}
				else if (Shooting)
				{
					INPUT input = { 0 };
					input.type = INPUT_MOUSE;
					input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
					SafeCall(SendInput)(1, &input, sizeof(INPUT));
					Shooting = false;
					
					if (isAutoTrigger)
						g_Fivem.GetLocalPlayerInfo().Ped->ForcedAim(false);
				}
			}
			else
			{
				if (Shooting)
				{
					INPUT input = { 0 };
					input.type = INPUT_MOUSE;
					input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
					SafeCall(SendInput)(1, &input, sizeof(INPUT));
					Shooting = false;

					if (isAutoTrigger)
						g_Fivem.GetLocalPlayerInfo().Ped->ForcedAim(false);
				}
			}
		}
	}
}
