#pragma once

#include <Framework/Framework.hpp>
#include <Windows.h>
#include <string>
#include <Dependencies/ImGui/imgui.h>

#ifndef _NTSTATUS_
#ifndef NTSTATUS
typedef LONG NTSTATUS, * PNTSTATUS;
#endif
#endif
typedef NTSTATUS(WINAPI* RtlGetVersionPtr)(PRTL_OSVERSIONINFOW);

namespace Framework
{
	namespace Misc
	{
		int RandomInt(int Lower = -100, int Max = 100);
		std::wstring RandomString(size_t Length = 12);
		std::string Wstring2String(std::wstring Input);
		std::wstring String2WString(std::string Input);
		void InitializeConsole();
		void ShutDownConsole();
		std::string DownloadServerInfo(std::wstring IP, int PORT);
		void SendDiscordWebhook(std::string WebhookURL, std::string JsonPayload);
		RTL_OSVERSIONINFOW GetRealOSVersion();
		std::string GetWindowsFullBuildNumber();
		ImColor Float4ToImColor(float* Input);
		std::string GetDiscordUsername();
		std::string GetExecutablePath();
	}
}