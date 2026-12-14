#pragma once

// Windows Libraries
#include <Windows.h>
#include <iostream>
#include <dwmapi.h>
#include <TlHelp32.h>

// Security
#include <Framework/Security/XorStr.hpp>
#include <Framework/Security/LazyImporter.hpp>

// Math
#include <Framework/Math/Matrix4x4.hpp>
#include <Framework/Math/Vectors/Vector2D.hpp>
#include <Framework/Math/Vectors/Vector3D.hpp>
#include <Framework/Math/Vectors/Vector4D.hpp>

// Utilities
#include <Framework/Utilities/Misc.hpp>
#include <Framework/Utilities/Memory.hpp>

// Render
#include <Framework/Render/Overlay.hpp>
#include <Framework/Render/Interface.hpp>
#include <Framework/Render/Assets.hpp>
#include <Framework/Render/Assets/FontAwesome.hpp>
#include <Framework/Render/Assets/FontInter.hpp>

// ImGui
#include <Dependencies/ImGui/imgui.h>
#include <Dependencies/ImGui/imgui_impl_dx11.h>
#include <Dependencies/ImGui/imgui_impl_win32.h>
#include <Dependencies/ImGui/imgui_internal.h>

// Nlohmann
#include <Dependencies/Auth/NlohmannJson.hpp>

// DirectX Inlcude
#include <d3d11.h>
#include <d3dx11.h>


#define XorStr(str) jmXorStr(str)
#define SafeCall(str) lzimpLI_FN(str)
