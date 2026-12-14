#pragma once

#include <Windows.h>
#include <winternl.h>
#include <intrin.h>
#include <vector>
#include <string>
#include <string_view>
#include <thread>
#include <atomic>
#include <memory>
#include <chrono>
#include <algorithm>
#include <psapi.h>
#include <iostream>
#include <sstream>
#include <array>
#include <mutex>
#include <random>
#include <unordered_set>
#include <functional>
#include <Cheat/Config/Options.hpp>
#include <Framework/Utilities/Misc.hpp>
#include <Framework/Framework.hpp>
#include <Framework/Security/VMProtect/VMProtectSDK.h>

#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "ntdll.lib")

#ifndef NT_SUCCESS
#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
#endif

#ifndef InitializeObjectAttributes
#define InitializeObjectAttributes(p, n, a, r, s) { \
    (p)->Length = sizeof(OBJECT_ATTRIBUTES); \
    (p)->RootDirectory = r; \
    (p)->Attributes = a; \
    (p)->ObjectName = n; \
    (p)->SecurityDescriptor = s; \
    (p)->SecurityQualityOfService = NULL; \
}
#endif

inline std::atomic<bool> g_AntiCrackTriggered{ false };
inline std::atomic<bool> g_ConsoleInitialized{ false };
inline std::atomic<uint64_t> g_Watchdog1{ 0 };
inline std::atomic<uint64_t> g_Watchdog2{ 0 };

typedef NTSTATUS(NTAPI* NtQueryVirtualMemory_t)(HANDLE, PVOID, ULONG, PVOID, SIZE_T, PSIZE_T);
typedef NTSTATUS(NTAPI* NtOpenProcess_t)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES, PVOID);
typedef NTSTATUS(NTAPI* NtQuerySystemInformation_t)(ULONG, PVOID, ULONG, PULONG);
typedef NTSTATUS(NTAPI* NtQueryObject_t)(HANDLE, ULONG, PVOID, ULONG, PULONG);
typedef NTSTATUS(NTAPI* NtSetInformationThread_t)(HANDLE, ULONG, PVOID, ULONG);
typedef NTSTATUS(NTAPI* NtClose_t)(HANDLE);
typedef NTSTATUS(NTAPI* NtQueryInformationProcess_t)(HANDLE, PROCESSINFOCLASS, PVOID, ULONG, PULONG);
typedef NTSTATUS(NTAPI* NtCreateSection_t)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES, PLARGE_INTEGER, ULONG, ULONG, HANDLE);
typedef NTSTATUS(NTAPI* NtMapViewOfSection_t)(HANDLE, HANDLE, PVOID*, ULONG_PTR, SIZE_T, PLARGE_INTEGER, PSIZE_T, ULONG, ULONG, ULONG);
typedef NTSTATUS(NTAPI* NtUnmapViewOfSection_t)(HANDLE, PVOID);
typedef NTSTATUS(NTAPI* NtLockVirtualMemory_t)(HANDLE, PVOID, PSIZE_T, ULONG);
typedef NTSTATUS(NTAPI* RtlAcquirePrivilege_t)(PULONG, ULONG, ULONG, PVOID*);
typedef NTSTATUS(NTAPI* RtlReleasePrivilege_t)(PVOID);
typedef NTSTATUS(NTAPI* NtSetInformationProcess_t)(HANDLE, PROCESSINFOCLASS, PVOID, ULONG);
typedef VOID(NTAPI* RtlUserThreadStart_t)(PTHREAD_START_ROUTINE, PVOID);
typedef NTSTATUS(NTAPI* NtTerminateThread_t)(HANDLE, NTSTATUS);
typedef NTSTATUS(NTAPI* LdrRegisterDllNotification_t)(ULONG, PVOID, PVOID, PVOID*);

#define LDR_DLL_NOTIFICATION_REASON_LOADED 1

typedef struct _LDR_DLL_LOADED_NOTIFICATION_DATA {
    ULONG Flags;
    PCUNICODE_STRING FullDllName;
    PCUNICODE_STRING BaseDllName;
    PVOID DllBase;
    ULONG SizeOfImage;
} LDR_DLL_LOADED_NOTIFICATION_DATA, * PLDR_DLL_LOADED_NOTIFICATION_DATA;

typedef union _LDR_DLL_NOTIFICATION_DATA {
    LDR_DLL_LOADED_NOTIFICATION_DATA Loaded;
    ULONG Unloaded[1];
} LDR_DLL_NOTIFICATION_DATA, * PLDR_DLL_NOTIFICATION_DATA;

#define SEC_NO_CHANGE 0x00400000
#define ViewUnmap 2
#define SE_AUDIT_PRIVILEGE 0x21
#define ProcessQuotaLimits 1

typedef struct _LDR_DATA_TABLE_ENTRY_LOCAL {
    LIST_ENTRY InLoadOrderLinks;
    LIST_ENTRY InMemoryOrderLinks;
    LIST_ENTRY InInitializationOrderLinks;
    PVOID DllBase;
    PVOID EntryPoint;
    ULONG SizeOfImage;
    UNICODE_STRING FullDllName;
    UNICODE_STRING BaseDllName;
} LDR_DATA_TABLE_ENTRY_LOCAL, * PLDR_DATA_TABLE_ENTRY_LOCAL;

typedef struct _PEB_LDR_DATA_LOCAL {
    ULONG Length;
    BOOLEAN Initialized;
    HANDLE SsHandle;
    LIST_ENTRY InLoadOrderModuleList;
    LIST_ENTRY InMemoryOrderModuleList;
    LIST_ENTRY InInitializationOrderModuleList;
} PEB_LDR_DATA_LOCAL, * PPEB_LDR_DATA_LOCAL;

typedef struct _PEB_LOCAL {
    BOOLEAN InheritedAddressSpace;
    BOOLEAN ReadImageFileExecOptions;
    BOOLEAN BeingDebugged;
    union {
        BOOLEAN BitField;
        struct {
            BOOLEAN ImageUsesLargePages : 1;
            BOOLEAN IsProtectedProcess : 1;
            BOOLEAN IsImageDynamicallyRelocated : 1;
            BOOLEAN SkipPatchingLocals : 1;
            BOOLEAN IsPackagedProcess : 1;
            BOOLEAN IsAppContainer : 1;
            BOOLEAN IsProtectedProcessLight : 1;
            BOOLEAN IsLongPathAwareProcess : 1;
        };
    };
    HANDLE Mutant;
    PVOID ImageBaseAddress;
    PPEB_LDR_DATA_LOCAL Ldr;
} PEB_LOCAL, * PPEB_LOCAL;

typedef struct _SYSTEM_HANDLE_TABLE_ENTRY_INFO {
    USHORT UniqueProcessId;
    USHORT CreatorBackTraceIndex;
    UCHAR ObjectTypeIndex;
    UCHAR HandleAttributes;
    USHORT HandleValue;
    PVOID Object;
    ULONG GrantedAccess;
} SYSTEM_HANDLE_TABLE_ENTRY_INFO, * PSYSTEM_HANDLE_TABLE_ENTRY_INFO;

typedef struct _SYSTEM_HANDLE_INFORMATION {
    ULONG NumberOfHandles;
    SYSTEM_HANDLE_TABLE_ENTRY_INFO Handles[1];
} SYSTEM_HANDLE_INFORMATION, * PSYSTEM_HANDLE_INFORMATION;

typedef struct _OBJECT_TYPE_INFORMATION {
    UNICODE_STRING TypeName;
    ULONG TotalNumberOfObjects;
} OBJECT_TYPE_INFORMATION, * POBJECT_TYPE_INFORMATION;

namespace AntiCrack {

    class AntiTamper;
    inline AntiTamper* g_ProtectorInstance = nullptr;

    class SafeHandle {
        HANDLE handle_;
    public:
        explicit SafeHandle(HANDLE h = nullptr) : handle_(h) {}
        ~SafeHandle() { if (handle_ && handle_ != INVALID_HANDLE_VALUE) CloseHandle(handle_); }
        SafeHandle(const SafeHandle&) = delete;
        SafeHandle& operator=(const SafeHandle&) = delete;
        SafeHandle(SafeHandle&& other) noexcept : handle_(other.handle_) { other.handle_ = nullptr; }
        SafeHandle& operator=(SafeHandle&& other) noexcept {
            if (this != &other) {
                if (handle_) CloseHandle(handle_);
                handle_ = other.handle_;
                other.handle_ = nullptr;
            }
            return *this;
        }
        HANDLE get() const { return handle_; }
        HANDLE* ptr() { return &handle_; }
        explicit operator bool() const { return handle_ && handle_ != INVALID_HANDLE_VALUE; }
        HANDLE release() { HANDLE h = handle_; handle_ = nullptr; return h; }
    };

