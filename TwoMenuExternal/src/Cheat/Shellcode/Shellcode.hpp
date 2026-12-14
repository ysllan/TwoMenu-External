#pragma once
#include <windows.h>
#include <cstdint>
#include <vector>

namespace Cheat
{
	enum class ArgType {
		Integer,
		Float,
		Double
	};

	struct ArgInfo {
		uint64_t Value = 0;
		float FloatValue = 0.0f;
		double DoubleValue = 0.0;
		uint64_t Offset = 0;
		bool IsPointer = false;
		ArgType Type = ArgType::Integer;

		ArgInfo(uint64_t val, uint64_t off = 0, bool ptr = false)
			: Value(val), Offset(off), IsPointer(ptr), Type(ArgType::Integer) {
		}

		ArgInfo(float val)
			: FloatValue(val), Type(ArgType::Float) {
		}

		ArgInfo(double val)
			: DoubleValue(val), Type(ArgType::Double) {
		}
	};

	namespace Shellcode
	{
		uint64_t Execute(std::vector<uint8_t> bytes);
		void Call(uint64_t Address, std::vector<ArgInfo> Args);
		void NetworkOverrideClockTime(int Hours, int Minutes, int Seconds);
		void NetworkStartTutorialSession();
		void NetworkEndTutorialSession();
		void SetEntityNetworkInvisible(int EntityHandle, bool Toggle);
		void SetPedInVehicle(uint64_t Ped, uint64_t Vehicle, int Seat, int Flags);
		bool IsVisible(uint64_t PedAddress);
		int PointerToHandle(uint64_t Address);
		void SetEntityAsNoLongerNeeded(int EntityHandle);
	}
}