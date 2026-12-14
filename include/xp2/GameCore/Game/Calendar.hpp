#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class Calendar {
public:
    // XP2 declaration 0x2964350
    // DWARF: static void MakeYearStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    static void MakeYearStr(xp2::Type<"Localization::String"> & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    // XP2 declaration 0x29646c0
    // DWARF: static void MakeDateStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    static void MakeDateStr(xp2::Type<"Localization::String"> & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
};

} // namespace xp2::GameCore::Game