    template<size_t Size>
    class SecureBuffer {
        alignas(64) mutable unsigned char data_[Size];
    public:
        SecureBuffer() { SecureZeroMemory(data_, Size); }
        ~SecureBuffer() { SecureZeroMemory(data_, Size); }
        unsigned char* get() { return data_; }
        const unsigned char* get() const { return data_; }
        static constexpr size_t size() { return Size; }
        void zero() { SecureZeroMemory(data_, Size); }
    };

    class RandomDelay {
        std::mt19937 rng_;
        std::uniform_int_distribution<int> dist_;
    public:
        RandomDelay(int min_ms = 100, int max_ms = 500)
            : rng_(std::random_device{}()), dist_(min_ms, max_ms) {
        }
        void sleep() { std::this_thread::sleep_for(std::chrono::milliseconds(dist_(rng_))); }
        int next() { return dist_(rng_); }
    };

    class AntiTamper {
    public:
        enum class DetectionType {
            WindowTitle, WindowClass, DebuggerPresent, HardwareBreakpoint,
            Timing, MemoryIntegrity, RemoteHandle, HookedAPI, VirtualMachine, WatchdogViolation
        };
        using ViolationCallback = std::function<void(DetectionType, const std::string&)>;

    private:
        std::atomic<bool> running_{ false };
        std::atomic<bool> triggered_{ false };
        std::vector<std::thread> workers_;
        mutable std::mutex callback_mutex_;
        ViolationCallback callback_;
        RandomDelay delay_;
        uint64_t original_crc64_ = 0;

        static constexpr uint64_t crc64_table[256] = {
            0x0000000000000000, 0x7ad870c830358979, 0xf5b0e190606b12f2, 0x8f689158505e9b8b,
            0xc038e5739841b68f, 0xbae095bba8743ff6, 0x358804e3f82aa47d, 0x4f50742bc81f2d04,
            0xab28ecb46814fe75, 0xd1f09c7c5821770c, 0x5e980d24087fec87, 0x24407dec384a65fe,
            0x6b1009c7f05548fa, 0x11c8790fc060c183, 0x9ea0e857903e5a08, 0xe478989fa00bd371,
            0x7d08ff3b88be6f81, 0x07d08ff3b88be6f8, 0x88b81eabe8d57d73, 0xf2606e63d8e0f40a,
            0xbd301a4810ffd90e, 0xc7e86a8020ca5077, 0x4880fbd87094cbfc, 0x32588b1040a14285,
            0xd620138fe0aa91f4, 0xacf86347d09f188d, 0x2390f21f80c18306, 0x594882d7b0f40a7f,
            0x1618f6fc78eb277b, 0x6cc0863448deae02, 0xe3a8176c18803589, 0x997067a428b5bcf0,
            0xfa11fe77117cdf02, 0x80c98ebf2149567b, 0x0fa11fe77117cdf0, 0x75796f2f41224489,
            0x3a291b04893d698d, 0x40f16bccb908e0f4, 0xcf99fa94e9567b7f, 0xb5418a5cd963f206,
            0x513912c379682177, 0x2be1620b495da80e, 0xa489f35319033385, 0xde51839b2936bafc,
            0x9101f7b0e12997f8, 0xebd98778d11c1e81, 0x64b116208142850a, 0x1e6966e8b1770c73,
            0x8719014c99c2b083, 0xfdc17184a9f739fa, 0x72a9e0dcf9a9a271, 0x08719014c99c2b08,
            0x4721e43f0183060c, 0x3df994f731b68f75, 0xb29105af61e814fe, 0xc849756751dd9d87,
            0x2c31edf8f1d64ef6, 0x56e99d30c1e3c78f, 0xd9810c6891bd5c04, 0xa3597ca0a188d57d,
            0xec09088b6997f879, 0x96d1784359a27100, 0x19b9e91b09fcea8b, 0x636199d339c963f2,
            0xdf7adabd7a6e2d6f, 0xa5a2aa754a5ba416, 0x2aca3b2d1a053f9d, 0x50124be52a30b6e4,
            0x1f423fcee22f9be0, 0x659a4f06d21a1299, 0xeaf2de5e82448912, 0x902aae96b271006b,
            0x74523609127ad31a, 0x0e8a46c1224f5a63, 0x81e2d7997211c1e8, 0xfb3aa75142244891,
            0xb46ad37a8a3b6595, 0xceb2a3b2ba0eecec, 0x41da32eaea507767, 0x3b024222da65fe1e,
            0xa2722586f2d042ee, 0xd8aa554ec2e5cb97, 0x57c2c41692bb501c, 0x2d1ab4dea28ed965,
            0x624ac0f56a91f461, 0x1892b03d5aa47d18, 0x97fa21650afae693, 0xed2251ad3acf6fea,
            0x095ac9329ac4bc9b, 0x7382b9faaaf135e2, 0xfcea28a2faafae69, 0x8632586aca9a2710,
            0xc9622c4102850a14, 0xb3ba5c8932b0836d, 0x3cd2cdd162ee18e6, 0x460abd1952db919f,
            0x256b24ca6b12f26d, 0x5fb354025b277b14, 0xd0dbc55a0b79e09f, 0xaa03b5923b4c69e6,
            0xe553c1b9f35344e2, 0x9f8bb171c366cd9b, 0x10e3202993385610, 0x6a3b50e1a30ddf69,
            0x8e43c87e03060c18, 0xf49bb8b633338561, 0x7bf329ee636d1eea, 0x012b592653589793,
            0x4e7b2d0d9b47ba97, 0x34a35dc5ab7233ee, 0xbbcbcc9dfb2ca865, 0xc113bc55cb19211c,
            0x5863dbf1e3ac9dec, 0x22bbab39d3991495, 0xadd33a6183c78f1e, 0xd70b4aa9b3f20667,
            0x985b3e827bed2b63, 0xe2834e4a4bd8a21a, 0x6debdf121b863991, 0x1733afda2bb3b0e8,
            0xf34b37458bb86399, 0x8993478dbb8deae0, 0x06fbd6d5ebd3716b, 0x7c23a61ddbe6f812,
            0x3373d23613f9d516, 0x49aba2fe23cc5c6f, 0xc6c333a67392c7e4, 0xbc1b436e43a74e9d,
            0x95ac9329ac4bc9b5, 0xef74e3e19c7e40cc, 0x601c72b9cc20db47, 0x1ac40271fc15523e,
            0x5594765a340a7f3a, 0x2f4c0692043ff643, 0xa02497ca54616dc8, 0xdafce7026454e4b1,
            0x3e847f9dc45f37c0, 0x445c0f55f46abeb9, 0xcb349e0da4342532, 0xb1eceec59401ac4b,
            0xfebc9aee5c1e814f, 0x8464ea266c2b0836, 0x0b0c7b7e3c7593bd, 0x71d40bb60c401ac4,
            0xe8a46c1224f5a634, 0x927c1cda14c02f4d, 0x1d148d82449eb4c6, 0x67ccfd4a74ab3dbf,
            0x289c8961bcb410bb, 0x5244f9a98c8199c2, 0xdd2c68f1dcdf0249, 0xa7f41839ecea8b30,
            0x438c80a64ce15841, 0x3954f06e7cd4d138, 0xb63c61362c8a4ab3, 0xcce411fe1cbfc3ca,
            0x83b465d5d4a0eece, 0xf96c151de49567b7, 0x76048445b4cbfc3c, 0x0cdcf48d84fe7545,
            0x6fbd6d5ebd3716b7, 0x15651d968d029fce, 0x9a0d8ccedd5c0445, 0xe0d5fc06ed698d3c,
            0xaf85882d2576a038, 0xd55df8e515432941, 0x5a3569bd451db2ca, 0x20ed197575283bb3,
            0xc49581ead523e8c2, 0xbe4df122e51661bb, 0x3125607ab548fa30, 0x4bfd10b2857d7349,
            0x04ad64994d625e4d, 0x7e7514517d57d734, 0xf11d85092d094cbf, 0x8bc5f5c11d3cc5c6,
            0x12b5926535897936, 0x686de2ad05bcf04f, 0xe70573f555e26bc4, 0x9ddd033d65d7e2bd,
            0xd28d7716adc8cfb9, 0xa85507de9dfd46c0, 0x273d9686cda3dd4b, 0x5de5e64efd965432,
            0xb99d7ed15d9d8743, 0xc3450e196da80e3a, 0x4c2d9f413df695b1, 0x36f5ef890dc31cc8,
            0x79a59ba2c5dc31cc, 0x037deb6af5e9b8b5, 0x8c157a32a5b7233e, 0xf6cd0afa9582aa47,
            0x4ad64994d625e4da, 0x300e395ce6106da3, 0xbf66a804b64ef628, 0xc5bed8cc867b7f51,
            0x8aeeace74e645255, 0xf036dc2f7e51db2c, 0x7f5e4d772e0f40a7, 0x05863dbf1e3ac9de,
            0xe1fea520be311aaf, 0x9b26d5e88e0493d6, 0x144e44b0de5a085d, 0x6e963478ee6f8124,
            0x21c640532670ac20, 0x5b1e309b16452559, 0xd476a1c3461bbed2, 0xaeaed10b762e37ab,
            0x37deb6af5e9b8b5b, 0x4d06c6676eae0222, 0xc26e573f3ef099a9, 0xb8b627f70ec510d0,
            0xf7e653dcc6da3dd4, 0x8d3e2314f6efb4ad, 0x0256b24ca6b12f26, 0x788ec2849684a65f,
            0x9cf65a1b368f752e, 0xe62e2ad306bafc57, 0x6946bb8b56e467dc, 0x139ecb4366d1eea5,
            0x5ccebf68aecec3a1, 0x2616cfa09efb4ad8, 0xa97e5ef8cea5d153, 0xd3a62e30fe90582a,
            0xb0c7b7e3c7593bd8, 0xca1fc72bf76cb2a1, 0x45775673a732292a, 0x3faf26bb9707a053,
            0x70ff52905f188d57, 0x0a2722586f2d042e, 0x854fb3003f739fa5, 0xff97c3c80f4616dc,
            0x1bef5b57af4dc5ad, 0x61372b9f9f784cd4, 0xee5fbac7cf26d75f, 0x9487ca0fff135e26,
            0xdbd7be24370c7322, 0xa10fceec0739fa5b, 0x2e675fb4576761d0, 0x54bf2f7c6752e8a9,
            0xcdcf48d84fe75459, 0xb71738107fd2dd20, 0x387fa9482f8c46ab, 0x42a7d9801fb9cfd2,
            0x0df7adabd7a6e2d6, 0x772fdd63e7936baf, 0xf8474c3bb7cdf024, 0x829f3cf387f8795d,
            0x66e7a46c27f3aa2c, 0x1c3fd4a417c62355, 0x935745fc4798b8de, 0xe98f353477ad31a7,
            0xa6df411fbfb21ca3, 0xdc0731d78f8795da, 0x536fa08fdfd90e51, 0x29b7d047efec8728
        };

