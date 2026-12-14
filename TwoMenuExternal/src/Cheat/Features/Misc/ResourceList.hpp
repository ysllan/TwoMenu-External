#pragma once
#include <vector>
#include <string>
#include <mutex>
#include <thread>
#include <Cheat/SDK/Fivem.hpp>
#include <Framework/Framework.hpp>

namespace Cheat
{
	namespace Features
	{
		namespace Exploits
		{
			enum eResourceState : uint32_t {
				Uninitialized,
				Stopped,
				Starting,
				Started,
				Stopping
			};

			struct Resources_t {
				uintptr_t Pointer = 0;
				std::string Path;
				eResourceState State = eResourceState::Uninitialized;
			};

			inline std::vector<Resources_t> vResources;
			inline std::recursive_mutex ResourceMutex;

			class cResourceList {
			private:
				uintptr_t ModuleBase = 0;
				uintptr_t ResourceListBasePtr = 0;
				uintptr_t ResourceSigAddr = 0;
				uintptr_t StopResourceSigAddr = 0;

				std::string ResourceListSig = XorStr("48 8B 05 ? ? ? ? 48 8D 14 F0");
				std::string StopResourceSig = XorStr("48 89 5C 24 ? 57 48 83 EC ? 48 8B F9 48 8B 89 ? ? ? ? E8 ? ? ? ? 83 BF");

			public:
				void Stop(uintptr_t ResourcePtr)	
				{
					DWORD Pid = g_Fivem.GetPid();
					if (!Pid || !ResourcePtr) return;

					if (!ModuleBase)
						ModuleBase = Framework::Memory::GetModuleBaseByName(Pid, XorStr(L"citizen-resources-core.dll"));

					if (!ModuleBase) return;

					if (!StopResourceSigAddr)
						StopResourceSigAddr = Framework::Memory::FindSignatureStr(StopResourceSig, ModuleBase, 0x500000);

					if (StopResourceSigAddr)
					{
						std::vector<uint8_t> ShellCode =
						{
							0x51, 0x48, 0xB9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							0xFF, 0x15, 0x02, 0x00, 0x00, 0x00, 0xEB, 0x08,
							0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							0x59, 0xB8, 0x01, 0x00, 0x00, 0x00, 0xC3
						};

						uintptr_t Cave = Framework::Memory::CreateCodeCave(ShellCode.size());
						if (Cave)
						{
							memcpy(ShellCode.data() + 3, &ResourcePtr, sizeof(ResourcePtr));
							memcpy(ShellCode.data() + 19, &StopResourceSigAddr, sizeof(StopResourceSigAddr));

							Framework::Memory::WriteProcessMemoryImpl(Cave, ShellCode.data(), ShellCode.size());

							HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, Pid);
							if (hProcess)
							{
								HANDLE RemoteThread = CreateRemoteThread(hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)Cave, NULL, 0, NULL);
								
								if (RemoteThread)
								{
									WaitForSingleObject(RemoteThread, INFINITE);
									CloseHandle(RemoteThread);
								}
								CloseHandle(hProcess);
							}

							Framework::Memory::FreeCodeCave(Cave);
						}
					}
				}

				void List()
				{
					DWORD Pid = g_Fivem.GetPid();
					if (!Pid) return;

					if (!ModuleBase)
						ModuleBase = Framework::Memory::GetModuleBaseByName(Pid, XorStr(L"citizen-resources-core.dll"));

					if (!ModuleBase) return;

					if (!ResourceSigAddr)
						ResourceSigAddr = Framework::Memory::FindSignatureStr(ResourceListSig, ModuleBase, 0x500000);

					if (ResourceSigAddr && !ResourceListBasePtr) {
						ResourceListBasePtr = Framework::Memory::ResolveRelativeAddress(ResourceSigAddr, 7);
					}

					uintptr_t CurrentListAddress = 0;
					if (ResourceListBasePtr)
						CurrentListAddress = Framework::Memory::ReadMemory<uintptr_t>(ResourceListBasePtr);

					if (CurrentListAddress)
					{
						std::lock_guard<std::recursive_mutex> lock(ResourceMutex);
						vResources.clear();

						for (size_t i = 0; i < 512; i++)
						{
							uintptr_t pResource = Framework::Memory::ReadMemory<uintptr_t>(CurrentListAddress + (i * 8U));
							if (!pResource || pResource < 0x10000) continue;

							uintptr_t PathPtr = Framework::Memory::ReadMemory<uintptr_t>(pResource + 0xF0);
							if (!PathPtr || PathPtr < 0x10000) continue;

							std::string PathName = Framework::Memory::ReadProcessMemoryString(PathPtr, 256);
							if (PathName.empty()) continue;

							if (PathName.find(XorStr("resources")) == std::string::npos) continue;

							bool AlreadyExists = false;
							for (const auto& existing : vResources)
							{
								if (existing.Path == PathName)
								{
									AlreadyExists = true;
									break;
								}
							}
							if (AlreadyExists) continue;

							uint32_t State = Framework::Memory::ReadMemory<uint32_t>(pResource + 0x118);

							Resources_t Resource;
							Resource.Pointer = pResource;
							Resource.Path = PathName;
							Resource.State = (eResourceState)State;

							vResources.push_back(Resource);
						}
					}
				}
			};

			inline cResourceList g_ResourceList;
		}
	}
}