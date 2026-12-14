#pragma once

namespace Cheat::Features::Visuals {
	// Flags to indicate if the wheels are trying to draw in the current frame.
	// This helps positioning them side-by-side to avoid overlap.
	inline bool bIsPlayerWheelActive = false;
	inline bool bIsVehicleWheelActive = false;
}
