#pragma once
#include <Cheat/SDK/Fivem.hpp>
#include <Cheat/Shellcode/Shellcode.hpp>
#include <vector>

namespace Cheat
{
    namespace Features
    {
        namespace Exploits
        {
            class CWeaponSpawn
            {
            private:
                bool Bypassed = false;

                void PatchBytes(uint64_t Address, std::vector<uint8_t> Bytes)
                {
                    if (Address == 0) return;
                    Framework::Memory::WriteProcessMemoryImpl(Address, Bytes.data(), Bytes.size());
                }

                void Bypass()
                {
                    uint64_t ModuleBase = g_Fivem.GetModuleBase();
                    uint64_t ModuleSize = g_Fivem.ModuleBaseSize;

                    uint64_t HasPedGotWeapon = Framework::Memory::FindSignature(
                        { 0x48, 0x8b, 0xc4, 0x48, 0x89, 0x58,0x00 , 0x48, 0x89, 0x68,0x00 },
                        ModuleBase, ModuleSize
                    );

                    uint64_t GetSelectedPedWeapon = Framework::Memory::FindSignature(
                        { 0x48, 0x83, 0xec, 0x00, 0xe8, 0x00,0x00,0x00,0x00 },
                        ModuleBase, ModuleSize
                    );

                    uint64_t IsPedArmed = Framework::Memory::FindSignature(
                        { 0x40, 0x53, 0x48, 0x83, 0xec, 0x00, 0x8b, 0xd9, 0xe8, 0x00 },
                        ModuleBase, ModuleSize
                    );

                    PatchBytes(HasPedGotWeapon, { 0x31, 0xC0, 0xC3 });
                    PatchBytes(IsPedArmed, { 0x31, 0xC0, 0xC3 });
                    PatchBytes(GetSelectedPedWeapon, { 0xB8, 0x63, 0x92, 0x71, 0xA2, 0xC3 });
                }

            public:
                bool Spawn(unsigned int WeaponHash, unsigned int Ammo)
                {
                    auto LocalInfo = g_Fivem.GetLocalPlayerInfo();
                    if (!LocalInfo.Ped)
                        return false;

                    if (!Bypassed)
                    {
                        Bypass();
                        Bypassed = true;
                    }

                    if (!Offsets::GiveWeapon)
                    {
                        return false;
                    }

                    std::vector<uint8_t> ShellCode =
                    {
                        0x51, 0x41, 0x50, 0x52,
                        0x48, 0xB9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                        0x49, 0xB8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                        0xBA, 0x00, 0x00, 0x00, 0x00,
                        0xFF, 0x15, 0x02, 0x00, 0x00, 0x00, 0xEB, 0x08,
                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                        0x5A, 0x41, 0x58, 0x59,
                        0xB8, 0x01, 0x00, 0x00, 0x00,
                        0xC3
                    };

                    uint64_t InventoryAddress = LocalInfo.Ped->GetCPedInventory();
                    uint64_t GiveWeaponFunc = Offsets::GiveWeapon;

                    if (!InventoryAddress || !GiveWeaponFunc) return false;

                    uint64_t Ammo64 = (uint64_t)Ammo;
                    memcpy(ShellCode.data() + 6, &InventoryAddress, sizeof(InventoryAddress));
                    memcpy(ShellCode.data() + 16, &Ammo64, sizeof(Ammo64));
                    memcpy(ShellCode.data() + 25, &WeaponHash, sizeof(WeaponHash));
                    memcpy(ShellCode.data() + 37, &GiveWeaponFunc, sizeof(GiveWeaponFunc));

                    return Cheat::Shellcode::Execute(ShellCode);
                }
            };
            inline CWeaponSpawn g_WeaponSpawn;
        }
    }
}