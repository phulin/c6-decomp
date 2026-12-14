#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICalendar1.hpp"

namespace GameCore::Exports {

class Calendar : public GameCore::Interfaces::ICalendar1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    Calendar();
    ~Calendar();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c78820
    // DWARF: virtual void MakeYearStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    void MakeYearStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) override;
    // XP2 declaration 0x2c78840
    // DWARF: virtual void MakeDateStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    void MakeDateStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) override;
    // XP2 declaration 0x2c78860
    int GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) override;
    // XP2 declaration 0x2c78870
    int GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) override;
    // XP2 declaration 0x2c78880
    unsigned int GetEraOrder(unsigned int * pkDest, unsigned int uiDestSize) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
};

} // namespace GameCore::Exports
