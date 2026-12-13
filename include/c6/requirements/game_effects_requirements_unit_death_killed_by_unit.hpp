#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDeathKilledByUnit
namespace GameEffects::Requirements {
class UnitDeathKilledByUnit : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x24355f0
    virtual ~UnitDeathKilledByUnit();  // virtual slot 0
    // XP2 declaration 0x2556c80
    UnitDeathKilledByUnit();
    // XP2 declaration 0x23963a0
    static const char * GetTypeName();
    // XP2 declaration 0x23963b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23963c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
