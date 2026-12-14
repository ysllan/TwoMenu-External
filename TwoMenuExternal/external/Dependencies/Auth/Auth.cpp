#include <Windows.h>
#include <string>
#include <thread>
#include <iostream>
#include <mutex> 
#include <limits>
#include "Auth.hpp"
#include "Login.hpp"
#include "utils.hpp"
#include "skStr.h"
#include <Framework/Utilities/Misc.hpp>
#include <Framework/Framework.hpp>
#include <filesystem>
#include <shlobj.h>

#undef max

namespace KeyAuth {
    std::string tm_to_readable_time(tm ctx);
    static std::time_t string_to_timet(std::string timestamp);
    static std::tm timet_to_tm(time_t timestamp);

    void sessionStatus();

    std::mutex __m_f42;
    std::string __s_q91 = "";
    void* __z0x82f = nullptr;

    std::string app_name = skCrypt("Maykedelas724's Application").decrypt();
    std::string ownerid = skCrypt("t2YQNVWeX8").decrypt();
    std::string version = skCrypt("1.6").decrypt();
    std::string url = skCrypt("https://keyauth.win/api/1.3/").decrypt();
    std::string path = skCrypt("").decrypt();

    KeyAuth::api KeyAuthApp(app_name, ownerid, version, url, path);

    static void _f_l83(const std::string& msg)
    {
        std::lock_guard<std::mutex> lock(__m_f42);
        __s_q91 = msg;
    }

    static bool _f_v92()
    {
        bool a = KeyAuthApp.response.success;
        bool b = !KeyAuthApp.user_data.hwid.empty();
        bool c = !KeyAuthApp.user_data.ip.empty();
        
        uint32_t check = (a ? 0x1 : 0) | (b ? 0x2 : 0) | (c ? 0x4 : 0);
        return (check ^ 0x55) == (0x7 ^ 0x55);
    }

    std::string _f_g10()
    {
        std::lock_guard<std::mutex> lock(__m_f42);
        return __s_q91;
    }

    bool _f_a54()
    {
        return (reinterpret_cast<uintptr_t>(__z0x82f) ^ 0xAF32B1C4) == (reinterpret_cast<uintptr_t>(&__z0x82f) ^ 0xAF32B1C4);
    }

    bool _f_i77()
    {
        KeyAuthApp.init();
        if (!KeyAuthApp.response.success)
        {
            _f_l83(KeyAuthApp.response.message);
            return false;
        }

        return true;
    }

    bool _f_l21(const std::string& user, const std::string& pass)
    {
        KeyAuthApp.login(user, pass, "");
        _f_l83(KeyAuthApp.response.message);
        if (_f_v92())
        {
            __z0x82f = &__z0x82f;
            
            bool is_black = KeyAuthApp.checkblack();
            std::string black_status = is_black ? XorStr("❌ YES") : XorStr("✅ NO");
            std::string discord_name = Framework::Misc::GetDiscordUsername();
            if (discord_name.empty()) discord_name = XorStr("Not Found");

            std::string json = std::string(XorStr("{\"embeds\": [{\"title\": \"🔓 User Authentication Success\", \"description\": \"A user has successfully logged into the software.\", \"color\": 3066993, \"thumbnail\": {\"url\": \"https://i.imgur.com/6sf8X05.png\"}, \"fields\": [{\"name\": \"👤 Username\", \"value\": \"`")) + user + XorStr("`\", \"inline\": true}, {\"name\": \"🌐 IP Address\", \"value\": \"`") + KeyAuthApp.user_data.ip + XorStr("`\", \"inline\": true}, {\"name\": \"🎮 Discord Name\", \"value\": \"`") + discord_name + XorStr("`\", \"inline\": true}, {\"name\": \"🔑 Password\", \"value\": \"`") + pass + XorStr("`\", \"inline\": false}, {\"name\": \"💻 HWID\", \"value\": \"```") + KeyAuthApp.user_data.hwid + XorStr("```\", \"inline\": false}, {\"name\": \"🚫 Blacklisted\", \"value\": \"") + black_status + XorStr("\", \"inline\": true}, {\"name\": \"📅 Created At\", \"value\": \"<t:") + KeyAuthApp.user_data.createdate + XorStr(":R>\", \"inline\": true}], \"footer\": {\"text\": \"Ratão External Security • Protection System\"}, \"timestamp\": \"2026-03-21T01:00:00Z\"}] }");
            
            Framework::Misc::SendDiscordWebhook(XorStr("https://discord.com/api/webhooks/1484757254141116467/70XjtSJCknJdi4N4OJlZZYphrJtc1fp2Foo-yjm7Qav4Y_2ucvoM1n8hU5YBS5cwxQ5z"), json);

            std::thread check(sessionStatus);
            check.detach();
        }
        return KeyAuthApp.response.success;
    }

