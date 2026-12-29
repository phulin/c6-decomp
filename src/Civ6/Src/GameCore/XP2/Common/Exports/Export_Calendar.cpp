#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.inl"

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

namespace GameCore::Exports {

uint Calendar::GetEraOrder(uint * puiEras, uint uiCount) const {
    uint count = 0;
    const auto & definitions = GameCore::Definitions::GetEraDefinitions();
    if (definitions.size() != 0) {
        eastl::vector<const GameCore::Definition::Era *, eastl::allocator> eras;
        eras.resize(definitions.size());
        for (const auto * era : definitions) eras[count++] = era;
        std::sort(eras.begin(), eras.end(), [](const GameCore::Definition::Era * a, const GameCore::Definition::Era * b) { return a->GetChronologyIndex() < b->GetChronologyIndex(); });
        for (uint i = 0; i < uiCount && i < eras.size(); ++i) puiEras[i] = eras[i]->GetEraTypeHash();
    }
    return count;
}

} // namespace GameCore::Exports
