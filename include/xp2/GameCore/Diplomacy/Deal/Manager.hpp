#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Diplomacy::Deal {

class Manager {
public:
    // XP2 declaration 0x2c75ae0
    static void Log(const char * pszMessage);
    // XP2 declaration 0x2c75b30
    static bool IsLoggingEnabledA();
    // XP2 declaration 0x2c75b60
    // DWARF: static GameCore::Diplomacy::Deal::Manager::ILogFile * GetLogFile();
    static xp2::Type<"GameCore::Diplomacy::Deal::Manager::ILogFile"> * GetLogFile();
};

} // namespace xp2::GameCore::Diplomacy::Deal
