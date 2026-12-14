#pragma once
#include <string>

namespace Localization
{
    bool LoadLanguage(const std::string& langCode);
    const std::string& Get(const std::string& key);
}
