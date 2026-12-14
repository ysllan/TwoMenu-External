#include <Windows.h>
#include <thread>
#include <iostream>

#include <Cheat/Cheat.hpp>

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow)
{

    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // Rotina AntiCrack original, com telemetria externa, nao utilizada.

    Cheat::Initialize();

    while (!g_Options.General.ShutDown)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    Cheat::ShutDown();

    return 0;
}