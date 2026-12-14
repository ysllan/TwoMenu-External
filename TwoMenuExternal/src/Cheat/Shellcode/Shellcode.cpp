#include "Shellcode.hpp"
#include <Cheat/SDK/Offsets.hpp>
#include <Cheat/SDK/Fivem.hpp>
#include <Framework/Framework.hpp>

namespace Cheat
{
	namespace Shellcode
	{
		// Padrão de Syscall do projeto (baseado em Memory.cpp)
		static uint32_t GetSyscallId(const char* name)
		{
			static HMODULE ntdll = GetModuleHandleA("ntdll.dll");
			if (!ntdll) return 0;
			PBYTE func = (PBYTE)GetProcAddress(ntdll, name);
			if (!func) return 0;
			return *(uint32_t*)(func + 4);
		}

		static LPVOID GetSyscallStub()
		{
			static LPVOID stub = nullptr;
			if (!stub) {
				uint8_t code[] = { 0x4C, 0x8B, 0xD1, 0xB8, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x05, 0xC3 };
				stub = VirtualAlloc(nullptr, sizeof(code), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
				if (stub) memcpy(stub, code, sizeof(code));
			}
			return stub;
		}

		uint64_t Execute(std::vector<uint8_t> bytes)
		{
			HANDLE hProc = Framework::Memory::GetProcessHandle();
			if (!hProc || bytes.empty()) return 0;

			std::vector<uint8_t> protectedBytes = bytes;
			
			if (!protectedBytes.empty() && protectedBytes.back() == 0xC3) {
				protectedBytes.pop_back();
			}
			
			protectedBytes.push_back(0xC3);

			static uint32_t allocId = GetSyscallId("NtAllocateVirtualMemory");
			static uint32_t freeId = GetSyscallId("NtFreeVirtualMemory");
			static uint32_t threadId = GetSyscallId("NtCreateThreadEx");
			static uint32_t waitId = GetSyscallId("NtWaitForSingleObject");
			static uint32_t queryId = GetSyscallId("NtQueryInformationThread");
			static uint32_t closeId = GetSyscallId("NtClose");
			LPVOID stub = GetSyscallStub();

			PVOID allocatedMem = nullptr;
			SIZE_T regionSize = protectedBytes.size();
			
			if (allocId && stub) {
				*(uint32_t*)((uint8_t*)stub + 4) = allocId;
				using Fn = NTSTATUS(NTAPI*)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG);
				((Fn)stub)(hProc, &allocatedMem, 0, &regionSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
			} else {
				allocatedMem = VirtualAllocEx(hProc, nullptr, protectedBytes.size(), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
			}
			
			if (!allocatedMem) return 0;

			Framework::Memory::WriteProcessMemoryImpl((uintptr_t)allocatedMem, protectedBytes.data(), protectedBytes.size());

			HANDLE hThread = NULL;
			if (threadId && stub) {
				*(uint32_t*)((uint8_t*)stub + 4) = threadId;
				using Fn = NTSTATUS(NTAPI*)(PHANDLE, ACCESS_MASK, PVOID, HANDLE, PVOID, PVOID, ULONG, ULONG_PTR, SIZE_T, SIZE_T, PVOID);
				((Fn)stub)(&hThread, THREAD_ALL_ACCESS, nullptr, hProc, (LPTHREAD_START_ROUTINE)allocatedMem, nullptr, FALSE, 0, 0, 0, nullptr);
			} else {
				hThread = CreateRemoteThread(hProc, NULL, 0, (LPTHREAD_START_ROUTINE)allocatedMem, NULL, 0, NULL);
			}
			
			if (!hThread) {
				if (freeId && stub) {
					*(uint32_t*)((uint8_t*)stub + 4) = freeId;
					using Fn = NTSTATUS(NTAPI*)(HANDLE, PVOID*, PSIZE_T, ULONG);
					SIZE_T size = 0;
					((Fn)stub)(hProc, &allocatedMem, &size, MEM_RELEASE);
				} else {
					VirtualFreeEx(hProc, allocatedMem, 0, MEM_RELEASE);
				}
				return 0;
			}

			if (waitId && stub) {
				*(uint32_t*)((uint8_t*)stub + 4) = waitId;
				using Fn = NTSTATUS(NTAPI*)(HANDLE, BOOLEAN, PLARGE_INTEGER);
				LARGE_INTEGER timeout;
				timeout.QuadPart = -5000 * 10000; // 5 seconds
				((Fn)stub)(hThread, FALSE, &timeout);
			} else {
				WaitForSingleObject(hThread, 5000);
			}

			DWORD exitCode = 0;
			if (queryId && stub) {
				struct {
					NTSTATUS ExitStatus;
					PVOID TebBaseAddress;
					struct {
						HANDLE UniqueProcess;
						HANDLE UniqueThread;
					} ClientId;
					ULONG_PTR AffinityMask;
					LONG Priority;
					LONG BasePriority;
				} tbi;
				*(uint32_t*)((uint8_t*)stub + 4) = queryId;
				using Fn = NTSTATUS(NTAPI*)(HANDLE, int, PVOID, ULONG, PULONG);
				if (((Fn)stub)(hThread, 0, &tbi, sizeof(tbi), nullptr) >= 0) {
					exitCode = tbi.ExitStatus;
				}
			} else {
				GetExitCodeThread(hThread, &exitCode);
			}

			if (closeId && stub) {
				*(uint32_t*)((uint8_t*)stub + 4) = closeId;
				using Fn = NTSTATUS(NTAPI*)(HANDLE);
				((Fn)stub)(hThread);
			} else {
				CloseHandle(hThread);
			}

			std::vector<uint8_t> zeroFill(protectedBytes.size(), 0);
			Framework::Memory::WriteProcessMemoryImpl((uintptr_t)allocatedMem, zeroFill.data(), zeroFill.size());

			if (freeId && stub) {
				*(uint32_t*)((uint8_t*)stub + 4) = freeId;
				using Fn = NTSTATUS(NTAPI*)(HANDLE, PVOID*, PSIZE_T, ULONG);
				SIZE_T size = 0;
				((Fn)stub)(hProc, &allocatedMem, &size, MEM_RELEASE);
			} else {
				VirtualFreeEx(hProc, allocatedMem, 0, MEM_RELEASE);
			}

			return (uint64_t)exitCode;
		}

		void Call(uint64_t Address, std::vector<ArgInfo> Args)
		{
			if (!Address) return;

			std::vector<uint8_t> bytes;
			size_t numArgs = Args.size();
			int32_t numStackArgs = (numArgs > 4) ? (int32_t)(numArgs - 4) : 0;

			int32_t stackSpace = 32 + (numStackArgs * 8);
			stackSpace = (stackSpace + 15) & ~15;

			bytes.insert(bytes.end(), { 0x48, 0x83, 0xEC, (uint8_t)(stackSpace + 8) });

			for (size_t i = 0; i < numArgs; i++) {
				bytes.insert(bytes.end(), { 0x48, 0xB8 });
				uint8_t* pVal = (uint8_t*)&Args[i].Value;
				for (int j = 0; j < 8; j++) bytes.push_back(pVal[j]);

				if (Args[i].IsPointer) {
					if (Args[i].Offset <= 0x7F) {
						bytes.insert(bytes.end(), { 0x48, 0x8B, 0x40, (uint8_t)Args[i].Offset });
					}
					else {
						bytes.insert(bytes.end(), { 0x48, 0x8B, 0x80 });
						uint8_t* pOff = (uint8_t*)&Args[i].Offset;
						for (int j = 0; j < 4; j++) bytes.push_back(pOff[j]);
					}
				}

				if (i == 0)      bytes.insert(bytes.end(), { 0x48, 0x89, 0xC1 });
				else if (i == 1) bytes.insert(bytes.end(), { 0x48, 0x89, 0xC2 });
				else if (i == 2) bytes.insert(bytes.end(), { 0x49, 0x89, 0xC0 });
				else if (i == 3) bytes.insert(bytes.end(), { 0x49, 0x89, 0xC1 });
				else {
					int32_t offset = (int32_t)(i * 8);
					bytes.insert(bytes.end(), { 0x48, 0x89, 0x44, 0x24, (uint8_t)offset });
				}
			}

			bytes.insert(bytes.end(), { 0x48, 0xB8 });
			uint8_t* pAddr = (uint8_t*)&Address;
			for (int i = 0; i < 8; i++) bytes.push_back(pAddr[i]);

			bytes.insert(bytes.end(), { 0xFF, 0xD0 });

			bytes.insert(bytes.end(), { 0x48, 0x83, 0xC4, (uint8_t)(stackSpace + 8) });
			bytes.push_back(0xC3);

			Execute(bytes);
		}

		void NetworkOverrideClockTime(int Hours, int Minutes, int Seconds)
		{
			if (!Offsets::NetworkOverrideClockTime) return;
			Call(Offsets::NetworkOverrideClockTime, { {(uint64_t)Hours, 0, false}, {(uint64_t)Minutes, 0, false}, {(uint64_t)Seconds, 0, false} });
		}

		void NetworkStartTutorialSession()
		{
			if (!Offsets::NetworkStartTutorialSession) return;
			Call(Offsets::NetworkStartTutorialSession, {});
		}
		void NetworkEndTutorialSession()
		{
			if (!Offsets::NetworkEndTutorialSession) return;
			Call(Offsets::NetworkEndTutorialSession, {});
		}

		void SetEntityNetworkInvisible(int EntityHandle, bool Toggle)
		{
			if (!Offsets::NetworkSetEntityInvisible) return;
			Call(Offsets::NetworkSetEntityInvisible, { {(uint64_t)EntityHandle, 0, false}, {(uint64_t)Toggle, 0, false} });
		}

		void SetPedInVehicle(uint64_t Ped, uint64_t Vehicle, int Seat, int Flags)
		{
			if (!Offsets::SetPedInVehicle) return;
			Call(Offsets::SetPedInVehicle, { {(uint64_t)Ped}, {(uint64_t)Vehicle}, {(uint64_t)Seat}, {(uint64_t)Flags} });
		}

		void SetEntityAsNoLongerNeeded(int EntityHandle)
		{
			if (!Offsets::SetEntityAsNoLongerNeeded) return;

			std::vector<uint8_t> bytes;

			bytes.insert(bytes.end(), { 0x48, 0x83, 0xEC, 0x28 });

			bytes.insert(bytes.end(), { 0xC7, 0x44, 0x24, 0x20 });
			uint8_t* pHandle = (uint8_t*)&EntityHandle;
			for (int i = 0; i < 4; i++) bytes.push_back(pHandle[i]);

			bytes.insert(bytes.end(), { 0x48, 0x8D, 0x4C, 0x24, 0x20 });

			bytes.insert(bytes.end(), { 0x48, 0xB8 });
			uint64_t funcAddr = Offsets::SetEntityAsNoLongerNeeded;
			uint8_t* pFunc = (uint8_t*)&funcAddr;
			for (int i = 0; i < 8; i++) bytes.push_back(pFunc[i]);

			bytes.insert(bytes.end(), { 0xFF, 0xD0 });

			bytes.insert(bytes.end(), { 0x48, 0x83, 0xC4, 0x28 });
			bytes.push_back(0xC3);

			Execute(bytes);
		}

		bool IsVisible(uint64_t PedAddress)
		{
			if (!Offsets::IsEntityOccluded || !PedAddress) return false;

			std::vector<uint8_t> bytes;

			bytes.push_back(0x48); bytes.push_back(0x83); bytes.push_back(0xEC); bytes.push_back(0x28);

			bytes.push_back(0x48); bytes.push_back(0xB9);
			uint8_t* pPed = (uint8_t*)&PedAddress;
			for (int i = 0; i < 8; i++) bytes.push_back(pPed[i]);

			bytes.push_back(0x48); bytes.push_back(0x31); bytes.push_back(0xD2);

			bytes.push_back(0x48); bytes.push_back(0xB8);
			uint64_t funcAddr = Offsets::IsEntityOccluded;
			uint8_t* pFunc = (uint8_t*)&funcAddr;
			for (int i = 0; i < 8; i++) bytes.push_back(pFunc[i]);

			bytes.push_back(0xFF); bytes.push_back(0xD0);

			bytes.push_back(0x48); bytes.push_back(0x83); bytes.push_back(0xC4); bytes.push_back(0x28);

			bytes.push_back(0xC3);

			uint64_t Result = Execute(bytes);

			return ((Result & 0xFF) == 0);
		}
		int PointerToHandle(uint64_t Address)
		{
			uint64_t FnAddr = Offsets::PointerToHandle;
			if (!FnAddr || !Address) return 0;

			std::vector<uint8_t> ShellCode =
			{
				0x48, 0xB9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // mov rcx, [Address]
				0x48, 0x83, 0xEC, 0x20,                         // sub rsp, 20h
				0xFF, 0x15, 0x02, 0x00, 0x00, 0x00,             // call qword ptr [rip + 2]
				0xEB, 0x08,                                     // jmp over address
				0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // [Espaço para o FnAddr - Offset 22]
				0x48, 0x83, 0xC4, 0x20,                         // add rsp, 20h
				0xC3                                            // ret
			};

			*reinterpret_cast<uint64_t*>(&ShellCode[2]) = Address;
			*reinterpret_cast<uint64_t*>(&ShellCode[22]) = FnAddr;

			return (int)Execute(ShellCode);
		}
 	}
}
