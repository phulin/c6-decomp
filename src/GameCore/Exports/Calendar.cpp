#include "GameCore/CalendarTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/GameSpeedTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/Game/Calendar.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Exports/Calendar.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c78780
Calendar::Calendar()
    : m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c78810
void Calendar::Destroy() {
    DecrementReference();
}





} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c78760
void Calendar::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c78770
void * Calendar::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c787b0
void * Calendar::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICalendar1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICalendar1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c78870
int Calendar::GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    return GameCore::Game::Calendar::GetTurnMonthForGame(iGameTurn, eCalendar, eSpeed, eStartEra);
}

// Linux XP2 RVA 0x2c78860
int Calendar::GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    return GameCore::Game::Calendar::GetTurnYearForGame(iGameTurn, eCalendar, eSpeed, eStartEra);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c78840
void Calendar::MakeDateStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    GameCore::Game::Calendar::MakeDateStr(szString, iGameTurn, eCalendar, eSpeed, eStartEra, bSave);
}

// Linux XP2 RVA 0x2c78820
void Calendar::MakeYearStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    GameCore::Game::Calendar::MakeYearStr(szString, iGameTurn, eCalendar, eSpeed, eStartEra, bSave);
}

} // namespace GameCore::Exports
