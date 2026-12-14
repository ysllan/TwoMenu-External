#pragma once
#include "Structs.hpp"
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <vector>
#include <string>
#include <memory>
#include <sstream>
#include <iomanip>
#include <iostream>

namespace Framework
{
	namespace Memory
	{
		HWND GetWindowHandleByPID(DWORD Pid);
		DWORD GetProcessPidByName(std::wstring ProcessName);
		std::wstring GetProcessNameByPid(DWORD Pid);
		uint64_t GetModuleBaseByName(DWORD Pid, std::wstring ModuleName);
		uint64_t GetModuleBaseSizeByName(DWORD Pid, std::wstring ModuleName);
		DWORD GetProcessThreadID(DWORD Pid);
		void AttachProcess(DWORD Pid);
		void DetachProcess();
		HANDLE GetProcessHandle();
		NTSTATUS ReadProcessMemoryImpl(uint64_t ReadAddress, LPVOID Read, SIZE_T Size, PSIZE_T BytesRead = nullptr);
		bool WriteProcessMemoryImpl(uint64_t WriteAddress, LPVOID Write, SIZE_T Size);
		std::string ReadProcessMemoryString(uint64_t ReadAddress, SIZE_T MaxSize);
		uint64_t FindSignature(std::vector<uint8_t> Signature, uintptr_t ModuleBase, uintptr_t ModuleBaseSize);
		uint64_t FindSignatureStr(std::string Pattern, uintptr_t ModuleBase, uintptr_t ModuleBaseSize);
		uint64_t FindPattern(const char* pattern, const char* mask, uintptr_t ModuleBase, uintptr_t ModuleBaseSize);
		uint64_t PatternScan(std::vector<uint8_t> Pattern, int InstructionLength, uintptr_t ModuleBase, uintptr_t ModuleBaseSize);
		uint64_t ResolveRelativeAddress(uint64_t Addr, int InstructionLength);
		uint64_t CreateCodeCave(size_t Size);
		bool FreeCodeCave(uint64_t Addr);
		bool WriteBytes(uint64_t WriteAddress, std::vector<uint8_t> Bytes);
		bool PatchNOP(uint64_t Address, size_t Count);
		bool HookJMP(uint64_t HookAddress, uint64_t JmpToAddress);

		template <typename T, typename B>
		T ReadMemory(B ReadAddress)
		{
			T Read = {};
			ReadProcessMemoryImpl((uint64_t)ReadAddress, &Read, sizeof(T));
			return Read;
		}

		template <typename T, typename B>
		bool WriteMemory(B WriteAddress, T Value)
		{
			return WriteProcessMemoryImpl((uint64_t)WriteAddress, &Value, sizeof(T));
		}
	}
}
