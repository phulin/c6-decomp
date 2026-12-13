#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityReligion1
namespace GameCore::Interfaces {
class ICityReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c610
    ICityReligion1();
    // XP2 declaration 0x2c7c630
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::ReligionTypes GetMajorityReligion() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::BeliefTypes GetActivePantheon() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::FixedPoint GetPressureFromCity() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::FixedPoint GetTotalPressureOnCity(GameCore::ReligionTypes) const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, const GameCore::Player::ComponentID &) const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::ReligionTypes GetNextReligion() const = 0;  // virtual slot 7
    // No separate body
    virtual int GetTurnsToNextReligion() const = 0;  // virtual slot 8
};
}
#endif // XP2 scaffold
