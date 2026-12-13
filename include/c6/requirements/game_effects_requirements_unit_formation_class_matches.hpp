#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitFormationClassMatches
namespace GameEffects::Requirements {
class UnitFormationClassMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2435670
    virtual ~UnitFormationClassMatches();  // virtual slot 0
    // XP2 declaration 0x2559420
    UnitFormationClassMatches();
    // XP2 declaration 0x2396b20
    static const char * GetTypeName();
    // XP2 declaration 0x2396b30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396b40
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
};
}
#endif // XP2 scaffold
