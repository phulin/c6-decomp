#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameReligion1
namespace GameCore::Interfaces {
class IGameReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88c00
    IGameReligion1();
    // XP2 declaration 0x2c88c20
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual uint GetReligionsSize() = 0;  // virtual slot 2
    // No separate body
    virtual void GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 *, uint) = 0;  // virtual slot 3
    // No separate body
    virtual bool HasBeenFounded(GameCore::ReligionTypes) const = 0;  // virtual slot 4
    // No separate body
    virtual bool HasBeliefEachType(GameCore::ReligionTypes, GameCore::PlayerTypes) const = 0;  // virtual slot 5
    // No separate body
    virtual bool IsInSomePantheon(GameCore::BeliefTypes) const = 0;  // virtual slot 6
    // No separate body
    virtual bool IsInSomeReligion(GameCore::BeliefTypes) const = 0;  // virtual slot 7
    // No separate body
    virtual bool IsNewTypeForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const = 0;  // virtual slot 8
    // No separate body
    virtual bool IsTooManyForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const = 0;  // virtual slot 9
};
}
#endif // XP2 scaffold
