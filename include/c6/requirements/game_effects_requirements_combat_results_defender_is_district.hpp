#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatResultsDefenderIsDistrict
namespace GameEffects::Requirements {
class CombatResultsDefenderIsDistrict : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435060
    virtual ~CombatResultsDefenderIsDistrict();  // virtual slot 0
    // XP2 declaration 0x25078e0
    CombatResultsDefenderIsDistrict();
    // XP2 declaration 0x2377fd0
    static const char * GetTypeName();
    // XP2 declaration 0x2377fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377ff0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
