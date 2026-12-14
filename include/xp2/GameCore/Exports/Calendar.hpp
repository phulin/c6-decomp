#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICalendar1.hpp"

namespace xp2::GameCore::Exports {

class Calendar : public GameCore::Interfaces::ICalendar1 {
public:
    // XP2 declaration 0x2c78760
    static void operator delete(void * p);
    // XP2 declaration 0x2c78770
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c78780
    Calendar();
    // XP2 declaration 0x2c787a0
    ~Calendar();
    // XP2 declaration 0x2c787b0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c78810
    virtual void Destroy();
public:
    // XP2 declaration 0x2c78820
    // DWARF: virtual void MakeYearStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    virtual void MakeYearStr(xp2::Type<"Localization::String"> & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    // XP2 declaration 0x2c78840
    // DWARF: virtual void MakeDateStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    virtual void MakeDateStr(xp2::Type<"Localization::String"> & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    // XP2 declaration 0x2c78860
    virtual int GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra);
    // XP2 declaration 0x2c78870
    virtual int GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra);
    // XP2 declaration 0x2c78880
    virtual unsigned int GetEraOrder(unsigned int * pkDest, unsigned int uiDestSize) const;
protected:
    // XP2 declaration 0x2c79260
    unsigned int IncrementReference();
    // XP2 declaration 0x2c79270
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
};

} // namespace xp2::GameCore::Exports
