#include "Memory.hpp"
#include <sstream>
#include <iomanip>
#include <memory>

static HANDLE AttachedProcessHandle = NULL;
static DWORD AttachedProcessPid = 0;

std::vector<uint8_t> Pattern2Vector(std::string Pattern) {
	std::vector<uint8_t> result;
	std::stringstream ss(Pattern);
	std::string token;
	while (ss >> token) {
		if (token == "??" || token == "?") result.push_back(0);
		else result.push_back((uint8_t)strtoul(token.c_str(), nullptr, 16));
	}
	return result;
}

struct TGetWindowHandleData { DWORD Pid; std::wstring WindowName; HWND hWnd; };
BOOL CALLBACK EnumWindowsCallback(HWND Handle, LPARAM lParam) {
	TGetWindowHandleData& Data = *(TGetWindowHandleData*)lParam;
	DWORD Pid = 0;
	GetWindowThreadProcessId(Handle, &Pid);
	if (Data.Pid == Pid) { Data.hWnd = Handle; return false; }
	return true;
}

namespace Framework
{
	namespace Memory
	{
		HWND GetWindowHandleByPID(DWORD Pid)
		{
			TGetWindowHandleData HandleData{ Pid, L"", NULL };
			EnumWindows(EnumWindowsCallback, (LPARAM)&HandleData);
			return HandleData.hWnd;
		}

		DWORD GetProcessPidByName(std::wstring ProcessName)
		{
			HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
			if (hSnapshot == INVALID_HANDLE_VALUE) return 0;
			PROCESSENTRY32W ProcessEntry;
			ProcessEntry.dwSize = sizeof(ProcessEntry);
			DWORD Pid = 0;
			if (Process32FirstW(hSnapshot, &ProcessEntry)) {
				do {
					if (_wcsicmp(ProcessEntry.szExeFile, ProcessName.c_str()) == 0) {
						Pid = ProcessEntry.th32ProcessID;
						break;
					}
				} while (Process32NextW(hSnapshot, &ProcessEntry));
			}
			CloseHandle(hSnapshot);
			return Pid;
		}

		std::wstring GetProcessNameByPid(DWORD Pid)
		{
			HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, Pid);
			if (!hProcess) return L"";
			wchar_t processName[MAX_PATH] = { 0 };
			DWORD size = MAX_PATH;
			if (QueryFullProcessImageNameW(hProcess, 0, processName, &size)) {
				CloseHandle(hProcess);
				std::wstring fullPath(processName);
				size_t pos = fullPath.find_last_of(L"\\/");
				return (pos != std::wstring::npos) ? fullPath.substr(pos + 1) : fullPath;
			}
			CloseHandle(hProcess);
			return L"";
		}

