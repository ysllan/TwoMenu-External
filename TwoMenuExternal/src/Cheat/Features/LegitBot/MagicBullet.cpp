#include "MagicBullet.hpp"

#include <thread>

#include <Cheat/Config/Options.hpp>
#include <Cheat/Shellcode/Shellcode.hpp>


namespace Cheat
{
	void MagicBullet::RunThread()
	{
		while (!g_Options.General.ShutDown)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(1 + g_Options.General.ThreadDelay));

			if (!g_Options.LegitBot.MagicBullet.Enabled)
				continue;

			Entity ClosestEntity;

			if (g_Fivem.FindClosestEntity(g_Options.LegitBot.SilentAim.Fov, g_Options.LegitBot.SilentAim.MaxDistance, g_Options.LegitBot.SilentAim.ShotNPC, g_Options.LegitBot.SilentAim.ClosestFov, &ClosestEntity))
			{
				if ((uint64_t)ClosestEntity.StaticInfo.Ped >= 0xCCCCCCCCCCCCCC)
					continue;

				if (ClosestEntity.StaticInfo.bIsFriend)
					continue;

				if (g_Options.LegitBot.AimBot.VisibleCheck && !ClosestEntity.Visible)
					continue;

				if (!SafeCall(GetAsyncKeyState)(g_Options.LegitBot.SilentAim.KeyBind))
					continue;

				// Pega a cabeça do ALVO
				Vector3D TargetHeadPos = g_Fivem.GetBonePosVec3(ClosestEntity, SKEL_Head);
				
				Vector3D TargetForward = ClosestEntity.StaticInfo.Ped->GetForwardVector();
				Vector3D FinalPos = TargetHeadPos + (TargetForward * 0.2f); 

				uint64_t WeaponManager = (uint64_t)g_Fivem.GetLocalPlayerInfo().Ped->GetWeaponManager();
				if (!WeaponManager) continue;

				uint64_t WeaponObject = Framework::Memory::ReadMemory<uint64_t>(WeaponManager + 0x78);
				if (!WeaponObject) continue;

				uint64_t cWeaponOffset = Offsets::CWeapon ? Offsets::CWeapon : 0x320;
				uint64_t CWeapon = Framework::Memory::ReadMemory<uint64_t>(WeaponObject + cWeaponOffset);
				if (!CWeapon) continue;

				Framework::Memory::WriteMemory<Vector3D>(CWeapon + 0x20, FinalPos);
				Framework::Memory::WriteMemory<Vector3D>(CWeapon + 0x70, FinalPos); 
				Framework::Memory::WriteMemory<Vector3D>(CWeapon + 0x80, FinalPos);
			}
		}
	}
}
