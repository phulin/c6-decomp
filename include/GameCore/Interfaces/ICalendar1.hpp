#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICalendar1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICalendar1();
    static ::Types::GUID GetInterfaceId();

    virtual void MakeYearStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) = 0;
    virtual void MakeDateStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) = 0;
    virtual int GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) = 0;
    virtual int GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) = 0;
    virtual unsigned int GetEraOrder(unsigned int * pkDest, unsigned int uiDestSize) const = 0;
};

} // namespace GameCore::Interfaces