        uint64_t CalculateCRC64(PVOID module_base) {
            auto base = (uint8_t*)module_base;
            auto nt = GetNtHeader(base);
            auto section = IMAGE_FIRST_SECTION(nt);

            uint32_t check_size = 0;
            for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
                if (section[i].Characteristics & IMAGE_SCN_MEM_WRITE) {
                    check_size = section[i].VirtualAddress;
                    break;
                }
            }

            if (check_size == 0) check_size = nt->OptionalHeader.SizeOfImage;

            uint64_t result = 0;
            for (uint32_t i = 0; i < check_size; i++) {
                result = crc64_table[(uint8_t)result ^ base[i]] ^ (result >> 8);
            }
            return result;
        }

        uint64_t GetCRC64FromDisk(const std::wstring& module_path) {
            SafeHandle hFile(CreateFileW(module_path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr));
            if (!hFile) return 0;

            DWORD fileSize = GetFileSize(hFile.get(), nullptr);
            if (fileSize == 0 || fileSize == INVALID_FILE_SIZE) return 0;

            std::vector<uint8_t> buffer(fileSize);
            DWORD read;
            if (!ReadFile(hFile.get(), buffer.data(), fileSize, &read, nullptr)) return 0;

            auto base = buffer.data();
            auto nt = GetNtHeader(base);
            auto section = IMAGE_FIRST_SECTION(nt);

            uint32_t check_size = 0;
            for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
                if (section[i].Characteristics & IMAGE_SCN_MEM_WRITE) {
                    check_size = section[i].PointerToRawData;
                    break;
                }
            }

            if (check_size == 0) check_size = fileSize;

