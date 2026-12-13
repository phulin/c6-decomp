#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatResultsAttackingUnitHasTag
namespace GameEffects::Requirements {
class CombatResultsAttackingUnitHasTag : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435040
    virtual ~CombatResultsAttackingUnitHasTag();  // virtual slot 0
    // XP2 declaration 0x2507100
    CombatResultsAttackingUnitHasTag();
    // XP2 declaration 0x2377eb0
    static const char * GetTypeName();
    // XP2 declaration 0x2377ec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377ed0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
