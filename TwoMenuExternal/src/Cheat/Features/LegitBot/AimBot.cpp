#include "AimBot.hpp"
#include <Cheat/Config/Options.hpp>
#include <Cheat/Shellcode/Shellcode.hpp>

namespace Cheat
{
    void AimBot::RunThread()
    {
        while (!g_Options.General.ShutDown)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(8 + g_Options.General.ThreadDelay));

            if (!g_Options.LegitBot.AimBot.Enabled || !g_Fivem.bIsIntialized || !g_Fivem.GameplayCamHolder)
                continue;

            if (!g_Fivem.GetLocalPlayerInfo().Ped)
                continue;

            bool aimKeyPressed = SafeCall(GetAsyncKeyState)(g_Options.LegitBot.AimBot.KeyBind) & 0x8000;
            bool bypassPressed = SafeCall(GetAsyncKeyState)(g_Options.Misc.Exploits.LocalPlayer.ForcedAimKey) & 0x8000;

            if (!aimKeyPressed && !bypassPressed)
                continue;

            float currentFOV = bypassPressed ? (float)g_Options.LegitBot.AimBot.ForcedAimFOV : (float)g_Options.LegitBot.AimBot.FOV;
            float currentDist = bypassPressed ? (float)g_Options.LegitBot.AimBot.ForcedAimMaxDistance : (float)g_Options.LegitBot.AimBot.MaxDistance;
            int currentSmooth = bypassPressed ? g_Options.LegitBot.AimBot.ForcedAimSpeed : g_Options.LegitBot.AimBot.SmoothHorizontal;

            Entity ClosestEntity;

            if (g_Fivem.FindClosestEntity(currentFOV, currentDist, g_Options.LegitBot.AimBot.TargetNPC, g_Options.LegitBot.AimBot.ClosestFov, &ClosestEntity))
            {
                if ((uint64_t)ClosestEntity.StaticInfo.Ped <= 0x1000)
                    continue;

                if (g_Options.LegitBot.AimBot.IgnoreDead && ClosestEntity.StaticInfo.Ped->IsDead())
                    continue;

                if (ClosestEntity.StaticInfo.bIsFriend)
                    continue;

                if (g_Options.LegitBot.AimBot.VisibleCheck)
                {
                    if (!ClosestEntity.Visible)
                        continue;
                }

                Vector3D BonePos;
                switch (g_Options.LegitBot.AimBot.HitBox)
                {
                case 0: BonePos = g_Fivem.GetBonePosVec3(ClosestEntity, SKEL_Head); break;
                case 1: BonePos = g_Fivem.GetBonePosVec3(ClosestEntity, SKEL_Neck_1); break;
                case 2: BonePos = g_Fivem.GetBonePosVec3(ClosestEntity, SKEL_Spine3); break;
                default: BonePos = g_Fivem.GetBonePosVec3(ClosestEntity, SKEL_Head); break;
                }

                g_Fivem.ProcessCameraMovement(BonePos, currentSmooth, currentSmooth);
            }
        }
    }
}
