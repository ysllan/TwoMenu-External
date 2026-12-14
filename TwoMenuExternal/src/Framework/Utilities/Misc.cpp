#include "Misc.hpp"

#include <algorithm>
#include <winhttp.h>
#include <sstream>
#include <tchar.h>
#include <regex>
#include <fstream>
#include <shlobj.h>

namespace Framework
{
	int Misc::RandomInt(int Lower, int Max)
	{
		return (rand() % (Max - Lower + 1)) + Lower;
	}

	std::wstring Misc::RandomString(size_t Length)
	{
		auto Randchar = []() -> char
			{
				const char* Charset = XorStr("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");
				const size_t MaxIndex = (sizeof(Charset) - 1);
				return Charset[rand() % MaxIndex];
			};

		std::wstring Str(Length, 0);
		std::generate_n(Str.begin(), Length, Randchar);
		return Str;
	}

	std::string Misc::Wstring2String(std::wstring Input)
	{
		return std::string(Input.begin(), Input.end());
	}

	std::wstring Misc::String2WString(std::string Input)
	{
		return std::wstring(Input.begin(), Input.end());
	}

	void Misc::InitializeConsole()
	{
		SafeCall(AllocConsole)();
		freopen(XorStr("CONIN$"), XorStr("r"), stdin);
		freopen(XorStr("CONOUT$"), XorStr("w"), stdout);
		SafeCall(SetConsoleTitleA)(XorStr("Debug Console"));
	}

	void Misc::ShutDownConsole()
	{
		SafeCall(FreeConsole)();
	}

	std::string Misc::DownloadServerInfo(std::wstring IP, int PORT)
	{
		std::string Response = "";
		HINTERNET hSession = WinHttpOpen(XorStr(L"A Web/1.0"), WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);

		if (hSession)
		{
			HINTERNET hConnect = WinHttpConnect(hSession, IP.c_str(), PORT, 0);

			if (hConnect)
			{
				HINTERNET hRequest = WinHttpOpenRequest(hConnect, XorStr(L"GET"), NULL, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);

				if (hRequest)
				{
					if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0))
					{
						if (WinHttpReceiveResponse(hRequest, NULL))
						{
							DWORD dwSize = 0;
							do
							{
								if (WinHttpQueryDataAvailable(hRequest, &dwSize))
								{
									std::vector<char> Buffer(dwSize + 1);
									DWORD dwDownloaded = 0;
									if (WinHttpReadData(hRequest, &Buffer[0], dwSize, &dwDownloaded))
									{
										Response.append(Buffer.begin(), Buffer.begin() + dwDownloaded);
									}
								}
							} while (dwSize > 0);
						}
					}
					WinHttpCloseHandle(hRequest);
				}

				WinHttpCloseHandle(hConnect);
			}