		uint64_t GetModuleBaseByName(DWORD Pid, std::wstring ModuleName)
		{
			HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, Pid);
			if (hSnapshot == INVALID_HANDLE_VALUE) return 0;
			MODULEENTRY32W ModuleEntry;
			ModuleEntry.dwSize = sizeof(ModuleEntry);
			uint64_t BaseAddr = 0;
			if (Module32FirstW(hSnapshot, &ModuleEntry)) {
				do {
					if (_wcsicmp(ModuleEntry.szModule, ModuleName.c_str()) == 0) {
						BaseAddr = (uint64_t)ModuleEntry.modBaseAddr;
						break;
					}
				} while (Module32NextW(hSnapshot, &ModuleEntry));
			}
			CloseHandle(hSnapshot);
			return BaseAddr;
		}

		uint64_t GetModuleBaseSizeByName(DWORD Pid, std::wstring ModuleName)
		{
			HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, Pid);
			if (hSnapshot == INVALID_HANDLE_VALUE) return 0;
			MODULEENTRY32W ModuleEntry;
			ModuleEntry.dwSize = sizeof(ModuleEntry);
			uint64_t BaseSize = 0;
			if (Module32FirstW(hSnapshot, &ModuleEntry)) {
				do {
					if (_wcsicmp(ModuleEntry.szModule, ModuleName.c_str()) == 0) {
						BaseSize = (uint64_t)ModuleEntry.modBaseSize;
						break;
					}
				} while (Module32NextW(hSnapshot, &ModuleEntry));
			}
			CloseHandle(hSnapshot);
			return BaseSize;
		}

		DWORD GetProcessThreadID(DWORD Pid)
		{
			HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
			if (hSnapshot == INVALID_HANDLE_VALUE) return 0;
			THREADENTRY32 te32;
			te32.dwSize = sizeof(THREADENTRY32);
			if (Thread32First(hSnapshot, &te32)) {
				do {
					if (te32.th32OwnerProcessID == Pid) {
						CloseHandle(hSnapshot);
						return te32.th32ThreadID;
					}
				} while (Thread32Next(hSnapshot, &te32));
			}
			CloseHandle(hSnapshot);
			return 0;
		}

		void AttachProcess(DWORD Pid)
		{
			AttachedProcessPid = Pid;
			AttachedProcessHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, Pid);
		}

		void DetachProcess()
		{
			if (AttachedProcessHandle) CloseHandle(AttachedProcessHandle);
			AttachedProcessHandle = NULL;
			AttachedProcessPid = 0;
		}

		HANDLE GetProcessHandle() { return AttachedProcessHandle; }

		NTSTATUS ReadProcessMemoryImpl(uint64_t ReadAddress, LPVOID Read, SIZE_T Size, PSIZE_T BytesRead)
		{
			if (!AttachedProcessHandle) return -1;
			SIZE_T localBytesRead = 0;
			NTSTATUS status = ZwReadVirtualMemory(AttachedProcessHandle, (PVOID)ReadAddress, Read, Size, &localBytesRead);
			if (BytesRead) *BytesRead = localBytesRead;
			return status;
		}

		bool WriteProcessMemoryImpl(uint64_t WriteAddress, LPVOID Write, SIZE_T Size)
		{
			if (!AttachedProcessHandle) return false;

			static uint32_t id = 0;
			static LPVOID stub = nullptr;

			if (!id) {
				HMODULE ntdll = GetModuleHandleA("ntdll.dll");
				if (ntdll) {
					PBYTE func = (PBYTE)GetProcAddress(ntdll, "NtWriteVirtualMemory");
					if (func) id = *(uint32_t*)(func + 4);
				}
			}

			if (!stub) {
				uint8_t code[] = { 0x4C, 0x8B, 0xD1, 0xB8, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x05, 0xC3 };
				stub = VirtualAlloc(nullptr, sizeof(code), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
				if (stub) memcpy(stub, code, sizeof(code));
			}

			if (!id || !stub) return false;

			*(uint32_t*)((uint8_t*)stub + 4) = id;
			using Fn = NTSTATUS(NTAPI*)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);
			SIZE_T written = 0;
			return ((Fn)stub)(AttachedProcessHandle, (PVOID)WriteAddress, Write, Size, &written) >= 0;
		}

		std::string ReadProcessMemoryString(uint64_t ReadAddress, SIZE_T MaxSize)
		{
			if (!AttachedProcessHandle || !ReadAddress) return "";
			std::string result;
			result.reserve(MaxSize);
			for (SIZE_T i = 0; i < MaxSize; i++) {
				char ch = ReadMemory<char>(ReadAddress + i);
				if (ch == '\0') break;
				result.push_back(ch);
			}
			return result;
		}

		uint64_t FindSignature(std::vector<uint8_t> Signature, uintptr_t ModuleBase, uintptr_t ModuleBaseSize)
		{
			if (!AttachedProcessHandle || !ModuleBase) return 0;
			const size_t chunkSize = 0x1000;
			std::unique_ptr<uint8_t[]> buffer = std::make_unique<uint8_t[]>(chunkSize);
			size_t sigSize = Signature.size();
			if (sigSize == 0) return 0;
			for (uintptr_t current = ModuleBase; current < ModuleBase + ModuleBaseSize; current += chunkSize)
			{
				SIZE_T bytesRead = 0;
				ZwReadVirtualMemory(AttachedProcessHandle, (PVOID)current, buffer.get(), chunkSize, &bytesRead);
				if (bytesRead == 0) continue;
				for (size_t i = 0; i < bytesRead; ++i)
				{
					if (i + sigSize > bytesRead) break;
					bool found = true;
					for (size_t j = 0; j < sigSize; ++j)
					{
						if (Signature[j] != 0 && Signature[j] != buffer[i + j])
						{
							found = false;
							break;
						}
					}
					if (found)
						return current + i;
				}
			}
			return 0;
		}

		uint64_t FindSignatureStr(std::string Pattern, uintptr_t ModuleBase, uintptr_t ModuleBaseSize)
		{
			return FindSignature(Pattern2Vector(Pattern), ModuleBase, ModuleBaseSize);
		}

		uint64_t FindPattern(const char* pattern, const char* mask, uintptr_t ModuleBase, uintptr_t ModuleBaseSize)
		{
			if (!AttachedProcessHandle || !ModuleBase) return 0;
			const size_t chunkSize = 0x1000;
			std::unique_ptr<uint8_t[]> buffer = std::make_unique<uint8_t[]>(chunkSize);
			size_t patternLen = strlen(mask);
			if (patternLen == 0) return 0;
			for (uintptr_t current = ModuleBase; current < ModuleBase + ModuleBaseSize; current += chunkSize)
			{
				SIZE_T bytesRead = 0;
				ZwReadVirtualMemory(AttachedProcessHandle, (PVOID)current, buffer.get(), chunkSize, &bytesRead);
				if (bytesRead == 0) continue;
				for (size_t i = 0; i < bytesRead; ++i)
				{
					if (i + patternLen > bytesRead) break;
					bool found = true;
					for (size_t j = 0; j < patternLen; ++j)
					{
						if (mask[j] == 'x' && pattern[j] != (char)buffer[i + j])
						{
							found = false;
							break;
						}
					}
					if (found)
						return current + i;
				}
			}
			return 0;
		}

		uint64_t PatternScan(std::vector<uint8_t> Pattern, int InstructionLength, uintptr_t ModuleBase, uintptr_t ModuleBaseSize)
		{
			uint64_t address = FindSignature(Pattern, ModuleBase, ModuleBaseSize);
			if (address && InstructionLength != 0) {
				address = ResolveRelativeAddress(address, InstructionLength);
			}
			return address;
		}

		uint64_t ResolveRelativeAddress(uint64_t Addr, int InstructionLength)
		{
			if (!Addr) return 0;
			int32_t Offset = ReadMemory<int32_t>(Addr + (InstructionLength - 4));
			return Addr + InstructionLength + Offset;
		}

		uint64_t CreateCodeCave(size_t Size)
		{
			if (!AttachedProcessHandle) return 0;
			PVOID AllocAddr = nullptr;
			SIZE_T AllocSize = Size;
			NTSTATUS Status = ZwAllocateVirtualMemory(AttachedProcessHandle, &AllocAddr, 0, &AllocSize, 0x3000, 0x40);
			if (NT_SUCCESS(Status))
				return (uint64_t)AllocAddr;
			return 0;
		}

		bool FreeCodeCave(uint64_t Addr)
		{
			if (!AttachedProcessHandle || !Addr) return false;
			PVOID BaseAddr = (PVOID)Addr;
			SIZE_T RegionSize = 0;
			NTSTATUS Status = ZwFreeVirtualMemory(AttachedProcessHandle, &BaseAddr, &RegionSize, 0x8000);
			return NT_SUCCESS(Status);
		}

		bool WriteBytes(uint64_t WriteAddress, std::vector<uint8_t> Bytes)
		{
			return WriteProcessMemoryImpl(WriteAddress, Bytes.data(), Bytes.size());
		}

		bool PatchNOP(uint64_t Address, size_t Count)
		{
			if (!AttachedProcessHandle || Count == 0) return false;
			std::vector<uint8_t> nops(Count, 0x90);
			return WriteBytes(Address, nops);
		}

		bool HookJMP(uint64_t HookAddress, uint64_t JmpToAddress)
		{
			if (!AttachedProcessHandle) return false;
			uint8_t jmpPatch[14] = { 0xFF, 0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
			memcpy(&jmpPatch[6], &JmpToAddress, sizeof(uint64_t));
			return WriteBytes(HookAddress, std::vector<uint8_t>(jmpPatch, jmpPatch + 14));
		}
	}
}
