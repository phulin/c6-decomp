#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game {

class Calendar {
public:
    // XP2 declaration 0x29642b0
    static int GetStartYear(GameCore::CalendarTypes eCalendar, GameCore::EraTypes eStartEra);
    // XP2 declaration 0x2964350
    static void MakeYearStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    // XP2 declaration 0x29646c0
    static void MakeDateStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    // XP2 declaration 0x2964670
    static int GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra);
    // XP2 declaration 0x2964bf0
    static int GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra);
    // XP2 declaration 0x2964df0
    static int GetTurnFromDate(GameCore::CalendarTypes eCalendar, int iYear, int iMonth, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra);
};

} // namespace GameCore::Game
