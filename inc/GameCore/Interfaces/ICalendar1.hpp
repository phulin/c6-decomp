#pragma once

#include "Libraries.hpp"

namespace Localization { class String; }

#include "GameCore/CalendarTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/GameSpeedTypes.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class ICalendar1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c79240
    static ::Types::GUID GetInterfaceId();
    virtual void MakeYearStr(Localization::String &, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool) = 0;
    virtual void MakeDateStr(Localization::String &, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool) = 0;
    virtual int GetTurnYearForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes) = 0;
    virtual int GetTurnMonthForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes) = 0;
    virtual uint GetEraOrder(uint *, uint) const = 0;
};

} // namespace GameCore::Interfaces