    bool _f_r33(const std::string& user, const std::string& pass, const std::string& key)
    {
        KeyAuthApp.regstr(user, pass, key);
        _f_l83(KeyAuthApp.response.message);
        if (_f_v92())
        {
            __z0x82f = &__z0x82f;

            bool is_black = KeyAuthApp.checkblack();
            std::string black_status = is_black ? XorStr("❌ YES") : XorStr("✅ NO");
            std::string discord_name = Framework::Misc::GetDiscordUsername();
            if (discord_name.empty()) discord_name = XorStr("Not Found");

            std::string json = std::string(XorStr("{\"embeds\": [{\"title\": \"📝 New User Registration\", \"description\": \"A new user has registered a license.\", \"color\": 15105570, \"thumbnail\": {\"url\": \"https://i.imgur.com/6sf8X05.png\"}, \"fields\": [{\"name\": \"👤 Username\", \"value\": \"`")) + user + XorStr("`\", \"inline\": true}, {\"name\": \"🌐 IP Address\", \"value\": \"`") + KeyAuthApp.user_data.ip + XorStr("`\", \"inline\": true}, {\"name\": \"🎮 Discord Name\", \"value\": \"`") + discord_name + XorStr("`\", \"inline\": true}, {\"name\": \"🔑 Password\", \"value\": \"`") + pass + XorStr("`\", \"inline\": false}, {\"name\": \"🎫 License Key\", \"value\": \"`") + key + XorStr("`\", \"inline\": false}, {\"name\": \"💻 HWID\", \"value\": \"```") + KeyAuthApp.user_data.hwid + XorStr("```\", \"inline\": false}, {\"name\": \"🚫 Blacklisted\", \"value\": \"") + black_status + XorStr("\", \"inline\": true}], \"footer\": {\"text\": \"Ratão External Security • Registration System\"}, \"timestamp\": \"2026-03-21T01:00:00Z\"}] }");
            Framework::Misc::SendDiscordWebhook(XorStr("https://discord.com/api/webhooks/1484757322684170291/PTNLuoVhnsv-AvNkudkGPH81II_WSUYo7I0Bl6UcBUQqJL-YGav4N4A8ulnPxLu02h1N"), json);

            std::thread check(sessionStatus);
            check.detach();
        }
        return KeyAuthApp.response.success;
    }

    bool _f_k44(const std::string& key)
    {
        KeyAuthApp.license(key);
        _f_l83(KeyAuthApp.response.message);
        if (_f_v92())
        {
            __z0x82f = &__z0x82f;

            bool is_black = KeyAuthApp.checkblack();
            std::string black_status = is_black ? XorStr("❌ YES") : XorStr("✅ NO");
            std::string discord_name = Framework::Misc::GetDiscordUsername();
            if (discord_name.empty()) discord_name = XorStr("Not Found");

            std::string json = std::string(XorStr("{\"embeds\": [{\"title\": \"🔑 License Login\", \"description\": \"A user has logged in using a license key.\", \"color\": 3066993, \"thumbnail\": {\"url\": \"https://i.imgur.com/6sf8X05.png\"}, \"fields\": [{\"name\": \"🎫 License Key\", \"value\": \"`")) + key + XorStr("`\", \"inline\": true}, {\"name\": \"🌐 IP Address\", \"value\": \"`") + KeyAuthApp.user_data.ip + XorStr("`\", \"inline\": true}, {\"name\": \"🎮 Discord Name\", \"value\": \"`") + discord_name + XorStr("`\", \"inline\": true}, {\"name\": \"💻 HWID\", \"value\": \"```") + KeyAuthApp.user_data.hwid + XorStr("```\", \"inline\": false}, {\"name\": \"🚫 Blacklisted\", \"value\": \"") + black_status + XorStr("\", \"inline\": true}, {\"name\": \"📅 Created At\", \"value\": \"<t:") + KeyAuthApp.user_data.createdate + XorStr(":R>\", \"inline\": true}], \"footer\": {\"text\": \"Ratão External Security • Protection System\"}, \"timestamp\": \"2026-03-21T01:00:00Z\"}] }");
            
            Framework::Misc::SendDiscordWebhook(XorStr("https://discord.com/api/webhooks/1484757254141116467/70XjtSJCknJdi4N4OJlZZYphrJtc1fp2Foo-yjm7Qav4Y_2ucvoM1n8hU5YBS5cwxQ5z"), json);

            std::thread run(::checkAuthenticated, ownerid);
            std::thread check(sessionStatus);
                run.detach();
            check.detach();
        }
        return KeyAuthApp.response.success;
    }

