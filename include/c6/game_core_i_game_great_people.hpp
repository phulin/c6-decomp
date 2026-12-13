#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameGreatPeople1
namespace GameCore::Interfaces {
class IGameGreatPeople1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88450
    IGameGreatPeople1();
    // XP2 declaration 0x2c88470
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) = 0;  // virtual slot 2
    // No separate body
    virtual bool CanRecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) = 0;  // virtual slot 3
    // No separate body
    virtual int GetRejectCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) = 0;  // virtual slot 4
    // No separate body
    virtual bool CanRejectPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) = 0;  // virtual slot 5
    // No separate body
    virtual int GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) = 0;  // virtual slot 6
    // No separate body
    virtual bool CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) = 0;  // virtual slot 7
    // No separate body
    virtual uint GetTimelineSize() = 0;  // virtual slot 8
    // No separate body
    virtual void GetTimeline(GameCore::GameGreatPeople::Reflection::TimelineEntry1 *, uint) = 0;  // virtual slot 9
};
}
#endif // XP2 scaffold
