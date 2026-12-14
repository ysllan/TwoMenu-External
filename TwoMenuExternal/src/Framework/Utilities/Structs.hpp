#pragma once
#include <windows.h>
#include <winternl.h>

#pragma comment(lib, "ntdll.lib")

#ifndef _NTSTATUS_
#ifndef NTSTATUS
typedef LONG NTSTATUS;
#endif
#endif

#ifndef NT_SUCCESS
#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
#endif

#ifndef THREAD_ALL_ACCESS
#define THREAD_ALL_ACCESS (STANDARD_RIGHTS_REQUIRED | SYNCHRONIZE | 0xFFFF)
#endif

extern "C" {
	NTSYSCALLAPI NTSTATUS NTAPI ZwReadVirtualMemory(
		HANDLE ProcessHandle,
		PVOID BaseAddress,
		PVOID Buffer,
		SIZE_T NumberOfBytesToRead,
		PSIZE_T NumberOfBytesRead
	);

	NTSYSCALLAPI NTSTATUS NTAPI ZwWriteVirtualMemory(
		HANDLE ProcessHandle,
		PVOID BaseAddress,
		PVOID Buffer,
		SIZE_T NumberOfBytesToWrite,
		PSIZE_T NumberOfBytesWritten
	);

	NTSYSCALLAPI NTSTATUS NTAPI ZwAllocateVirtualMemory(
		HANDLE ProcessHandle,
		PVOID* BaseAddress,
		ULONG_PTR ZeroBits,
		PSIZE_T RegionSize,
		ULONG AllocationType,
		ULONG Protect
	);

	NTSYSCALLAPI NTSTATUS NTAPI ZwFreeVirtualMemory(
		HANDLE ProcessHandle,
		PVOID* BaseAddress,
		PSIZE_T RegionSize,
		ULONG FreeType
	);
}
