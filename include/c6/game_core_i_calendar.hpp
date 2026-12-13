#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICalendar1
namespace GameCore::Interfaces {
class ICalendar1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c79220
    ICalendar1();
    // XP2 declaration 0x2c79240
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual void MakeYearStr(Localization::String &, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool) = 0;  // virtual slot 2
    // No separate body
    virtual void MakeDateStr(Localization::String &, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool) = 0;  // virtual slot 3
    // No separate body
    virtual int GetTurnYearForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes) = 0;  // virtual slot 4
    // No separate body
    virtual int GetTurnMonthForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes) = 0;  // virtual slot 5
    // No separate body
    virtual uint GetEraOrder(uint *, uint) const = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold
