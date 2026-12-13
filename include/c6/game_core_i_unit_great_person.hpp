#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IUnitGreatPerson1
namespace GameCore::Interfaces {
class IUnitGreatPerson1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94210
    IUnitGreatPerson1();
    // XP2 declaration 0x2c94230
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::GreatPersonIndividualTypes GetIndividual() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::GreatPersonClassTypes GetClass() const = 0;  // virtual slot 3
    // No separate body
    virtual int GetActionCharges() const = 0;  // virtual slot 4
    // No separate body
    virtual void FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 *) = 0;  // virtual slot 5
};
}
#endif // XP2 scaffold
