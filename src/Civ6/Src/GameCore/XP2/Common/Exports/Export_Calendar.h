#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICalendar.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class Calendar : public GameCore::Interfaces::ICalendar1 {
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c78780
    Calendar();
    // XP2 declaration 0x2c787a0
    ~Calendar();
    // XP2 declaration 0x2c787b0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c78820
    virtual void MakeYearStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    // XP2 declaration 0x2c78840
    virtual void MakeDateStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    // XP2 declaration 0x2c78860
    virtual int GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra);
    // XP2 declaration 0x2c78870
    virtual int GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra);
    // XP2 declaration 0x2c78880
    virtual uint GetEraOrder(uint * pkDest, uint uiDestSize) const;
protected:
    // XP2 declaration 0x2c78810
    virtual void Destroy();
    // XP2 declaration 0x2c79260
    unsigned int IncrementReference();
    // XP2 declaration 0x2c79270
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c78760
    static void operator delete(void * p);
    // XP2 declaration 0x2c78770
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
namespace GameCore::Exports {
inline unsigned int Calendar::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int Calendar::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline Calendar::~Calendar() = default;
}
