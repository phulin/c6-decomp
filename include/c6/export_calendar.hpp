#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::Calendar
namespace GameCore::Exports {
class Calendar : public GameCore::Interfaces::ICalendar1 {
public:
    // XP2 declaration 0x2c78780
    Calendar();
    // XP2 declaration 0x2c787a0
    ~Calendar();
    // XP2 declaration 0x2c787b0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c78820
    virtual void MakeYearStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);  // virtual slot 2
    // XP2 declaration 0x2c78840
    virtual void MakeDateStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);  // virtual slot 3
    // XP2 declaration 0x2c78860
    virtual int GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra);  // virtual slot 4
    // XP2 declaration 0x2c78870
    virtual int GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra);  // virtual slot 5
    // XP2 declaration 0x2c78880
    virtual uint GetEraOrder(uint * pkDest, uint uiDestSize) const;  // virtual slot 6
protected:
    // XP2 declaration 0x2c78810
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x8
protected:
    // XP2 declaration 0x2c79260
    unsigned int IncrementReference();
    // XP2 declaration 0x2c79270
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c78760
    static void operator delete(void * p);
    // XP2 declaration 0x2c78770
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
