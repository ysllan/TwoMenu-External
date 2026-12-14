#pragma once

#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <mutex>
#include <atomic>
#include <map>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <regex>

#include <d3d11.h>
#include <dwmapi.h>

#include <Dependencies/ImGui/imgui.h>
#include <Dependencies/ImGui/imgui_internal.h>
#include <Dependencies/ImGui/imgui_impl_dx11.h>
#include <Dependencies/ImGui/imgui_impl_win32.h>
