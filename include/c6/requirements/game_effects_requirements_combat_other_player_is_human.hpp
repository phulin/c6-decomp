#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatOtherPlayerIsHuman
namespace GameEffects::Requirements {
class CombatOtherPlayerIsHuman : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2506920
    CombatOtherPlayerIsHuman();
    // XP2 declaration 0x2377d40
    virtual ~CombatOtherPlayerIsHuman();  // virtual slot 0
    // XP2 declaration 0x2377d10
    static const char * GetTypeName();
    // XP2 declaration 0x2377d20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377d30
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2377d60
    virtual GameEffects::RequirementState Test();  // virtual slot 23
};
}
#endif // XP2 scaffold