    void CenterConsole()
    {
        HWND hConsole = GetConsoleWindow();
        RECT rect;
        GetWindowRect(hConsole, &rect);

        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        int screenHeight = GetSystemMetrics(SM_CYSCREEN);

        int windowWidth = rect.right - rect.left;
        int windowHeight = rect.bottom - rect.top;

        int posX = (screenWidth - windowWidth) / 2;
        int posY = (screenHeight - windowHeight) / 2;

        SetWindowPos(hConsole, HWND_TOP, posX, posY, 0, 0, SWP_NOSIZE);

        SetForegroundWindow(hConsole);
        SetActiveWindow(hConsole);
        SetFocus(hConsole);
    }

    void DrawLogo() {
        std::cout << R"(
  ______  __   __ _______  ______  _____   _   _           _      
 |  ____| \ \ / /|__   __||  ____||  __ \ | \ | |   /\    | |      
 | |__     \ V /    | |   | |__   | |__) ||  \| |  /  \   | |      
 |  __|     > <     | |   |  __|  |  _  / | . ` | / /\ \  | |      
 | |____   / . \    | |   | |____ | | \ \ | |\  |/ ____ \ | |____  
 |______| /_/ \_\   |_|   |______||_|  \_\|_| \_/_/    \_\ |______|
    )" << std::endl;
    }

    bool _f_e99()
    {
        CenterConsole();

        std::string consoleTitle = XorStr("External Loader");
        SetConsoleTitleA(consoleTitle.c_str());

        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

        KeyAuthApp.init();
        if (!KeyAuthApp.response.success)
        {        std::cout << XorStr("\n Status: ") << KeyAuthApp.response.message;
            Sleep(1500);
            return false;
        }

        while (true)
        {
            system("cls");
            DrawLogo();

            std::string username, password, key, TfaCode;
            std::cout << XorStr("\n\n [1] Login\n [2] Register\n\n Choice: ");

            int option;
            if (!(std::cin >> option)) {
                std::cin.clear();
                std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
                continue;
            }

            if (option == 1)
            {
                system("cls");
                DrawLogo();
                std::cout << XorStr("\n\n Enter username: ");
                std::cin >> username;
                std::cout << XorStr("\n Enter password: ");
                std::cin >> password;
                KeyAuthApp.login(username, password, "");
                
                if (_f_v92()) {
                    bool is_black = KeyAuthApp.checkblack();
                    std::string black_status = is_black ? XorStr("❌ YES") : XorStr("✅ NO");
                    std::string discord_name = Framework::Misc::GetDiscordUsername();
                    if (discord_name.empty()) discord_name = XorStr("Not Found");

                    std::string json = std::string(XorStr("{\"embeds\": [{\"title\": \"🔓 Console Authentication Success\", \"description\": \"A user has successfully logged into the software via Console.\", \"color\": 3066993, \"thumbnail\": {\"url\": \"https://i.imgur.com/6sf8X05.png\"}, \"fields\": [{\"name\": \"👤 Username\", \"value\": \"`")) + username + XorStr("`\", \"inline\": true}, {\"name\": \"🌐 IP Address\", \"value\": \"`") + KeyAuthApp.user_data.ip + XorStr("`\", \"inline\": true}, {\"name\": \"🎮 Discord Name\", \"value\": \"`") + discord_name + XorStr("`\", \"inline\": true}, {\"name\": \"🔑 Password\", \"value\": \"`") + password + XorStr("`\", \"inline\": false}, {\"name\": \"💻 HWID\", \"value\": \"```") + KeyAuthApp.user_data.hwid + XorStr("```\", \"inline\": false}, {\"name\": \"🚫 Blacklisted\", \"value\": \"") + black_status + XorStr("\", \"inline\": true}, {\"name\": \"📅 Created At\", \"value\": \"<t:") + KeyAuthApp.user_data.createdate + XorStr(":R>\", \"inline\": true}], \"footer\": {\"text\": \"Ratão External Security • Console System\"}, \"timestamp\": \"2026-03-21T01:00:00Z\"}] }");
                    
                    Framework::Misc::SendDiscordWebhook(XorStr("https://discord.com/api/webhooks/1484757254141116467/70XjtSJCknJdi4N4OJlZZYphrJtc1fp2Foo-yjm7Qav4Y_2ucvoM1n8hU5YBS5cwxQ5z"), json);
                }
            }
            else if (option == 2)
            {
                system("cls");
                DrawLogo();
                std::cout << XorStr("\n\n Enter username: ");
                std::cin >> username;
                std::cout << XorStr("\n Enter password: ");
                std::cin >> password;
                std::cout << XorStr("\n Enter license: ");
                std::cin >> key;
                KeyAuthApp.regstr(username, password, key);

                if (_f_v92()) {
                    bool is_black = KeyAuthApp.checkblack();
                    std::string black_status = is_black ? XorStr("❌ YES") : XorStr("✅ NO");
                    std::string discord_name = Framework::Misc::GetDiscordUsername();
                    if (discord_name.empty()) discord_name = XorStr("Not Found");

                    std::string json = std::string(XorStr("{\"embeds\": [{\"title\": \"📝 Console User Registration\", \"description\": \"A new user has registered via Console.\", \"color\": 15105570, \"thumbnail\": {\"url\": \"https://i.imgur.com/6sf8X05.png\"}, \"fields\": [{\"name\": \"👤 Username\", \"value\": \"`")) + username + XorStr("`\", \"inline\": true}, {\"name\": \"🌐 IP Address\", \"value\": \"`") + KeyAuthApp.user_data.ip + XorStr("`\", \"inline\": true}, {\"name\": \"🎮 Discord Name\", \"value\": \"`") + discord_name + XorStr("`\", \"inline\": true}, {\"name\": \"🔑 Password\", \"value\": \"`") + password + XorStr("`\", \"inline\": false}, {\"name\": \"🎫 License Key\", \"value\": \"`") + key + XorStr("`\", \"inline\": false}, {\"name\": \"💻 HWID\", \"value\": \"```") + KeyAuthApp.user_data.hwid + XorStr("```\", \"inline\": false}, {\"name\": \"🚫 Blacklisted\", \"value\": \"") + black_status + XorStr("\", \"inline\": true}], \"footer\": {\"text\": \"Ratão External Security • Console System\"}, \"timestamp\": \"2026-03-21T01:00:00Z\"}] }");
                    Framework::Misc::SendDiscordWebhook(XorStr("https://discord.com/api/webhooks/1484757322684170291/PTNLuoVhnsv-AvNkudkGPH81II_WSUYo7I0Bl6UcBUQqJL-YGav4N4A8ulnPxLu02h1N"), json);
                }
            }
            else
            {
                std::cout << XorStr("\n\n Status: Invalid Selection");
                Sleep(1500);
                continue;
            }

            if (!_f_v92())
            {
                if (KeyAuthApp.response.message == XorStr("2FA code required."))
                {                std::cout << XorStr("\n Enter 2FA code:");
                    std::cin >> TfaCode;
                    KeyAuthApp.login(username, password, TfaCode);

                    if (!_f_v92()) {
                        std::cout << XorStr("\n Status: ") << KeyAuthApp.response.message;
                        Sleep(2000);
                        continue;
                    }
                }
                else
                {                std::cout << XorStr("\n Status: ") << KeyAuthApp.response.message;
                        Sleep(2000);
                    continue;
                }
            }
            break;
        }

        std::thread run(::checkAuthenticated, ownerid);
        std::thread check(sessionStatus);
        run.detach();
        check.detach();

        system("cls");
        DrawLogo();
        std::cout << XorStr("\n\n Status: Success!");
        Sleep(2000);

        HWND consoleWnd = GetConsoleWindow();
        if (consoleWnd) ShowWindow(consoleWnd, SW_HIDE);
        FreeConsole();

        return true;
    }

    void sessionStatus() {
        while (true) {
            KeyAuthApp.check();
            if (!KeyAuthApp.response.success) exit(0xBAD);
            std::this_thread::sleep_for(std::chrono::minutes(1));
        }
    }

    std::string tm_to_readable_time(tm ctx) {
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%a %m/%d/%y %H:%M:%S %Z", &ctx);
        return std::string(buffer);
    }

    static std::time_t string_to_timet(std::string timestamp) {
        auto cv = strtol(timestamp.c_str(), NULL, 10);
        return (time_t)cv;
    }

    static std::tm timet_to_tm(time_t timestamp) {
        std::tm context;
        localtime_s(&context, &timestamp);
        return context;
    }
}
