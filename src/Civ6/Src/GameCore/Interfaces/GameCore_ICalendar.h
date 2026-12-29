#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

#include "Reconstruction/inc/Localization/String.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID ICalendar1::GetInterfaceId() {
    static const ::Types::GUID id = {0x26f489c6, 0x9547, 0x401c,
            {0xb4, 0xc1, 0x3f, 0x1a, 0x2f, 0xa9, 0xa1, 0x26}};
    return id;
}
}
