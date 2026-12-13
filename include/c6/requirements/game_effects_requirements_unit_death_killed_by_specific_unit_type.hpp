#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDeathKilledBySpecificUnitType
namespace GameEffects::Requirements {
class UnitDeathKilledBySpecificUnitType : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x24355d0
    virtual ~UnitDeathKilledBySpecificUnitType();  // virtual slot 0
    // XP2 declaration 0x2556480
    UnitDeathKilledBySpecificUnitType();
    // XP2 declaration 0x23962c0
    static const char * GetTypeName();
    // XP2 declaration 0x23962d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23962e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