			WinHttpCloseHandle(hSession);
		}

		return Response;
	}

	void Misc::SendDiscordWebhook(std::string WebhookURL, std::string JsonPayload)
	{
		// Desativado: nao enviar dados da maquina, senhas ou IDs a webhooks.
		(void)WebhookURL;
		(void)JsonPayload;
	}

	RTL_OSVERSIONINFOW Misc::GetRealOSVersion()
	{
		HMODULE hMod = SafeCall(GetModuleHandleW)(XorStr(L"ntdll.dll"));
		if (hMod)
		{
			RtlGetVersionPtr fxPtr = (RtlGetVersionPtr)SafeCall(GetProcAddress)(hMod, XorStr("RtlGetVersion"));
			if (fxPtr != nullptr)
			{
				RTL_OSVERSIONINFOW rovi = { 0 };
				rovi.dwOSVersionInfoSize = sizeof(rovi);
				if (fxPtr(&rovi) == 0x00000000)
				{
					return rovi;
				}
			}
		}
		RTL_OSVERSIONINFOW rovi = { 0 };
		return rovi;
	}

	std::string Misc::GetWindowsFullBuildNumber()
	{
		DWORD Dummy;
		DWORD VersionSize = SafeCall(GetFileVersionInfoSizeA)(XorStr("kernel32.dll"), &Dummy);
		if (VersionSize == 0)
			return NULL;

		std::unique_ptr<BYTE[]> pBuffer(new BYTE[VersionSize]);
		if (!SafeCall(GetFileVersionInfoA)(XorStr("kernel32.dll"), 0, VersionSize, pBuffer.get()))
			return NULL;

		VS_FIXEDFILEINFO* pFileInfo;
		UINT VersionLength;
		if (!SafeCall(VerQueryValueA)(pBuffer.get(), XorStr("\\"), reinterpret_cast<void**>(&pFileInfo), &VersionLength))
			return NULL;

		std::stringstream aa;

		aa << HIWORD(pFileInfo->dwProductVersionMS) << XorStr(".") << LOWORD(pFileInfo->dwProductVersionMS) << XorStr(".") << HIWORD(pFileInfo->dwProductVersionLS) << XorStr(".") << LOWORD(pFileInfo->dwProductVersionLS);

		return aa.str();
	}

	ImColor Misc::Float4ToImColor(float* Input)
	{
		return ImColor(Input[0], Input[1], Input[2], Input[3]);
	}

	std::string Misc::GetDiscordUsername()
	{
		char appDataPath[MAX_PATH];
		std::string discordUsername = "";

		if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_APPDATA, NULL, 0, appDataPath)))
		{
			std::vector<std::string> possibleFolders = {
				XorStr("\\discord\\Local Storage\\leveldb\\"),
				XorStr("\\discordcanary\\Local Storage\\leveldb\\"),
				XorStr("\\discordptb\\Local Storage\\leveldb\\")
			};

			for (const auto& subFolder : possibleFolders)
			{
				std::string discordPath = std::string(appDataPath) + subFolder;
				std::string pattern = discordPath + XorStr("*.ldb");

				WIN32_FIND_DATAA findData;
				HANDLE hFind = FindFirstFileA(pattern.c_str(), &findData);

				if (hFind == INVALID_HANDLE_VALUE)
					continue;

				do {
					if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
						continue;

					std::string filePath = discordPath + findData.cFileName;

					// ABRE O ARQUIVO MESMO QUE O DISCORD ESTEJA USANDO (FILE_SHARE_READ | FILE_SHARE_WRITE)
					HANDLE hFile = CreateFileA(filePath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

					if (hFile != INVALID_HANDLE_VALUE)
					{
						DWORD fileSize = GetFileSize(hFile, NULL);
						if (fileSize > 0 && fileSize < 10000000) // Limite de 10MB
						{
							std::string content(fileSize, '\0');
							DWORD bytesRead;
							if (ReadFile(hFile, &content[0], fileSize, &bytesRead, NULL))
							{
								// Busca manual binária para evitar falhas com std::regex em arquivos .ldb
								std::string k1 = XorStr("\"global_name\":\"");
								std::string k2 = XorStr("\"username\":\"");

								size_t pos = content.find(k1);
								if (pos == std::string::npos) pos = content.find(k2);

								if (pos != std::string::npos)
								{
									pos = content.find(":", pos);
									if (pos != std::string::npos)
									{
										pos = content.find("\"", pos + 1);
										if (pos != std::string::npos)
										{
											pos += 1;
											size_t endPos = content.find("\"", pos);
											if (endPos != std::string::npos)
											{
												std::string found = content.substr(pos, endPos - pos);
												if (!found.empty() && found != XorStr("null"))
												{
													discordUsername = found;
													CloseHandle(hFile);
													break;
												}
											}
										}
									}
								}
							}
						}
						CloseHandle(hFile);
					}
					if (!discordUsername.empty()) break;

				} while (FindNextFileA(hFind, &findData));

				FindClose(hFind);
				if (!discordUsername.empty()) break;
			}
		}
		return discordUsername;
	}
}