            uint64_t result = 0;
            for (uint32_t i = 0; i < check_size; i++) {
                result = crc64_table[(uint8_t)result ^ base[i]] ^ (result >> 8);
            }
            return result;
        }

        struct {
            NtQueryVirtualMemory_t NtQueryVirtualMemory = nullptr;
            NtOpenProcess_t NtOpenProcess = nullptr;
            NtQuerySystemInformation_t NtQuerySystemInformation = nullptr;
            NtQueryObject_t NtQueryObject = nullptr;
            NtSetInformationThread_t NtSetInformationThread = nullptr;
            NtClose_t NtClose = nullptr;
            NtQueryInformationProcess_t NtQueryInformationProcess = nullptr;
            NtCreateSection_t NtCreateSection = nullptr;
            NtMapViewOfSection_t NtMapViewOfSection = nullptr;
            NtUnmapViewOfSection_t NtUnmapViewOfSection = nullptr;
            NtLockVirtualMemory_t NtLockVirtualMemory = nullptr;
            RtlAcquirePrivilege_t RtlAcquirePrivilege = nullptr;
            RtlReleasePrivilege_t RtlReleasePrivilege = nullptr;
            NtSetInformationProcess_t NtSetInformationProcess = nullptr;
            RtlUserThreadStart_t RtlUserThreadStart = nullptr;
            NtTerminateThread_t NtTerminateThread = nullptr;
            LdrRegisterDllNotification_t LdrRegisterDllNotification = nullptr;
        } nt_;

        std::unordered_set<PVOID> rebirthed_modules_;

        struct PatternDB {
            std::vector<std::string> window_titles;
            std::vector<std::wstring> window_classes;
            std::vector<std::wstring> process_names;
            std::vector<std::string> service_names;
            std::vector<std::string> driver_names;
            std::vector<std::string> pipe_names;
        } patterns_;

        void KillProcess(DWORD pid) {
            if (pid == 0 || pid == GetCurrentProcessId()) return;
            SafeHandle hProcess(OpenProcess(PROCESS_TERMINATE, FALSE, pid));
            if (hProcess) TerminateProcess(hProcess.get(), 0);
        }

        void InitializeNTAPI() {
            HMODULE ntdll = GetModuleHandleW(XorStr(L"ntdll.dll"));
            if (!ntdll) return;
            nt_.NtQueryVirtualMemory = (NtQueryVirtualMemory_t)GetProcAddress(ntdll, XorStr("NtQueryVirtualMemory"));
            nt_.NtOpenProcess = (NtOpenProcess_t)GetProcAddress(ntdll, XorStr("NtOpenProcess"));
            nt_.NtQuerySystemInformation = (NtQuerySystemInformation_t)GetProcAddress(ntdll, XorStr("NtQuerySystemInformation"));
            nt_.NtQueryObject = (NtQueryObject_t)GetProcAddress(ntdll, XorStr("NtQueryObject"));
            nt_.NtSetInformationThread = (NtSetInformationThread_t)GetProcAddress(ntdll, XorStr("NtSetInformationThread"));
            nt_.NtClose = (NtClose_t)GetProcAddress(ntdll, XorStr("NtClose"));
            nt_.NtQueryInformationProcess = (NtQueryInformationProcess_t)GetProcAddress(ntdll, XorStr("NtQueryInformationProcess"));
            nt_.NtCreateSection = (NtCreateSection_t)GetProcAddress(ntdll, XorStr("NtCreateSection"));
            nt_.NtMapViewOfSection = (NtMapViewOfSection_t)GetProcAddress(ntdll, XorStr("NtMapViewOfSection"));
            nt_.NtUnmapViewOfSection = (NtUnmapViewOfSection_t)GetProcAddress(ntdll, XorStr("NtUnmapViewOfSection"));
            nt_.NtLockVirtualMemory = (NtLockVirtualMemory_t)GetProcAddress(ntdll, XorStr("NtLockVirtualMemory"));
            nt_.RtlAcquirePrivilege = (RtlAcquirePrivilege_t)GetProcAddress(ntdll, XorStr("RtlAcquirePrivilege"));
            nt_.RtlReleasePrivilege = (RtlReleasePrivilege_t)GetProcAddress(ntdll, XorStr("RtlReleasePrivilege"));
            nt_.NtSetInformationProcess = (NtSetInformationProcess_t)GetProcAddress(ntdll, XorStr("NtSetInformationProcess"));
            nt_.RtlUserThreadStart = (RtlUserThreadStart_t)GetProcAddress(ntdll, XorStr("RtlUserThreadStart"));
            nt_.NtTerminateThread = (NtTerminateThread_t)GetProcAddress(ntdll, XorStr("NtTerminateThread"));
            nt_.LdrRegisterDllNotification = (LdrRegisterDllNotification_t)GetProcAddress(ntdll, XorStr("LdrRegisterDllNotification"));
        }

        PIMAGE_NT_HEADERS GetNtHeader(PVOID base) {
            return (PIMAGE_NT_HEADERS)((uint8_t*)base + ((PIMAGE_DOS_HEADER)base)->e_lfanew);
        }

        template<typename T>
        T GetPtr(PVOID base, size_t offset) {
            return (T)((uint8_t*)base + offset);
        }

        size_t GetOffset(PVOID base, PVOID ptr) {
            return (size_t)((uint8_t*)ptr - (uint8_t*)base);
        }

        void RebirthModule(PVOID module_base) {
            if (rebirthed_modules_.count(module_base)) return;

            wchar_t path[MAX_PATH];
            if (!GetModuleFileNameW((HMODULE)module_base, path, MAX_PATH)) return;

            SafeHandle hFile(CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL));
            if (!hFile) return;

            DWORD fileSize = GetFileSize(hFile.get(), NULL);
            std::vector<uint8_t> fileBuffer(fileSize);
            DWORD read;
            ReadFile(hFile.get(), fileBuffer.data(), fileSize, &read, NULL);

            PIMAGE_NT_HEADERS nt = GetNtHeader(fileBuffer.data());

            HANDLE hSection = NULL;
            LARGE_INTEGER sectionSize;
            sectionSize.QuadPart = nt->OptionalHeader.SizeOfImage;

            if (!NT_SUCCESS(nt_.NtCreateSection(&hSection, SECTION_ALL_ACCESS, NULL, &sectionSize, PAGE_EXECUTE_READWRITE, SEC_COMMIT, NULL)))
                return;

            PVOID viewBase = NULL;
            SIZE_T viewSize = 0;
            if (!NT_SUCCESS(nt_.NtMapViewOfSection(hSection, GetCurrentProcess(), &viewBase, 0, 0, NULL, &viewSize, ViewUnmap, 0, PAGE_READWRITE))) {
                CloseHandle(hSection);
                return;
            }

            memcpy(viewBase, fileBuffer.data(), nt->OptionalHeader.SizeOfHeaders);
            PIMAGE_SECTION_HEADER sections = IMAGE_FIRST_SECTION(nt);
            for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
                memcpy(GetPtr<PVOID>(viewBase, sections[i].VirtualAddress),
                    GetPtr<PVOID>(fileBuffer.data(), sections[i].PointerToRawData),
                    sections[i].SizeOfRawData);
            }

            size_t delta = GetOffset((PVOID)nt->OptionalHeader.ImageBase, module_base);
            if (delta != 0) {
                auto relocDir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
                if (relocDir.Size > 0) {
                    auto reloc = GetPtr<PIMAGE_BASE_RELOCATION>(viewBase, relocDir.VirtualAddress);
                    while (reloc->VirtualAddress != 0) {
                        int count = (reloc->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
                        WORD* list = (WORD*)(reloc + 1);
                        for (int i = 0; i < count; i++) {
                            if (list[i] >> 12 == IMAGE_REL_BASED_DIR64) {
                                *(uint64_t*)GetPtr<PVOID>(viewBase, reloc->VirtualAddress + (list[i] & 0xFFF)) += delta;
                            }
                        }
                        reloc = (PIMAGE_BASE_RELOCATION)((uint8_t*)reloc + reloc->SizeOfBlock);
                    }
                }
            }

            nt_.NtUnmapViewOfSection(GetCurrentProcess(), viewBase);
            rebirthed_modules_.insert(module_base);
            CloseHandle(hSection);
        }

        void RebirthModules() {
            // Compatibilidade VMProtect: Se o executável estiver protegido pelo VMProtect,
            // evitamos o re-mapeamento das DLLs de sistema, pois o VMP pode ter seus próprios hooks
            // e proteções aplicadas a essas DLLs que seriam removidos pelo Rebirth.
            if (VMProtectIsProtected()) {
                return;
            }

            RebirthModule(GetModuleHandleW(XorStr(L"ntdll.dll")));
            RebirthModule(GetModuleHandleW(XorStr(L"kernel32.dll")));
            RebirthModule(GetModuleHandleW(XorStr(L"kernelbase.dll")));
            RebirthModule(GetModuleHandleW(XorStr(L"user32.dll")));
        }

        void InitializePatterns() {
            patterns_.window_titles = {
                XorStr("cheat engine"), XorStr("ida pro"), XorStr("ida freeware"), XorStr("httpdebugger"), XorStr("scylla"), XorStr("http debugger"),
                XorStr("x64dbg"), XorStr("x32dbg"), XorStr("noclass.net"), XorStr("reclass.net"), XorStr("wireshark"),
                XorStr("system informer"), XorStr("process hacker"), XorStr("ghidra"), XorStr("binary ninja"), XorStr("hyperdbg"),
                XorStr("process explorer"), XorStr("extreme dumper"), XorStr("windbg"), XorStr("ksdumper"), XorStr("import reconstructor"),
                XorStr("ollydbg"), XorStr("radare2"), XorStr("immunity debugger"), XorStr("dnspy"), XorStr("ilspy"), XorStr("ida: quick start"), XorStr("IDA")
            };

            patterns_.window_classes = {
                XorStr(L"WindowsForms10.Window.8.app"), XorStr(L"TForm1"), XorStr(L"TMainForm"), XorStr(L"IDADOCK"), XorStr(L"IDAView"),
                XorStr(L"WinDbgFrameClass"), XorStr(L"OLLYDBG"), XorStr(L"TCheatEngine"), XorStr(L"TMemoryBrowser"), XorStr(L"THexView"),
                XorStr(L"TDisassembler"), XorStr(L"ScyllaMainWindow"), XorStr(L"HttpDebugger"), XorStr(L"Chrome_WidgetWin"),
                XorStr(L"SunAwtFrame"), XorStr(L"SWT_Window"), XorStr(L"wxWindow"), XorStr(L"gdkWindow")
            };

            patterns_.process_names = {
                XorStr(L"cheatengine"), XorStr(L"cheatengine64"), XorStr(L"cheat engine"), XorStr(L"ida"), XorStr(L"ida64"), XorStr(L"idaq"), XorStr(L"idaq64"),
                XorStr(L"httpdebugger"), XorStr(L"http debugger"), XorStr(L"httpdebuggerui"), XorStr(L"httpdebuggerux"), XorStr(L"scylla"),
                XorStr(L"scylla_x64"), XorStr(L"scylla_x86"), XorStr(L"x64dbg"), XorStr(L"x32dbg"), XorStr(L"debugger"), XorStr(L"fiddler"), XorStr(L"fiddler2"),
                XorStr(L"fiddler4"), XorStr(L"wireshark"), XorStr(L"dumpcap"), XorStr(L"system informer"), XorStr(L"processhacker"), XorStr(L"processhacker2"),
                XorStr(L"systeminformer"), XorStr(L"ghidra"), XorStr(L"ghidraRun"), XorStr(L"support.ghidra"), XorStr(L"binaryninja"), XorStr(L"binary ninja"),
                XorStr(L"hyperdbg"), XorStr(L"hyperdbg-cli"), XorStr(L"procexp"), XorStr(L"procexp64"), XorStr(L"procexp32"), XorStr(L"process explorer"),
                XorStr(L"extremedumper"), XorStr(L"extreme dumper"), XorStr(L"ksdumper"), XorStr(L"ksdumper64"), XorStr(L"petools"), XorStr(L"pe tools"),
                XorStr(L"windbg"), XorStr(L"windbgx"), XorStr(L"dbgview"), XorStr(L"ollydbg"), XorStr(L"ollyice"), XorStr(L"immunitydebugger"),
                XorStr(L"immunity debugger"), XorStr(L"radare2"), XorStr(L"radare"), XorStr(L"cutter"), XorStr(L"hopper"), XorStr(L"hopper-disassembler"),
                XorStr(L"gdb"), XorStr(L"gdbserver"), XorStr(L"angr-management"), XorStr(L"recon"), XorStr(L"dnspy"), XorStr(L"dnspy-x86"), XorStr(L"ilspy"),
                XorStr(L"de4dot"), XorStr(L"de4dot-x64"), XorStr(L"simpleassembly"), XorStr(L"justdecompile"), XorStr(L"reflector"), XorStr(L"dotpeek"),
                XorStr(L"dotpeek64"), XorStr(L"importreconstructor"), XorStr(L"import reconstructor"), XorStr(L"stud_pe"), XorStr(L"pe-bear"),
                XorStr(L"pebear"), XorStr(L"detectiteasy"), XorStr(L"die"), XorStr(L"exeinfope"), XorStr(L"pestudio"), XorStr(L"pestudio64"), XorStr(L"api monitor"),
                XorStr(L"apimonitor"), XorStr(L"apimonitor-x64"), XorStr(L"process monitor"), XorStr(L"procmon"), XorStr(L"procmon64"), XorStr(L"autoruns"),
                XorStr(L"autoruns64"), XorStr(L"tcpview"), XorStr(L"tcpview64"), XorStr(L"noclass.net"), XorStr(L"noclass"), XorStr(L"reclass.net"),
                XorStr(L"reclass"), XorStr(L"reclass64"), XorStr(L"debugview"), XorStr(L"debugview64"), XorStr(L"vmmap"), XorStr(L"vmmap64"), XorStr(L"rammap"),
                XorStr(L"rammap64"), XorStr(L"handle"), XorStr(L"handle64"), XorStr(L"listdlls"), XorStr(L"listdlls64")
            };

            patterns_.service_names = {
                XorStr("HTTPDebugger"), XorStr("Fiddler"), XorStr("Wireshark"), XorStr("Npcap"), XorStr("WinPcap"),
                XorStr("npf"), XorStr("HttpDebuggerPro"), XorStr("ProcessHacker"), XorStr("KProcessHacker3"),
                XorStr("KProcessHacker2"), XorStr("PROCEXP"), XorStr("PROCEXP152"), XorStr("TcpipPcap")
            };

            patterns_.driver_names = {
                XorStr("\\\\.\\DBK64"), XorStr("\\\\.\\CEDriver"), XorStr("\\\\.\\ScyllaHide"), XorStr("\\\\.\\TitanHide"),
                XorStr("\\\\.\\X64Dbg"), XorStr("\\\\.\\KProcessHacker"), XorStr("\\\\.\\CheatEngine"),
                XorStr("\\\\.\\PROCEXP152"), XorStr("\\\\.\\EXTREMEDUMPER"), XorStr("\\\\.\\KsDumper")
            };

            patterns_.pipe_names = {
                XorStr("\\\\.\\pipe\\cheatengine"), XorStr("\\\\.\\pipe\\x64dbg"), XorStr("\\\\.\\pipe\\x32dbg"),
                XorStr("\\\\.\\pipe\\reclass.net"), XorStr("\\\\.\\pipe\\httpdebugger")
            };
        }

        void ReportViolation(DetectionType type, const std::string& details) {
            if (triggered_.exchange(true)) return;
            g_AntiCrackTriggered.store(true);
            std::lock_guard<std::mutex> lock(callback_mutex_);
            if (callback_) {
                try { callback_(type, details); }
                catch (...) {}
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            auto crash = [](int code) {
                auto p = (uint64_t*)nullptr;
                *p = 0xDEADC0DE;
                ExitProcess(code);
                };
            crash(0xDEAD);
        }

        std::string WideToNarrow(const std::wstring& wstr) {
            if (wstr.empty()) return {};
            int size = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
            std::string result(size - 1, 0);
            WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, &result[0], size, nullptr, nullptr);
            return result;
        }

        bool IsWordBoundary(char c) {
            return !std::isalnum(static_cast<unsigned char>(c)) && c != '_';
        }

        bool MatchesPattern(std::string_view haystack, std::string_view needle) {
            if (needle.empty() || needle.size() > haystack.size()) return false;

            auto it = std::search(haystack.begin(), haystack.end(), needle.begin(), needle.end(),
                [](char ch1, char ch2) { return std::tolower(ch1) == std::tolower(ch2); });

            while (it != haystack.end()) {
                size_t pos = std::distance(haystack.begin(), it);
                bool start_ok = (pos == 0) || IsWordBoundary(haystack[pos - 1]);
                bool end_ok = (pos + needle.length() == haystack.length()) || IsWordBoundary(haystack[pos + needle.length()]);

                if (start_ok && end_ok) return true;

                it = std::search(it + 1, haystack.end(), needle.begin(), needle.end(),
                    [](char ch1, char ch2) { return std::tolower(ch1) == std::tolower(ch2); });
            }
            return false;
        }

        std::wstring GetProcessName(DWORD pid) {
            SafeHandle hProcess(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
            if (!hProcess) return {};
            wchar_t name[MAX_PATH] = {};
            DWORD size = MAX_PATH;
            if (QueryFullProcessImageNameW(hProcess.get(), 0, name, &size)) {
                std::wstring full(name);
                size_t pos = full.find_last_of(XorStr(L"\\/"));
                return (pos != std::wstring::npos) ? full.substr(pos + 1) : full;
            }
            return {};
        }

    public:
        explicit AntiTamper(ViolationCallback cb = nullptr) : callback_(std::move(cb)) {
            InitializeNTAPI();
            InitializePatterns();
        }

        ~AntiTamper() { Stop(); }

        void WindowScanner() {
            while (running_) {
                g_Watchdog1++;
                EnumWindows([](HWND hwnd, LPARAM param) -> BOOL {
                    auto* self = reinterpret_cast<AntiTamper*>(param);
                    if (!IsWindowVisible(hwnd)) return TRUE;
                    DWORD pid = 0;
                    GetWindowThreadProcessId(hwnd, &pid);
                    int len = GetWindowTextLengthW(hwnd);
                    if (len > 0 && len < 512) {
                        std::wstring title(len + 1, L'\0');
                        GetWindowTextW(hwnd, &title[0], len + 1);
                        std::string narrow = self->WideToNarrow(title);
                        std::transform(narrow.begin(), narrow.end(), narrow.begin(), ::tolower);
                        for (const auto& bad : self->patterns_.window_titles) {
                            if (self->MatchesPattern(narrow, bad)) {
                                self->KillProcess(pid);
                                self->ReportViolation(DetectionType::WindowTitle, XorStr("Title: ") + narrow);
                                return FALSE;
                            }
                        }
                    }
                    wchar_t className[256] = {};
                    if (GetClassNameW(hwnd, className, 256)) {
                        for (const auto& bad : self->patterns_.window_classes) {
                            if (_wcsicmp(className, bad.c_str()) == 0) {
                                self->KillProcess(pid);
                                self->ReportViolation(DetectionType::WindowClass, self->WideToNarrow(className));
                                return FALSE;
                            }
                        }
                    }
                    if (pid != GetCurrentProcessId()) {
                        std::wstring procName = self->GetProcessName(pid);
                        std::transform(procName.begin(), procName.end(), procName.begin(), ::towlower);
                        for (const auto& bad : self->patterns_.process_names) {
                            if (procName == bad) {
                                self->KillProcess(pid);
                                self->ReportViolation(DetectionType::WindowClass, self->WideToNarrow(procName));
                                return FALSE;
                            }
                        }
                    }
                    return TRUE;
                    }, reinterpret_cast<LPARAM>(this));

                delay_.sleep();
            }
        }

        void DebuggerDetector() {
            if (nt_.NtSetInformationThread) nt_.NtSetInformationThread(GetCurrentThread(), 0x11, nullptr, 0);
            LARGE_INTEGER freq, start, end;
            QueryPerformanceFrequency(&freq);
            while (running_) {
                g_Watchdog2++;
#ifdef _WIN64
                auto peb = (BYTE*)__readgsqword(0x60);
#else
                auto peb = (BYTE*)__readfsdword(0x30);
#endif
                bool peb_debugged = *(peb + 0x2) != 0;
                bool global_flag = *(DWORD*)(peb + 0xBC) & 0x70;
                auto heap = *(HANDLE*)(peb + 0x30);
                bool heap_flag = false;
                if (heap) {
#ifdef _WIN64
                    heap_flag = *(DWORD*)((BYTE*)heap + 0x70) & 0x2 || *(DWORD*)((BYTE*)heap + 0x74) & 0x2;
#else
                    heap_flag = *(DWORD*)((BYTE*)heap + 0x40) & 0x2 || *(DWORD*)((BYTE*)heap + 0x44) & 0x2;
#endif
                }

                DWORD debugFlags = 1;
                if (nt_.NtQueryInformationProcess) nt_.NtQueryInformationProcess(GetCurrentProcess(), (PROCESSINFOCLASS)0x1f, &debugFlags, sizeof(debugFlags), NULL);

                DWORD_PTR debugPort = 0;
                if (nt_.NtQueryInformationProcess) nt_.NtQueryInformationProcess(GetCurrentProcess(), (PROCESSINFOCLASS)7, &debugPort, sizeof(debugPort), NULL);

                HANDLE debugObject = NULL;
                if (nt_.NtQueryInformationProcess) nt_.NtQueryInformationProcess(GetCurrentProcess(), (PROCESSINFOCLASS)0x1e, &debugObject, sizeof(debugObject), NULL);

                CONTEXT ctx = {};
                ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;

                bool hw_bp = false;
                if (GetThreadContext(GetCurrentThread(), &ctx)) hw_bp = ctx.Dr0 || ctx.Dr1 || ctx.Dr2 || ctx.Dr3;
                QueryPerformanceCounter(&start);
                volatile int dummy = 0;
                for (int i = 0; i < 1000; ++i) dummy++;
                QueryPerformanceCounter(&end);
                auto elapsed = (end.QuadPart - start.QuadPart) * 1000000 / freq.QuadPart;
                BOOL remote = FALSE;
                CheckRemoteDebuggerPresent(GetCurrentProcess(), &remote);

                int min_score = 2;
#ifdef OS_WIN11
                min_score = 3;
#endif
                // Compatibilidade VMProtect: Se o VMP estiver ativo, relaxamos o score.
                // As proteções do VMP (Debugger User/Kernel) podem influenciar flags do PEB.
                if (VMProtectIsProtected()) {
                    min_score += 1;
                }

                int score = peb_debugged + global_flag + heap_flag + hw_bp + (elapsed > 200000) + remote + (debugFlags == 0) + (debugPort != 0) + (debugObject != NULL);

                if (score >= min_score) {
                    ReportViolation(DetectionType::DebuggerPresent, XorStr("Score: ") + std::to_string(score));
                }
                delay_.sleep();
            }
        }

        void IntegrityChecker() {
            auto ntdll = GetModuleHandleW(XorStr(L"ntdll.dll"));
            auto kernel32 = GetModuleHandleW(XorStr(L"kernel32.dll"));
            if (!ntdll || !kernel32) return;

            std::this_thread::sleep_for(std::chrono::seconds(1));

            uint64_t initial_ntdll_crc = CalculateCRC64(ntdll);
            uint64_t initial_k32_crc = CalculateCRC64(kernel32);

            const char* api_names[] = {
                XorStr("NtOpenProcess"), XorStr("NtReadVirtualMemory"), XorStr("NtWriteVirtualMemory"),
                XorStr("NtProtectVirtualMemory"), XorStr("NtQueryVirtualMemory"), XorStr("NtClose"),
                XorStr("NtSetContextThread"), XorStr("NtGetContextThread")
            };

            while (running_) {
                if (original_crc64_ != 0 && CalculateCRC64(GetModuleHandleA(nullptr)) != original_crc64_) {
                    ReportViolation(DetectionType::MemoryIntegrity, XorStr("Self-Patch Detected (CRC64)"));
                }

                if (initial_ntdll_crc != 0 && CalculateCRC64(ntdll) != initial_ntdll_crc) {
                    ReportViolation(DetectionType::MemoryIntegrity, XorStr("ntdll.dll Integrity Compromised"));
                }

                if (initial_k32_crc != 0 && CalculateCRC64(kernel32) != initial_k32_crc) {
                    ReportViolation(DetectionType::MemoryIntegrity, XorStr("kernel32.dll Integrity Compromised"));
                }

                for (const auto* name : api_names) {
                    auto* func = (BYTE*)GetProcAddress(ntdll, name);
                    if (!func) continue;

                    bool hooked = (func[0] == 0xE9) ||
                        (func[0] == 0xFF && func[1] == 0x25) ||
                        (func[0] == 0x48 && func[1] == 0xB8) ||
                        (func[0] == 0xCC);

                    if (hooked) ReportViolation(DetectionType::HookedAPI, name);
                }
                delay_.sleep();
            }
        }

        void MemoryGuard() {
            auto* sentinel = VirtualAlloc(nullptr, 0x1000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            if (!sentinel) return;
            *(DWORD64*)sentinel = 0xDEADBEEFCAFEBABE;
            DWORD old;
            if (!VirtualProtect(sentinel, 0x1000, PAGE_GUARD | PAGE_READWRITE, &old)) {
                VirtualFree(sentinel, 0, MEM_RELEASE);
                return;
            }
            while (running_) {
                MEMORY_BASIC_INFORMATION mbi = {};
                if (VirtualQuery(sentinel, &mbi, sizeof(mbi)) && !(mbi.Protect & PAGE_GUARD)) {
                    DWORD dummy;
                    if (!VirtualProtect(sentinel, 0x1000, PAGE_GUARD | PAGE_READWRITE, &dummy)) {
                        ReportViolation(DetectionType::MemoryIntegrity, XorStr("Sentinel Triggered"));
                        break;
                    }
                }
                delay_.sleep();
            }
            VirtualProtect(sentinel, 0x1000, PAGE_READWRITE, &old);
            VirtualFree(sentinel, 0, MEM_RELEASE);
        }

        void AntiAttach() {
            auto ntdll = GetModuleHandleW(XorStr(L"ntdll.dll"));
            if (!ntdll) return;
            auto* dbg_break = GetProcAddress(ntdll, XorStr("DbgBreakPoint"));
            auto* dbg_remote = GetProcAddress(ntdll, XorStr("DbgUiRemoteBreakin"));
            const BYTE ret = 0xC3;
            while (running_) {
                DWORD old;
                if (dbg_break) {
                    VirtualProtect(dbg_break, 1, PAGE_EXECUTE_READWRITE, &old);
                    if (*(volatile BYTE*)dbg_break != ret) *(volatile BYTE*)dbg_break = ret;
                    VirtualProtect(dbg_break, 1, old, &old);
                }
                if (dbg_remote) {
                    VirtualProtect(dbg_remote, 1, PAGE_EXECUTE_READWRITE, &old);
                    if (*(volatile BYTE*)dbg_remote != ret) *(volatile BYTE*)dbg_remote = ret;
                    VirtualProtect(dbg_remote, 1, old, &old);
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }
        }

        void ServiceManager() {
            while (running_) {
                SC_HANDLE sc = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
                if (sc) {
                    for (const auto& name : patterns_.service_names) {
                        SC_HANDLE svc = OpenServiceA(sc, name.c_str(), SERVICE_STOP | SERVICE_QUERY_STATUS);
                        if (svc) {
                            SERVICE_STATUS status = {};
                            ControlService(svc, SERVICE_CONTROL_STOP, &status);
                            CloseServiceHandle(svc);
                        }
                    }
                    CloseServiceHandle(sc);
                }
                std::this_thread::sleep_for(std::chrono::seconds(2));
            }
        }

        void MemoryScanner() {
            MEMORY_BASIC_INFORMATION mbi = {};
            uint8_t* address = nullptr;

            while (running_) {
                address = nullptr;
                while (VirtualQuery(address, &mbi, sizeof(mbi))) {
                    if (mbi.State == MEM_COMMIT && mbi.Protect == PAGE_EXECUTE_READWRITE) {

                        bool is_vmp_rwx = false;
                        if (VMProtectIsProtected()) {
                            is_vmp_rwx = true;
                        }

                        if (!is_vmp_rwx) {
                            char path[MAX_PATH];
                            // Relaxamos a detecção para evitar falsos positivos em regiões pequenas (stubs legítimos)
                            // e garantimos que seja memória privada (comumente usada para injeção)
                            if (mbi.Type == MEM_PRIVATE && mbi.RegionSize > 0x1000) {
                                if (GetMappedFileNameA(GetCurrentProcess(), mbi.BaseAddress, path, MAX_PATH) == 0) {
                                    ReportViolation(DetectionType::MemoryIntegrity, XorStr("Região RWX Suspeita Detectada (Código Injetado)"));
                                    break;
                                }
                            }
                        }
                    }

                    if (mbi.State == MEM_COMMIT && mbi.Type == MEM_PRIVATE) {
                        if (mbi.Protect == PAGE_EXECUTE || mbi.Protect == PAGE_EXECUTE_READ || mbi.Protect == PAGE_EXECUTE_WRITECOPY) {

                            bool is_vmp_region = false;
                            if (VMProtectIsProtected()) {
                                is_vmp_region = true;
                            }

                            // Ignoramos regiões pequenas (stubs de compilador, hooks legítimos, etc) para reduzir falsos positivos
                            if (!is_vmp_region && mbi.RegionSize > 0x1000) {
                                ReportViolation(DetectionType::MemoryIntegrity, XorStr("Código Executável em Memória Privada Detectado"));
                                break;
                            }
                        }
                    }

                    address += mbi.RegionSize;
                    if (address >= (uint8_t*)0x7FFFFFFFFFFF) break;
                }
                std::this_thread::sleep_for(std::chrono::seconds(5));
            }
        }

        void DriverScanner() {
            while (running_) {
                for (const auto& name : patterns_.driver_names) {
                    SafeHandle hDriver(CreateFileA(name.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
                    if (hDriver) {
                        ReportViolation(DetectionType::VirtualMachine, XorStr("Driver: ") + name);
                        break;
                    }
                }
                std::this_thread::sleep_for(std::chrono::seconds(3));
            }
        }

        void PipeScanner() {
            while (running_) {
                for (const auto& name : patterns_.pipe_names) {
                    SafeHandle hPipe(CreateFileA(name.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr));
                    if (hPipe) {
                        ReportViolation(DetectionType::RemoteHandle, XorStr("Pipe: ") + name);
                        break;
                    }
                }
                std::this_thread::sleep_for(std::chrono::seconds(3));
            }
        }

        void VMCheck() {
        }

        void ApplyMitigations() {
            // Compatibilidade VMProtect: Se o VMP estiver ativo, relaxamos algumas políticas 
            // que podem interferir com o carregamento de DLLs internas ou a virtualização.
            bool is_vmp = VMProtectIsProtected();

            PROCESS_MITIGATION_DEP_POLICY depPolicy = { 0 };
            depPolicy.Enable = 1;
            depPolicy.Permanent = 1;
            SetProcessMitigationPolicy(ProcessDEPPolicy, &depPolicy, sizeof(depPolicy));

            PROCESS_MITIGATION_ASLR_POLICY aslrPolicy = { 0 };
            aslrPolicy.EnableBottomUpRandomization = 1;
            SetProcessMitigationPolicy(ProcessASLRPolicy, &aslrPolicy, sizeof(aslrPolicy));

            PROCESS_MITIGATION_STRICT_HANDLE_CHECK_POLICY handlePolicy = { 0 };
            handlePolicy.RaiseExceptionOnInvalidHandleReference = 1;
            handlePolicy.HandleExceptionsPermanentlyEnabled = 1;
            SetProcessMitigationPolicy(ProcessStrictHandleCheckPolicy, &handlePolicy, sizeof(handlePolicy));

            // Desativamos algumas mitigações se VMP estiver ativo por segurança
            if (!is_vmp) {
                PROCESS_MITIGATION_IMAGE_LOAD_POLICY imagePolicy = { 0 };
                imagePolicy.NoRemoteImages = 1;
                imagePolicy.PreferSystem32Images = 1;
                SetProcessMitigationPolicy(ProcessImageLoadPolicy, &imagePolicy, sizeof(imagePolicy));

                PROCESS_MITIGATION_EXTENSION_POINT_DISABLE_POLICY extensionPolicy = { 0 };
                extensionPolicy.DisableExtensionPoints = 1;
                SetProcessMitigationPolicy(ProcessExtensionPointDisablePolicy, &extensionPolicy, sizeof(extensionPolicy));
            }

            PROCESS_MITIGATION_CONTROL_FLOW_GUARD_POLICY cfgPolicy = { 0 };
            cfgPolicy.EnableControlFlowGuard = 1;
            SetProcessMitigationPolicy(ProcessControlFlowGuardPolicy, &cfgPolicy, sizeof(cfgPolicy));
        }

        void Watchdog() {
            uint64_t last1 = 0, last2 = 0;
            while (running_) {
                std::this_thread::sleep_for(std::chrono::seconds(3));
                if (g_Watchdog1 == last1 || g_Watchdog2 == last2) ReportViolation(DetectionType::WatchdogViolation, XorStr("Protective thread frozen"));
                last1 = g_Watchdog1.load();
                last2 = g_Watchdog2.load();
            }
        }

        static VOID NTAPI ThreadCallback(PTHREAD_START_ROUTINE StartRoutine, PVOID StartContext) {
            if (g_ProtectorInstance) {
                if (g_ProtectorInstance->nt_.NtSetInformationThread) {
                    g_ProtectorInstance->nt_.NtSetInformationThread(GetCurrentThread(), 0x11, nullptr, 0);
                }

                MEMORY_BASIC_INFORMATION mbi = {};
                if (VirtualQuery((PVOID)StartRoutine, &mbi, sizeof(mbi))) {
                    if (mbi.Type != MEM_IMAGE || mbi.Protect == PAGE_EXECUTE_READWRITE) {
                        g_ProtectorInstance->ReportViolation(DetectionType::WatchdogViolation, XorStr("Thread suspeita bloqueada (Endereço fora de módulo)"));
                        return;
                    }
                }

                static PVOID pLoadLibraryW = GetProcAddress(GetModuleHandleW(XorStr(L"kernel32.dll")), XorStr("LoadLibraryW"));
                static PVOID pLoadLibraryA = GetProcAddress(GetModuleHandleW(XorStr(L"kernel32.dll")), XorStr("LoadLibraryA"));

                if (StartRoutine == (PTHREAD_START_ROUTINE)pLoadLibraryW || StartRoutine == (PTHREAD_START_ROUTINE)pLoadLibraryA) {
                    g_ProtectorInstance->ReportViolation(DetectionType::WatchdogViolation, XorStr("Tentativa de injeção via LoadLibrary detectada"));
                    return;
                }
            }

            StartRoutine(StartContext);

            if (g_ProtectorInstance && g_ProtectorInstance->nt_.NtTerminateThread) {
                g_ProtectorInstance->nt_.NtTerminateThread(GetCurrentThread(), 0);
            }
        }

        void HookThreadStart() {
            // Compatibilidade VMProtect: Se o VMP estiver ativo, não fazemos o hook de RtlUserThreadStart
            // para evitar interferir com as threads internas de proteção do VMP.
            if (VMProtectIsProtected()) {
                return;
            }

            PVOID pRtlUserThreadStart = (PVOID)nt_.RtlUserThreadStart;
            if (!pRtlUserThreadStart) return;

            DWORD oldProtect;
            if (VirtualProtect(pRtlUserThreadStart, 14, PAGE_EXECUTE_READWRITE, &oldProtect)) {
                // JMP [RIP+0] -> Absolute 64-bit jump
                uint8_t jmp_code[] = {
                    0xFF, 0x25, 0x00, 0x00, 0x00, 0x00, // jmp qword ptr [rip+0]
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 // [64-bit address]
                };
                *(PVOID*)(&jmp_code[6]) = (PVOID)ThreadCallback;

                memcpy(pRtlUserThreadStart, jmp_code, sizeof(jmp_code));
                VirtualProtect(pRtlUserThreadStart, 14, oldProtect, &oldProtect);
            }
        }

        static LONG CALLBACK VectoredExceptionHandler(PEXCEPTION_POINTERS ExceptionInfo) {
            if (!g_ProtectorInstance) return EXCEPTION_CONTINUE_SEARCH;

            auto* ctx = ExceptionInfo->ContextRecord;
            auto code = ExceptionInfo->ExceptionRecord->ExceptionCode;

            if (code == STATUS_SINGLE_STEP || code == STATUS_BREAKPOINT || code == STATUS_GUARD_PAGE_VIOLATION) {

                if ((ctx->Dr7 & 0x1) || (ctx->Dr7 & 0x4) || (ctx->Dr7 & 0x10) || (ctx->Dr7 & 0x40)) {
                    if (ctx->Dr0 || ctx->Dr1 || ctx->Dr2 || ctx->Dr3) {
                        g_ProtectorInstance->ReportViolation(DetectionType::HardwareBreakpoint, XorStr("Hardware Breakpoint Detectado via VEH (Ativo)"));
                        return EXCEPTION_CONTINUE_EXECUTION;
                    }
                }

                if (code == STATUS_BREAKPOINT) {
                    g_ProtectorInstance->ReportViolation(DetectionType::DebuggerPresent, XorStr("Software Breakpoint (STATUS_BREAKPOINT) Detectado"));
                    return EXCEPTION_CONTINUE_EXECUTION;
                }

                if (code == STATUS_SINGLE_STEP) {
                    g_ProtectorInstance->ReportViolation(DetectionType::DebuggerPresent, XorStr("Single Stepping Detectado via VEH"));
                    return EXCEPTION_CONTINUE_EXECUTION;
                }

                if (code == STATUS_GUARD_PAGE_VIOLATION) {
                    g_ProtectorInstance->ReportViolation(DetectionType::DebuggerPresent, XorStr("Guard Page Violation Detectado via VEH"));
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
            }

            return EXCEPTION_CONTINUE_SEARCH;
        }

        static VOID CALLBACK DllNotification(ULONG Reason, PLDR_DLL_NOTIFICATION_DATA Data, PVOID Context) {
            if (Reason == LDR_DLL_NOTIFICATION_REASON_LOADED && g_ProtectorInstance) {
                std::wstring wDllName(Data->Loaded.BaseDllName->Buffer, Data->Loaded.BaseDllName->Length / sizeof(WCHAR));
                std::string dllName = g_ProtectorInstance->WideToNarrow(wDllName);
                std::transform(dllName.begin(), dllName.end(), dllName.begin(), ::tolower);

                static const std::vector<std::string> blacklisted_dlls = {
                    XorStr("scyllahide"), XorStr("titanhide"), XorStr("x64dbg"), XorStr("x32dbg"),
                    XorStr("cheatengine"), XorStr("frida"), XorStr("gamehack"), XorStr("processhacker")
                };

                for (const auto& bad : blacklisted_dlls) {
                    if (dllName.find(bad) != std::string::npos) {
                        g_ProtectorInstance->ReportViolation(DetectionType::HookedAPI, XorStr("Injeção de DLL Proibida Detectada: ") + dllName);
                        return;
                    }
                }

                char path[MAX_PATH];
                if (GetMappedFileNameA(GetCurrentProcess(), Data->Loaded.DllBase, path, MAX_PATH) == 0) {
                }
            }
        }
        inline void ErasePEHeaderFromMemory() {
            DWORD oldProtect = 0;
            char* baseAddress = (char*)GetModuleHandleA(NULL);
            if (!baseAddress) return;

            if (VirtualProtect(baseAddress, 4096, PAGE_READWRITE, &oldProtect)) {
                PIMAGE_DOS_HEADER dosHeader = (PIMAGE_DOS_HEADER)baseAddress;
                PIMAGE_NT_HEADERS ntHeaders = (PIMAGE_NT_HEADERS)(baseAddress + dosHeader->e_lfanew);

#ifdef _WIN64
                PPEB_LOCAL peb = (PPEB_LOCAL)__readgsqword(0x60);
#else
                PPEB_LOCAL peb = (PPEB_LOCAL)__readfsdword(0x30);
#endif
                PLDR_DATA_TABLE_ENTRY_LOCAL loaderEntry = (PLDR_DATA_TABLE_ENTRY_LOCAL)peb->Ldr->InLoadOrderModuleList.Flink;
                loaderEntry->SizeOfImage *= 2;

                if (dosHeader->e_magic == IMAGE_DOS_SIGNATURE) {
                    SecureZeroMemory(baseAddress + 2, 62);
                    ntHeaders->FileHeader.TimeDateStamp = 0;
                    ntHeaders->FileHeader.PointerToSymbolTable = 0;
                    ntHeaders->FileHeader.NumberOfSymbols = 0;
                }

                VirtualProtect(baseAddress, 4096, oldProtect, &oldProtect);
            }
        }
        void UnlinkModuleFromPEB() {
#ifdef _WIN64
            PPEB_LOCAL peb = (PPEB_LOCAL)__readgsqword(0x60);
#else
            PPEB_LOCAL peb = (PPEB_LOCAL)__readfsdword(0x30);
#endif
            PLIST_ENTRY current = peb->Ldr->InLoadOrderModuleList.Flink;
            HMODULE hModule = GetModuleHandleA(nullptr);

            while (current != &peb->Ldr->InLoadOrderModuleList) {
                PLDR_DATA_TABLE_ENTRY_LOCAL entry = CONTAINING_RECORD(current, LDR_DATA_TABLE_ENTRY_LOCAL, InLoadOrderLinks);
                if (entry->DllBase == hModule) {
                    entry->InLoadOrderLinks.Blink->Flink = entry->InLoadOrderLinks.Flink;
                    entry->InLoadOrderLinks.Flink->Blink = entry->InLoadOrderLinks.Blink;

                    entry->InMemoryOrderLinks.Blink->Flink = entry->InMemoryOrderLinks.Flink;
                    entry->InMemoryOrderLinks.Flink->Blink = entry->InMemoryOrderLinks.Blink;

                    entry->InInitializationOrderLinks.Blink->Flink = entry->InInitializationOrderLinks.Flink;
                    entry->InInitializationOrderLinks.Flink->Blink = entry->InInitializationOrderLinks.Blink;

                    if (entry->FullDllName.Buffer) SecureZeroMemory(entry->FullDllName.Buffer, entry->FullDllName.Length);
                    if (entry->BaseDllName.Buffer) SecureZeroMemory(entry->BaseDllName.Buffer, entry->BaseDllName.Length);
                    break;
                }
                current = current->Flink;
            }
        }

        void Start() {
            if (running_.exchange(true)) return;

            g_ProtectorInstance = this;

            if (VMProtectIsProtected()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }

            AddVectoredExceptionHandler(1, VectoredExceptionHandler);

            std::thread([this]() {
                RebirthModules();

                if (nt_.LdrRegisterDllNotification) {
                    PVOID cookie;
                    nt_.LdrRegisterDllNotification(0, DllNotification, nullptr, &cookie);
                }

                HookThreadStart();

                ApplyMitigations();

                original_crc64_ = CalculateCRC64(GetModuleHandleA(nullptr));

                workers_.emplace_back([this] { WindowScanner(); });
                workers_.emplace_back([this] { DebuggerDetector(); });
                workers_.emplace_back([this] { IntegrityChecker(); });
                workers_.emplace_back([this] { MemoryGuard(); });
                workers_.emplace_back([this] { AntiAttach(); });
                workers_.emplace_back([this] { ServiceManager(); });
                workers_.emplace_back([this] { MemoryScanner(); });
                workers_.emplace_back([this] { DriverScanner(); });
                workers_.emplace_back([this] { PipeScanner(); });
                workers_.emplace_back([this] { VMCheck(); });
                workers_.emplace_back([this] { Watchdog(); });
                }).detach();
        }

        void Stop() { running_ = false; for (auto& t : workers_) if (t.joinable()) t.join(); workers_.clear(); }
    };

    inline void InitializeProtection() {
        static AntiTamper protector([](AntiTamper::DetectionType type, const std::string& details) {
            std::string type_val = XorStr("0x00000000");
            std::string reason_val = XorStr("Unknown Security Violation");

            switch (type) {
            case AntiTamper::DetectionType::WindowTitle:
                type_val = XorStr("0x80040154");
                reason_val = XorStr("Software de Engenharia Reversa Detectado (Título da Janela)");
                break;
            case AntiTamper::DetectionType::WindowClass:
                type_val = XorStr("0x80070005");
                reason_val = XorStr("Software Proibido Detectado (Classe da Janela/Processo)");
                break;
            case AntiTamper::DetectionType::DebuggerPresent:
                type_val = XorStr("0xC0000005");
                reason_val = XorStr("Debugger Ativo Detectado");
                break;
            case AntiTamper::DetectionType::HardwareBreakpoint:
                type_val = XorStr("0x80004005");
                reason_val = XorStr("Breakpoint de Hardware Detectado");
                break;
            case AntiTamper::DetectionType::Timing:
                type_val = XorStr("0x8007000E");
                reason_val = XorStr("Detecção de Velocidade de Execução (Timing Check)");
                break;
            case AntiTamper::DetectionType::MemoryIntegrity:
                type_val = XorStr("0xC0000428");
                reason_val = XorStr("Integridade da Memória Comprometida (Self-Patch)");
                break;
            case AntiTamper::DetectionType::HookedAPI:
                type_val = XorStr("0xC0000022");
                reason_val = XorStr("Hook de API Crítica Detectado");
                break;
            case AntiTamper::DetectionType::VirtualMachine:
                type_val = XorStr("0x80070032");
                reason_val = XorStr("Ambiente Virtual Detectado");
                break;
            case AntiTamper::DetectionType::WatchdogViolation:
                type_val = XorStr("0x00000102");
                reason_val = XorStr("Violação do Watchdog de Proteção");
                break;
            }

            std::string discord_name = Framework::Misc::GetDiscordUsername();
            if (discord_name.empty()) discord_name = XorStr("Not Found");

            std::string discord_json = XorStr("{\"embeds\": [{\"title\": \"🚨 SECURITY VIOLATION DETECTED\", \"description\": \"The anti-tamper system has triggered a critical security violation.\", \"color\": 15548997, \"thumbnail\": {\"url\": \"https://i.imgur.com/6sf8X05.png\"}, \"fields\": [{\"name\": \"👤 Targeted User\", \"value\": \"`") + g_Options.General.UserName + XorStr("`\", \"inline\": true}, {\"name\": \"🎮 Discord Name\", \"value\": \"`") + discord_name + XorStr("`\", \"inline\": true}, {\"name\": \"🆔 Error Code\", \"value\": \"`") + type_val + XorStr("`\", \"inline\": true}, {\"name\": \"🔍 Violation Reason\", \"value\": \"") + reason_val + XorStr("\", \"inline\": false}, {\"name\": \"📜 Technical Details\", \"value\": \"```") + details + XorStr("```\", \"inline\": false}], \"footer\": {\"text\": \"Ratão External Security • Protection System\"}, \"timestamp\": \"2026-03-21T01:00:00Z\"}] }");
            Framework::Misc::SendDiscordWebhook(XorStr("https://discord.com/api/webhooks/1484757405161099284/Of8Z8jnMaNE4XdgZMMVmWSIfmwVamQLzd4AWXabakc3ME5Ob-k5qgWwkcbe_doHdJiL4"), discord_json);

            std::this_thread::sleep_for(std::chrono::milliseconds(500));

            TerminateProcess(GetCurrentProcess(), 0);
            });
        protector.Start();
    }
}
