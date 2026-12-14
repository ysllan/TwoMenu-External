#pragma once

#include <Framework/Utilities/Memory.hpp> 
#include <Framework/Math/Vectors/Vector3D.hpp>
#include "Offsets.hpp"
#include "Fivem.hpp"
#include "Classes.hpp"

class CProjectSyncTree;

#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <map>

#pragma pack(push, 1)

class CNetwork {
private:
    uintptr_t m_EntityAddr = 0;
    uintptr_t m_NetObjAddr = 0;

public:
    CNetwork() = default;

    CNetwork(uintptr_t entityAddr) : m_EntityAddr(entityAddr) {
        if (entityAddr) {
            m_NetObjAddr = Framework::Memory::ReadMemory<uintptr_t>(entityAddr + 0xD0);
        }
    }

    bool IsValid() const { return m_NetObjAddr != 0; }

    int16_t GetObjectId() const { return Framework::Memory::ReadMemory<int16_t>(m_NetObjAddr + 0x0A); }
    int8_t GetOwnerId() const { return Framework::Memory::ReadMemory<int8_t>(m_NetObjAddr + 0x49); }
    void SetOwnerId(int8_t id) { Framework::Memory::WriteMemory<int8_t>(m_NetObjAddr + 0x49, id); }
    void SetWantsToBeOwner(int8_t id) { Framework::Memory::WriteMemory<int8_t>(m_NetObjAddr + 0x4A, id); }
    bool IsRemote() const { return Framework::Memory::ReadMemory<uint8_t>(m_NetObjAddr + 0x4B) != 0; }
    void SetIsRemote(bool val) { Framework::Memory::WriteMemory<uint8_t>(m_NetObjAddr + 0x4B, val ? 1 : 0); }
    uint32_t GetOwnershipToken() const { return Framework::Memory::ReadMemory<uint32_t>(m_NetObjAddr + 0x88); }
    void SetOwnershipToken(uint32_t t) { Framework::Memory::WriteMemory<uint32_t>(m_NetObjAddr + 0x88, t); }
    void SetBubble(int8_t b) { Framework::Memory::WriteMemory<int8_t>(m_NetObjAddr + 0x40, b); }

    bool IsVisibleToScript() const {
        if (m_NetObjAddr) {
            uint8_t isInvisible = Framework::Memory::ReadMemory<uint8_t>(m_NetObjAddr + 0xD1);
            if (isInvisible != 1) return false;

            uint8_t scriptFlagA = Framework::Memory::ReadMemory<uint8_t>(m_NetObjAddr + 0xD3);
            if ((scriptFlagA & 1) != 0) {
                uint8_t scriptFlagB = Framework::Memory::ReadMemory<uint8_t>(m_NetObjAddr + 0xD6);
                return (scriptFlagB & 2) != 0;
            }
        }

        return true;
    }

    static uintptr_t GetNetworkPlayerMgrAddress() {
        return Framework::Memory::ReadMemory<uintptr_t>(Cheat::g_Fivem.ModuleBase + Cheat::Offsets::NetworkPlayerMgr);
    }

    static uintptr_t GetLocalNetPlayerPtr() {
        uintptr_t mgr = GetNetworkPlayerMgrAddress();
        if (!mgr) return 0;
        return Framework::Memory::ReadMemory<uintptr_t>(mgr + 0xE8);
    }

    static uint8_t GetLocalPlayerId() {
        uintptr_t localPlayer = GetLocalNetPlayerPtr();
        if (!localPlayer) return 0;
        return Framework::Memory::ReadMemory<uint8_t>(localPlayer + 0x21);
    }

    static int32_t GetLocalBubbleId() {
        uintptr_t localPlayer = GetLocalNetPlayerPtr();
        if (!localPlayer) return 0;
        uintptr_t nonPhysical = Framework::Memory::ReadMemory<uintptr_t>(localPlayer + 0x10);
        if (!nonPhysical) return 0;
        return Framework::Memory::ReadMemory<int32_t>(nonPhysical + 0x08);
    }

    static void LeaveSession() {
        if (Cheat::Offsets::IsSessionStarted) {
            Framework::Memory::WriteMemory<bool>(Cheat::Offsets::IsSessionStarted, false);
        }
    }

    static void EnterSession() {
        if (Cheat::Offsets::IsSessionStarted) {
            Framework::Memory::WriteMemory<bool>(Cheat::Offsets::IsSessionStarted, true);
        }
    }

    static CProjectSyncTree* GetSyncTree(const std::string& SyncName) {
        uint64_t SyncTree = Cheat::Offsets::NetSync;
        if (!SyncTree) return nullptr;

        static std::map<std::string, uint64_t> SyncTreeTypes =
        {
            {XorStr("CPedSyncTree"), SyncTree + 0x26},
            {XorStr("CObjectSyncTree"), SyncTree + 0x2E},
            {XorStr("CHeliSyncTree"), SyncTree + 0x36},
            {XorStr("CDoorSyncTree"), SyncTree + 0x3E},
            {XorStr("CBoatSyncTree"), SyncTree + 0x46},
            {XorStr("CBikeSyncTree"), SyncTree + 0x4E},
            {XorStr("CAutomobileSyncTree"), SyncTree + 0x56},
            {XorStr("CPickupSyncTree"), SyncTree + 0x5E},
            {XorStr("CTrainSyncTree"), SyncTree + 0x82},
            {XorStr("CPlayerSyncTree"), SyncTree + 0x8A},
            {XorStr("CSubmarineSyncTree"), SyncTree + 0x92},
            {XorStr("CPlaneSyncTree"), SyncTree + 0x9A},
            {XorStr("CPickupPlacementSyncTree"), SyncTree + 0xA2}
        };

        auto it = SyncTreeTypes.find(SyncName);
        if (it == SyncTreeTypes.end()) return nullptr;
        uint64_t SyncTreeOffset = it->second;

        int rel = Framework::Memory::ReadMemory<int>(SyncTreeOffset + 3);
        return (CProjectSyncTree*)Framework::Memory::ReadMemory<uint64_t>(SyncTreeOffset + rel + 7);
    }

    bool RequestControl(int attempts = 20) {
        if (!IsValid()) return false;

        uint8_t myId = GetLocalPlayerId();
        if (GetOwnerId() == myId) return true;

        int32_t myBubbleId = GetLocalBubbleId();

        for (int i = 0; i < attempts; i++) {
            if (GetOwnerId() == myId) return true;

            SetOwnerId(myId);
            SetWantsToBeOwner(myId);
            SetIsRemote(false);
            SetOwnershipToken(GetOwnershipToken() + 1);

            if (myBubbleId != 0) {
                SetBubble(static_cast<int8_t>(myBubbleId));
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }

        return (GetOwnerId() == myId);
    }
};

#pragma pack(pop)
